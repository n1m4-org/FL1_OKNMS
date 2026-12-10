#include "SatisfactionGauge.h"

#include "Actor.h"
#include "Mesh.h"
#include "MeshComponent.h"
#include "Model.h"
#include "ModelManager.h"
#include "ModelStruct.h"
#include "TextureManager.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>

#include "Camera.h"
#include "Renderer.h"

#ifdef TAKO_EDITOR
#include "ImGui.h"
#endif

void SatisfactionGauge::BeginPlay()
{
    RebuildGauge();

    start_ = std::chrono::system_clock::now();
}

void SatisfactionGauge::Tick([[maybe_unused]] float deltaTime)
{
    // 要素の変更があったフレームのみゲージのリビルド
    if (isGaugeDirty_)
    {
        RebuildGauge();
        isGaugeDirty_ = false;
    }

    if (Tako::Camera* camera = *Tako::Renderer::GetInstance()->GetCamera()) {
        constexpr float kHalfPi = std::numbers::pi_v<float> * 0.5f;

        const Tako::Vector3 cameraRotate = camera->GetRotate();

        // 親の回転を打ち消す 
        const Tako::Actor* parent = GetOwner()->GetParent();
        const float parentYaw = parent ? parent->GetTransform().rotate.y : 0.0f;

        GetOwner()->GetTransform().rotate =
        {
            cameraRotate.x - kHalfPi,
            cameraRotate.y - parentYaw,
            cameraRotate.z
        };
    }

    Decay();
}

#ifdef TAKO_EDITOR
bool SatisfactionGauge::DrawCustomImGui()
{
    ImGui::SeparatorText("Gauge");
    isGaugeDirty_ |= ImGui::DragFloat("Percentage", &percentage_, 1.f, 0.f, 100.f);

    if(ImGui::Button("Charge"))
    {
        Charge(chargeBuf_);
    }

    ImGui::SameLine();

    ImGui::DragFloat("##charge", &chargeBuf_, 1.f, 1.f, 99.f - percentage_);

    if(ImGui::Button("Reduce"))
    {
        Reduce(reduceBuf_);
    }

    ImGui::SameLine();

    ImGui::DragFloat("##reduce", &reduceBuf_, 1.f, 1.f, 99.f - percentage_);

    ImGui::SeparatorText("Decay");

    if (ImGui::Button("Amount"))
    {
        decay_ = decayBuf_;
    }

    ImGui::SameLine();

    ImGui::DragFloat("##decay", &decayBuf_, 1.f, 0.f, 99.f - percentage_);

    if (ImGui::Button("Interval"))
    {
        decayInterval_ = intervalBuf_;
    }

    ImGui::SameLine();

    ImGui::DragFloat("##interval", &intervalBuf_, 0.1f, 0.f, 100.f);

    // 保存する値（TPROPERTY）は変えていない
    return false;
}
#endif

void SatisfactionGauge::Charge(const float value)
{
    Apply(value);
}

void SatisfactionGauge::Reduce(const float value)
{
	Apply(-value);
}

void SatisfactionGauge::SetDecay(const float value, const float interval)
{
    decay_ = value;
    decayInterval_ = interval;
}

bool SatisfactionGauge::IsFull() const 
{
    return 100.f <= percentage_;
}

void SatisfactionGauge::RebuildGauge()
{
    if (Tako::MeshComponent* mesh = GetOwner()->GetComponent<Tako::MeshComponent>())
    {
        mesh->SetGeneratedModel(CreateGaugeModel());
    }
}

std::unique_ptr<Tako::Model> SatisfactionGauge::CreateGaugeModel() const
{
    constexpr float kDegToRad = std::numbers::pi_v<float> / 180.f;

    const float sweep = kMaxAngle_ * (percentage_ / 100.f) * kDegToRad;
    const float start = kCenterAngle_ * kDegToRad - sweep / 2.f;

    // 背景のモデル（読み込み時に x を反転、UV を上下反転）と同じ UV にして、絵を重ねる
    auto makeVertex = [](float x, float z)
    {
        Tako::VertexData vertex{};
        vertex.position = { x, 0.f, z, 1.f };
        vertex.texcoord = { 0.5f - 0.5f * x, 0.5f - 0.5f * z };
        vertex.normal   = { 0.f, 1.f, 0.f };
        return vertex;
    };

    // 中心から外周への扇
    std::vector<Tako::VertexData> vertices;
    vertices.reserve(kSegments_ + 2);
    vertices.push_back(makeVertex(0.f, 0.f));
    for (uint32_t i = 0; i <= kSegments_; ++i)
    {
        const float theta = start + sweep * static_cast<float>(i) / static_cast<float>(kSegments_);
        vertices.push_back(makeVertex(std::cos(theta), std::sin(theta)));
    }

    std::vector<uint32_t> indices;
    indices.reserve(kSegments_ * 3);
    for (uint32_t i = 0; i < kSegments_; ++i)
    {
        indices.push_back(0);
        indices.push_back(i + 2);
        indices.push_back(i + 1);
    }

    Tako::ModelBasic* basic = Tako::ModelManager::GetInstance()->GetModelBasic();

    Tako::TextureData textureData{};
    textureData.textureIndex = Tako::TextureManager::GetInstance()->GetEngineDefaultSRVIndex("white.dds");
    textureData.baseColor = { 1.f, 1.f, 1.f, 1.f };

    auto mesh = std::make_unique<Tako::Mesh>();
    mesh->Initialize(basic, vertices, indices, textureData);
    mesh->SetTexture(texture_);

    auto model = std::make_unique<Tako::Model>();
    model->InitializeFromPrimitive(basic, std::move(mesh), "<SatisfactionGauge>");
    return model;
}

void SatisfactionGauge::Decay()
{
    if(decay_ <= 0.f) return;
    if(decayInterval_ <= 0.5f) return;

    auto end = std::chrono::system_clock::now();

    if (decayInterval_ <= std::chrono::duration<float>(end - start_).count())
    {
        Apply(-decay_);
        
        start_ = std::chrono::system_clock::now();
    }
}

void SatisfactionGauge::Apply(float delta)
{
    percentage_ += delta;
    percentage_ = std::clamp(percentage_, 0.f, 100.f);
	isGaugeDirty_ = true;
}
