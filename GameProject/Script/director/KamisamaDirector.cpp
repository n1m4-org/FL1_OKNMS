#include "KamisamaDirector.h"


#include <Actor.h>
#include <BaseScene.h>
#include <RandomEngine.h>

// 仮
#include <Input.h>

#include "Script/entity/Kamisama.h"
#include "Script/director/LaneManager.h"
#include <utility/GameLog.h>

#ifdef TAKO_EDITOR
#include "imgui.h"
#endif

constexpr static int kMaxKamisamaCount = 10;

// スポーン範囲(x, z)の範囲
constexpr float kSpawnRangeX = 15.0f;
constexpr float kSpawnRangeZ = 10.0f;

// フロアを基準としたプレイヤーのy座標
constexpr float kPlayerY = 2.0f;

// resources/Json/Prefabs にあるかみさまのプレハブ
constexpr const char* kKamisamaPrefab = "Kamisama";

void KamisamaDirector::BeginPlay()
{
    kamisamas_.clear();
    kamisamas_.reserve(kMaxKamisamaCount);

    Tako::Actor* actor = GetOwner()->Resolve(laneManager_);
    pLaneManager_ = actor ? actor->GetScript<LaneManager>() : nullptr;
    if (!pLaneManager_)
    {
        GameLog::Error(*this, "LaneManager is not set");
    }

    Spawn();
    Spawn();
}

void KamisamaDirector::Tick([[maybe_unused]] float deltaTime)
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

        if (!lane->IsAttached())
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

Kamisama* KamisamaDirector::Spawn()
{
    if (!CanSpawn())
    {
        return nullptr;
    }

    Tako::Actor* actor = GetOwner()->GetScene()->Spawn(kKamisamaPrefab);
    Kamisama* kamisama = actor ? actor->GetScript<Kamisama>() : nullptr;
    if (!kamisama)
    {
        GameLog::Error(*this, "The prefab \"{}\" is missing or has no Kamisama script", kKamisamaPrefab);
        if (actor)
        {
            actor->Destroy();
        }
        return nullptr;
    }

    Tako::Vector3 spawnPos = { Tako::RandomEngine::GetInstance()->GetFloat(-kSpawnRangeX, kSpawnRangeX),
                            kPlayerY,
                            Tako::RandomEngine::GetInstance()->GetFloat(-kSpawnRangeZ, kSpawnRangeZ) };

    kamisama->Initialize(spawnPos);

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

    return kamisama.IsSatisfied();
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

    // 保存する値（TPROPERTY）は変えていない
    return false;
}
#endif
