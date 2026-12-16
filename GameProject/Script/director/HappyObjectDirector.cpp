#include "HappyObjectDirector.h"

#include <utility/GameLog.h>
#include <utility/ShuffleArray.h>

// TakoEngine
#include <RandomEngine.h>
#include <Actor.h>
#include <BaseScene.h>
#include <MeshComponent.h>
#include <Object3d.h>
#include <AnimationPlayer.h>

#ifdef TAKO_EDITOR
#include <utility/imgui/ImWidgetWrapper.h>
#endif // TAKO_EDITOR

#include <algorithm>
#include <cmath>
#include <Script/presentation/Despawner.h>


using namespace Tako;

void HappyObjectDirector::BeginPlay()
{
    // スナップ幅が有効な場合は、スナップIDとX座標の対応表を作成する
    if (snapWidth_ > 0.0f)
    {
        CreateSnappedTable();
    }
}

void HappyObjectDirector::Tick(float deltaTime)
{
}

#ifdef TAKO_EDITOR
bool HappyObjectDirector::DrawCustomImGui()
{
    ImGui::Separator();

    const bool playing = GetOwner()->GetScene()->IsPlaying();

    if (!playing)
    {
        ImGui::TextRed("以下の操作はプレイ中のみ実行が可能です");
    }

    ImGui::BeginDisabled(!playing);

    if (ImGui::ButtonColored("Spawn", ImGui::blueHSV, { 0.0f, 50.0f }))
    {
        Spawn();
    }

    ImGui::SameLine();

    if (ImGui::ButtonColored("Regenerate all", ImGui::blueHSV, { 0.0f, 50.0f }))
    {
        DestroyAll();

        for (int i = 0; i < numSpawn_; ++i)
        {
            Spawn();
        }
    }

    if (ImGui::BeginPopupContextItem())
    {
        ImGui::DragInt("生成する数", &numSpawn_, 0.1f, 1, 0);
        ImGui::EndPopup();
    }

    ImGui::SameLine();

    if (ImGui::ButtonColored("Destroy all", ImGui::redHSV, { 0.0f, 50.0f }))
    {
        DestroyAll();
    }

    ImGui::EndDisabled();


    /// デバッグ用に生成済みのスナップIDとX座標の対応表を表示する
    if (ImGui::CollapsingHeader("Snap Table"))
    {
        if (snapIdToXTable_.empty())
        {
            ImGui::Text("Snap table is empty");
        }
        else
        {
            if (ImGui::ButtonColored("Open Table Window", ImGui::blueHSV))
            {
                showSnapTable_ = !showSnapTable_;
            }

            if (showSnapTable_)
            {
                if(ImGui::Begin("Snap Table", &showSnapTable_))
                {
                    ImGuiSnapTable();
                }
                ImGui::End();
            }
            
        }

        if (snapIdQueue_.empty())
        {
            ImGui::Text("Snap queue is empty");
        }
        else
        {
            ImGui::Text("Snap queue: ");
            const auto& style = ImGui::GetStyle();
            float childHeight = ImGui::GetTextLineHeight() + style.ScrollbarSize + style.WindowPadding.y * 2.0f;
            bool isChildVisible = ImGui::BeginChild("SnapQueue", ImVec2(-100, childHeight), true, ImGuiWindowFlags_HorizontalScrollbar);
            if (isChildVisible)
            {
                for (const auto& snapId : snapIdQueue_)
                {
                    ImGui::Text("%d ", snapId);
                    ImGui::SameLine();
                }
            }
            ImGui::EndChild();
        }

        if (ImGui::ButtonColored("Regenerate Snap Table", ImGui::blueHSV))
        {
            CreateSnappedTable();
        }
    }

    return true;
}

void HappyObjectDirector::DestroyAll()
{
    std::ranges::sort(happyObjects_, std::greater{}, [](Actor* a)
    {
        return a->GetTransform().translate.x;
    });

    // デスポーンを少しだけ遅らせるため
    float delay = 0.0f;

    for (auto* pActor : happyObjects_)
    {
        if (auto d = pActor->GetScript<Despawner>())
        {
            d->Despawn(delay);
            delay += despawnInterval_;
        }
        else
        {
            pActor->Destroy();
        }
    }

    happyObjects_.clear();
}

#endif // TAKO_EDITOR


