#include "KamisamaDirector.h"


#include <Actor.h>
#include <BaseScene.h>
#include <RandomEngine.h>

#include <algorithm>

// 仮
#include <Input.h>

#include "Script/entity/Kamisama.h"
#include "Script/director/LaneManager.h"
#include <utility/GameLog.h>

#ifdef TAKO_EDITOR
#include "imgui.h"
#endif

constexpr static int kMaxKamisamaCount = 10;


void KamisamaDirector::BeginPlay()
{
    kamisamas_.clear();
    kamisamas_.reserve(kMaxKamisamaCount);

    Tako::Actor* actor = GetOwner()->Resolve(laneManager_);
    if (actor)
    {
        pLaneManager_ = actor->GetScript<LaneManager>();
    }
    if (!pLaneManager_)
    {
        GameLog::Error(*this, "LaneManager is not set");
    }

    Spawn();
    Spawn();

    // 最初の間隔もここで決める。0 のままだと開始直後に出てしまう
    ResetSpawnTimer();
}

void KamisamaDirector::Tick(float deltaTime)
{
    if (!pLaneManager_) return;

    for (const auto& lane : pLaneManager_->GetLanes())
    {
        if (!lane) continue;
        
        auto kamisama = lane->GetKamisama();
        if (kamisama && ShouldExit(*kamisama))
        {
            kamisama->BeginExit();
        }

        // 賽銭がない皿には寄らない
        const Plate* plate = lane->GetPlate();
        if (!lane->HasKamisama() && plate && plate->HasOffering())
        {
            int32_t maxLoopCount = kMaxKamisamaCount * 2;
            while (true)
            {
                if (kamisamas_.empty())
                {
                    break;
                }

                int randomIndex = Tako::RandomEngine::GetInstance()->GetInt(0, static_cast<int>(kamisamas_.size()) - 1);
                Kamisama* pKamisama = kamisamas_[randomIndex];
                if (pKamisama && pKamisama->IsWandering())// 徘徊中のかみさまを見つけたらレーンに紐づける
                {
                    AttachToLane(pKamisama, lane.get());
                    break;
                }
                // 無限ループ防止のため、最大ループ回数を設定
                maxLoopCount--;
                if (maxLoopCount <= 0)
                {
                    break;
                }
            }
        }
    }

    // レーンへの紐づけで徘徊中が減った後に、補充するかを決める
    UpdateAutoSpawn(deltaTime);

    if (Tako::Input::GetInstance()->TriggerKey(DIK_L))
    {
        Spawn();
    }
}

void KamisamaDirector::LateTick([[maybe_unused]] float deltaTime)
{
    if (!pLaneManager_) return;

    for (const auto& lane : pLaneManager_->GetLanes())
    {
        if (!lane) continue;

        if(auto kamisama = lane->GetKamisama(); kamisama && kamisama->IsExited())
        {
            lane->DetachKamisama();
        }
    }
    RemoveExited();
}

std::string KamisamaDirector::SelectKamisamaPrefab() const
{
    if (kamisamaPrefabs_.empty())
    {
        return {};
    }
    const int last  = static_cast<int>(kamisamaPrefabs_.size()) - 1;
    const int index = Tako::RandomEngine::GetInstance()->GetInt(0, last);   // 両端を含む
    return kamisamaPrefabs_[index];
}

Kamisama* KamisamaDirector::Spawn()
{
    if (!CanSpawn())
    {
        return nullptr;
    }
    
    // ランダムに選んだプレハブからSpawnする
    const std::string prefab = SelectKamisamaPrefab();
    if (prefab.empty())
    {
        GameLog::Error(*this, "No kamisama prefab is set. (Check \"kamisamaPrefabs\" in the inspector)");
        return nullptr;
    }
        
    Tako::Actor* actor = GetOwner()->GetScene()->Spawn(prefab);
    Kamisama* kamisama = actor ? actor->GetScript<Kamisama>() : nullptr;
    if (!kamisama)
    {
        GameLog::Error(*this, "The prefab \"{}\" is missing or has no Kamisama script", prefab);
        if (actor)
        {
            actor->Destroy();
        }
        return nullptr;
    }

    auto* random = Tako::RandomEngine::GetInstance();
    auto pick = [random](float a, float b) { return random->GetFloat((std::min)(a, b), (std::max)(a, b)); };
    const Tako::Vector3 spawnPos = { pick(spawnAreaMin_.x, spawnAreaMax_.x),
                                     pick(spawnAreaMin_.y, spawnAreaMax_.y),
                                     pick(spawnAreaMin_.z, spawnAreaMax_.z) };

    kamisama->Initialize(spawnPos, wanderAreaMin_, wanderAreaMax_);

    kamisamas_.push_back(kamisama);

    return kamisama;
}

