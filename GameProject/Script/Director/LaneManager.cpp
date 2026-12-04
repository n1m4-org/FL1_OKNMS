#include "LaneManager.h"

#include <vector>
#include <Actor.h>
#include <BaseScene.h>
#include <RandomEngine.h>
#include <utility/GameLog.h>

#include "Eating/Plate.h"

#include "Entity/Akuryo.h"
#include "Entity/Kamisama.h"

#ifdef TAKO_EDITOR
#include "imgui.h"
#endif

namespace
{
    // レーンの位置（かみさまが移動する先）
    constexpr Tako::Vector3 kLeftLanePos  = { -5.0f, 0.0f, -20.0f };
    constexpr Tako::Vector3 kRightLanePos = {  5.0f, 0.0f, -20.0f };

    constexpr const char* kAkuryoPrefab = "Akuryo";
    constexpr Tako::Vector3 kAkuryoSpawnPosition = {0.f, 4.f, -20.f };
}

void LaneManager::Awake()
{
    akuryos_.clear();
    SetupLane(Lane::Side::Left,  kLeftLanePos,  plateLeft_);
    SetupLane(Lane::Side::Right, kRightLanePos, plateRight_);
}

void LaneManager::Tick(float deltaTime) {
    std::vector<Lane*> candidate;
    for (auto& lane : lanes_)
    {
        if (!lane) continue;

        auto akuryo = lane->GetAkuryo();
        if (akuryo && akuryo->IsWaiting()) lane->DetachAkuryo();

        if (lane->HasAkuryo()) continue;

        auto kam = lane->GetKamisama();
        if (kam && kam->IsEating()) candidate.push_back(lane.get());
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

void LaneManager::LateTick(float deltaTime)
{
    for (auto& lane : lanes_)
    {
        if (!lane) continue;

        auto akuryo = lane->GetAkuryo();
        if (akuryo && akuryo->IsDefeated()) lane->DetachAkuryo();
    }

    std::erase_if(akuryos_, [](Akuryo* akuryo) 
    {
        if (!akuryo || !akuryo->IsDefeated()) return false;

        akuryo->GetOwner()->Destroy();
        return true;
    });
}

#ifdef TAKO_EDITOR
bool LaneManager::DrawCustomImGui()
{
    ImGui::SeparatorText("Debug Akuryo");

    // 編集中に出すと、悪霊がシーンに残って一緒に保存されるので、Play 中だけ押せる
    const bool playing = GetOwner()->GetScene()->IsPlaying();

    ImGui::BeginDisabled(!playing || !CanSpawnAkuryo());
    if (ImGui::Button("Spawn Akuryo"))
    {
        SpawnAkuryo();// Spawn の中の Initialize で Waiting から始まり、次の Tick で相手が決まる
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    ImGui::Text("%zu / %zu", akuryos_.size(), static_cast<size_t>(Lane::Side::Count));

    if (!playing)
    {
        ImGui::TextDisabled("(Play only)");
    }

    // 保存する値（TPROPERTY）は変えていない
    return false;
}
#endif

Lane* LaneManager::FindBySide(Lane::Side side) const
{
    if (Lane::Side::Count <= side) return nullptr;

    return lanes_[static_cast<size_t>(side)].get();
}

void LaneManager::SpawnAkuryo()
{
    if (!CanSpawnAkuryo()) return;

    auto actor = GetOwner()->GetScene()->Spawn(kAkuryoPrefab);

    if(!actor) return;

    auto akuryo = actor->GetScript<Akuryo>();

    if (!akuryo)
    {
        actor->Destroy();
        return;
    }

    akuryo->Initialize(kAkuryoSpawnPosition);
    akuryos_.push_back(akuryo);
}

bool LaneManager::CanSpawnAkuryo() const
{
    // 1 レーンに 1 体までなので、全体ではレーンの数まで
    return akuryos_.size() < static_cast<size_t>(Lane::Side::Count);
}

void LaneManager::SetupLane(Lane::Side side, const Tako::Vector3& position, const Tako::ActorRef& plateRef)
{
    Tako::Actor* actor = GetOwner()->Resolve(plateRef);
    Plate* plate = actor ? actor->GetScript<Plate>() : nullptr;
    if (!plate)
    {
        GameLog::Error(*this, "Plate is not set for lane {}", static_cast<int>(side));
    }

    // Play をやり直しても、作り直して上書きする
    auto& lane = lanes_[static_cast<size_t>(side)];
    lane = std::make_unique<Lane>();
    lane->Initialize(position, plate, side);
}