void HappyObjectDirector::Spawn()
{
    auto pHappyObject = GetOwner()->GetScene()->Spawn("Pf_HappyObject");
    happyObjects_.push_back(pHappyObject);


    /// 座標をランダム生成して設定
    auto& tf = pHappyObject->GetTransform();
    tf.translate = GeneratePosition();


    /// スケールを設定（オプション）
    if (prefabScaleOverride_.has_value())
    {
        tf.scale = prefabScaleOverride_.value();
    }


    /// モデルをランダムで設定
    auto meshComp = pHappyObject->GetComponent<MeshComponent>();
    if (!meshComp)
    {
        GameLog::Error(*this, "Prefab に MeshComponentが見つかりませんでした");
        return;
    }


    // MeshComponent にモデルを設定
    SetRandomModel(meshComp);


    // アニメーションを再生する
    if (!spawnAnimationName_.empty())
    {
        meshComp->GetObject3d()->GetAnimator().Play(spawnAnimationName_);
    }
}

void HappyObjectDirector::SetRandomModel(Tako::MeshComponent* component)
{
    /// モデルをランダムに設定する
    /// プロパティに設定されたモデルのパスからランダムに選択する


    // モデルのパスが空の場合はエラーを出力して終了
    if (happyObjectModelPathes_.empty())
    {
        GameLog::Error(*this, "happyObjectModelPathes_ が空です");
        return;
    }

    // 配列のサイズ - 1 を最大としたランダムなインデックスを生成
    int size = static_cast<int>(happyObjectModelPathes_.size());
    int randomIndex = RandomEngine::GetInstance()->GetInt(0, size - 1);


    // ランダムに選択されたモデルのパスを取得
    const auto& modelPath = happyObjectModelPathes_[randomIndex];


    // MeshComponent にモデルを設定
    component->SetModel(modelPath);
}

Tako::Vector3 HappyObjectDirector::GeneratePosition()
{
    Vector3 p = {};

    /// X軸の範囲からランダムに生成
    float x = RandomEngine::GetInstance()->GetFloat(spawnRangeX_.x, spawnRangeX_.y);

    /// スナップが有効な場合は、スナップ幅に従って座標を取得する
    bool snapEnabled = true;
    snapEnabled &= !snapIdQueue_.empty();
    snapEnabled &= snapWidth_ > 0.0f;


    if (snapEnabled)
    {
        auto snapXOpt = PickSpawnX();

        if (snapXOpt.has_value())
        {
            x = snapXOpt.value();
        }
    }

    float y = spawnY_;
    float z = spawnZ_;

    // X軸の位置を正規化して、半径0.5の円の範囲内に収める
    float nX = (x - spawnRangeX_.x) / (spawnRangeX_.y - spawnRangeX_.x) - 0.5f;

    // 半径0.5の円の範囲内に収めるために、Z軸の位置を計算する
    float nZ = std::sqrtf(std::max(0.5f * 0.5f - nX * nX, 0.0f));

    // Z軸の位置をふくらませる
    z += nZ * spawnWidthZ_;

    return Vector3(x, y, z);
}

std::optional<float> HappyObjectDirector::PickSpawnX()
{
    // キューが空の場合は、スナップ幅に従ってランダムなX座標を生成する
    if (snapIdQueue_.empty())
    {
        return std::nullopt;
    }

    SnapId snapId = snapIdQueue_.back();
    snapIdQueue_.pop_back();

    return snapIdToXTable_.at(snapId);
}

void HappyObjectDirector::CreateSnappedTable()
{
    if (snapWidth_ <= 0.0f)
    {
        GameLog::Error(*this, "snapWidth_ が 0 以下です。スナップ幅を正の値に設定してください");
        return;
    }

    const float minX = spawnRangeX_.x;
    const float maxX = spawnRangeX_.y;
    const SnapId minSnapId = static_cast<SnapId>(std::ceil((minX - snapOffset_) / snapWidth_));
    const SnapId maxSnapId = static_cast<SnapId>(std::floor((maxX - snapOffset_) / snapWidth_));


    /// スナップIDのランダム化されたキューを作成する
    snapIdQueue_.clear();
    for (SnapId snapId = minSnapId; snapId <= maxSnapId; ++snapId)
    {
        snapIdQueue_.push_back(snapId);
    }

    // シャッフルしてランダムな順序にする
    ShuffleArray(snapIdQueue_);


    /// スナップIDとX座標の対応表を作成する
    snapIdToXTable_.clear();
    for (SnapId snapId = minSnapId; snapId <= maxSnapId; ++snapId)
    {
        float x = snapId * snapWidth_ + snapOffset_;
        snapIdToXTable_.emplace(snapId, x);
    }
}

#ifdef TAKO_EDITOR
void HappyObjectDirector::ImGuiSnapTable()
{
    if (ImGui::BeginTable("SnapTable", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
    {
        ImGui::TableSetupColumn("SnapId", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("X");
        ImGui::TableHeadersRow();
        for (const auto& [snapId, x] : snapIdToXTable_)
        {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%d", snapId);
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%.3f", x);
        }
        ImGui::EndTable();
    }
}
#endif // TAKO_EDITOR