void KamisamaDirector::RemoveExited()
{
    // Actor が消えるのは次のフレームの頭。ポインタはここで手放す
    std::erase_if(kamisamas_, [](Kamisama* kamisama)
                  {
                      if (!kamisama->IsExited())
                      {
                          return false;
                      }
                      kamisama->GetOwner()->Destroy();
                      return true;
                  });
}

void KamisamaDirector::AttachToLane(Kamisama* kamisama, Lane* lane)
{
    if (kamisama && lane)
    {
        lane->AttachKamisama(kamisama);
        kamisama->AttachToLane(lane->GetPosition(), lane->GetPlate());
    }
}

bool KamisamaDirector::CanSpawn() const
{
    // かみさまの最大出現数に達していない場合は出現可能
    if (kamisamas_.size() < kMaxKamisamaCount)
    {
        return true;
    }

    return false;
}

bool KamisamaDirector::ShouldExit(const Kamisama& kamisama) const
{
    if(!kamisama.IsEating()) return false;

    // 満足したら帰る。賽銭がなくて何回も食べられなかったら怒って帰る
    return kamisama.IsSatisfied() || kamisama.IsAngry();
}

void KamisamaDirector::UpdateAutoSpawn(float deltaTime)
{
    // 上限の間は数えない。空いてから間隔ぶん待つ
    if (!CanSpawn()) return;

    // 待機中がいなければ、間隔を待たずに補充する
    if (CountWandering() == 0)
    {
        Spawn();
        // 補充の直後に間隔ぶんの出現が重ならないよう、数え直す
        ResetSpawnTimer();
        return;
    }

    spawnTimer_ += deltaTime;
    if (spawnTimer_ < spawnInterval_) return;

    Spawn();
    ResetSpawnTimer();
}

size_t KamisamaDirector::CountWandering() const
{
    size_t count = 0;
    for (const Kamisama* kamisama : kamisamas_)
    {
        if (kamisama && kamisama->IsWandering())
        {
            ++count;
        }
    }
    return count;
}

void KamisamaDirector::ResetSpawnTimer()
{
    spawnTimer_ = 0.f;

    // 最小と最大が逆に設定されていても、最小の値で出るようにする
    float max = spawnIntervalMax_;
    if (max < spawnIntervalMin_)
    {
        max = spawnIntervalMin_;
    }
    spawnInterval_ = Tako::RandomEngine::GetInstance()->GetFloat(spawnIntervalMin_, max);
}

#ifdef TAKO_EDITOR
bool KamisamaDirector::DrawCustomImGui()
{
    ImGui::SeparatorText("Debug");

    // 編集中に出すと、かみさまがシーンに残って一緒に保存されるので、Play 中だけ押せる
    const bool playing = GetOwner()->GetScene()->IsPlaying();

    ImGui::BeginDisabled(!playing || !CanSpawn());
    if (ImGui::Button("Spawn Wandering"))
    {
        Spawn();// Spawn の中の Initialize で徘徊から始まる
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    ImGui::Text("%zu / %d", kamisamas_.size(), kMaxKamisamaCount);

    if (!playing)
    {
        ImGui::TextDisabled("(Play only)");
    }
    else
    {
        ImGui::Text("Wandering: %zu", CountWandering());
        ImGui::Text("Next spawn: %.1f / %.1f sec", spawnTimer_, spawnInterval_);
    }

    // 保存する値（TPROPERTY）は変えていない
    return false;
}
#endif
