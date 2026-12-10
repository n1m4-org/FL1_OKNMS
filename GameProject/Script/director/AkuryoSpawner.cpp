#include "AkuryoSpawner.h"

#include <Actor.h>
#include <BaseScene.h>
#include <RandomEngine.h>
#include <utility/GameLog.h>
#include <utility/Sound.h>

#include "LaneManager.h"
#include "entity/Akuryo.h"
#include "entity/Kamisama.h"

#ifdef TAKO_EDITOR
#include <format>
#include <string>
#include "imgui.h"
#endif

namespace
{
    constexpr const char* kAkuryoPrefab = "Akuryo";
    constexpr Tako::Vector3 kAkuryoSpawnPosition = { 0.f, 4.f, -20.f };
}

void AkuryoSpawner::BeginPlay()
{
    akuryos_.clear();
    waitTimer_ = 0.f;
    lotteryTimer_ = 0.f;
    hasLottery_ = false;

    Tako::Actor* actor = GetOwner()->Resolve(laneManager_);
    if (actor)
    {
        pLaneManager_ = actor->GetScript<LaneManager>();
    }
    if (!pLaneManager_)
    {
        GameLog::Error(*this, "LaneManager is not set");
    }
}

void AkuryoSpawner::Tick(float deltaTime)
{
    if (!pLaneManager_) return;

    AssignToLanes();
    UpdateAutoSpawn(deltaTime);
}

void AkuryoSpawner::LateTick([[maybe_unused]] float deltaTime)
{
    if (!pLaneManager_) return;

    for (const auto& lane : pLaneManager_->GetLanes())
    {
        if (!lane) continue;

        auto akuryo = lane->GetAkuryo();
        if (akuryo && akuryo->IsDefeated()) lane->DetachAkuryo();
    }

    // Actor が消えるのは次のフレームの頭。ポインタはここで手放す
    std::erase_if(akuryos_, [](Akuryo* akuryo)
    {
        if (!akuryo || !akuryo->IsDefeated()) return false;

        akuryo->GetOwner()->Destroy();
        return true;
    });
}

#ifdef TAKO_EDITOR
bool AkuryoSpawner::DrawCustomImGui()
{
    ImGui::SeparatorText("Debug");

    // 編集中に出すと、悪霊がシーンに残って一緒に保存されるので、Play 中だけ押せる
    const bool playing = GetOwner()->GetScene()->IsPlaying();

    ImGui::BeginDisabled(!playing || !pLaneManager_ || !CanSpawn());
    if (ImGui::Button("Spawn Akuryo"))
    {
        Spawn();// Spawn の中の Initialize で Waiting から始まり、次の Tick で相手が決まる
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    ImGui::Text("%zu / %zu", akuryos_.size(), static_cast<size_t>(Lane::Side::Count));

    if (!playing)
    {
        ImGui::TextDisabled("(Play only)");
    }
    else
    {
        DrawAutoSpawnStatus();
    }

    return false;
}

void AkuryoSpawner::DrawAutoSpawnStatus() const
{
    ImGui::SeparatorText("Auto Spawn");

    if (waitTimer_ < waitTime_)
    {
        float progress = 1.f;
        if (0.f < waitTime_)
        {
            progress = waitTimer_ / waitTime_;
        }
        const std::string label = std::format("Wait {:.1f} sec", waitTime_ - waitTimer_);
        ImGui::ProgressBar(progress, ImVec2(-1.f, 0.f), label.c_str());
    }
    else if (!CanSpawn())
    {
        ImGui::TextDisabled("Full (no lottery)");
    }
    else
    {
        const std::string label = std::format("Lottery in {:.1f} sec ({:.0f}%)", lotteryInterval_ - lotteryTimer_, spawnChance_ * 100.f);
        ImGui::ProgressBar(lotteryTimer_ / lotteryInterval_, ImVec2(-1.f, 0.f), label.c_str());
    }

    if (!hasLottery_)
    {
        ImGui::TextDisabled("Last: -");
    }
    else if (lastLotteryHit_)
    {
        ImGui::TextColored({ 0.4f, 0.9f, 0.4f, 1.f }, "Last: Hit (%.2f < %.2f)", lastLotteryRoll_, spawnChance_);
    }
    else
    {
        ImGui::Text("Last: Miss (%.2f >= %.2f)", lastLotteryRoll_, spawnChance_);
    }
}
#endif

void AkuryoSpawner::Spawn()
{
    if (!CanSpawn()) return;

    auto actor = GetOwner()->GetScene()->Spawn(kAkuryoPrefab);
    if (!actor) return;

    auto akuryo = actor->GetScript<Akuryo>();
    if (!akuryo)
    {
        GameLog::Error(*this, "The prefab \"{}\" has no Akuryo script", kAkuryoPrefab);
        actor->Destroy();
        return;
    }

    akuryo->Initialize(kAkuryoSpawnPosition);
    akuryos_.push_back(akuryo);
    Sound::Play(GetOwner(), "SE_EvilAppear");

    waitTimer_ = 0.f;
    lotteryTimer_ = 0.f;
}

bool AkuryoSpawner::CanSpawn() const
{
    // 1 レーンに 1 体までなので、全体ではレーンの数まで
    return akuryos_.size() < static_cast<size_t>(Lane::Side::Count);
}

void AkuryoSpawner::UpdateAutoSpawn(float deltaTime)
{
    if (waitTimer_ < waitTime_)
    {
        waitTimer_ += deltaTime;
        return;
    }

    if (!CanSpawn()) return;

    lotteryTimer_ += deltaTime;
    if (lotteryTimer_ < lotteryInterval_) return;

    lotteryTimer_ = 0.f;

    lastLotteryRoll_ = Tako::RandomEngine::GetInstance()->GetFloat(0.f, 1.f);
    lastLotteryHit_ = lastLotteryRoll_ < spawnChance_;
    hasLottery_ = true;

    if (!lastLotteryHit_) return;

    Spawn();
}

void AkuryoSpawner::AssignToLanes()
{
    std::vector<Lane*> candidate;
    for (const auto& lane : pLaneManager_->GetLanes())
    {
        if (!lane) continue;

        // 取りつく前に相手がいなくなった悪霊は、待機に戻っているのでレーンから外す
        auto akuryo = lane->GetAkuryo();
        if (akuryo && akuryo->IsWaiting()) lane->DetachAkuryo();

        if (lane->HasAkuryo()) continue;

        auto kamisama = lane->GetKamisama();
        if (kamisama && kamisama->IsEating()) candidate.push_back(lane.get());
    }

    for (auto akuryo : akuryos_)
    {
        if (candidate.empty()) break;
        if (!akuryo || !akuryo->IsWaiting()) continue;

        size_t choice = Tako::RandomEngine::GetInstance()->GetInt(0, static_cast<int>(candidate.size()) - 1);
        auto dest = candidate.at(choice);
        dest->AttachAkuryo(akuryo);
        akuryo->BeginApproach(dest);

        candidate.erase(candidate.begin() + choice);
    }
}
