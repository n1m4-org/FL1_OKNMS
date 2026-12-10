#include "GroundFog.h"
#include "Actor.h"
#include "DX12Basic.h"
#include "Logger.h"
#include "MeshComponent.h"
#include "Object3d.h"
#include "PostProcess.h"
#include "Renderer.h"
#include "RtvManager.h"
#include "Vector4.h"

#include <algorithm>
#include <cmath>

using Tako::operator""_id;

namespace {
    constexpr uint32_t kResolution = 256;  // 流れを解く格子の、一辺のマスの数
    constexpr uint32_t kMeshCells  = 128;  // モデル（fog_grid.obj）の一辺の分割数。窓は、この 1 マス単位で動かす
    constexpr size_t   kMaxSplats  = 16;

    // FogSim.PS.hlsl の同じ名前の構造体と一致させること
    struct Splat {
        Tako::Vector4 segment;
        Tako::Vector4 shape;
        Tako::Vector4 motion;
    };

    struct SimParams {
        Tako::Vector4 window;
        Tako::Vector4 frame;
        Tako::Vector4 flow;
        Tako::Vector4 field;
        Tako::Vector4 count;
        Splat         splats[kMaxSplats];
    };

    enum Pass : size_t { kVelocity, kDivergence, kPressure, kProject, kField };

    constexpr const wchar_t* kShaderFile = L"resources/Shaders/GroundFog/FogSim.PS.hlsl";
    constexpr const wchar_t* kEntries[]  = { L"Velocity", L"Divergence", L"Pressure", L"Project", L"Field" };  // Pass の順
    constexpr float          kMaxStep    = 1.0f / 30.0f;  // 1 回に進める時間の上限（フレームが落ちても、霧が格子を何マスも飛び越えない）
    constexpr float          kFreshShift = 10.0f;         // 前の結果の UV が全部窓の外になる、窓のずれ
    // field_ は、Mesh の頂点シェーダーも読む（PIXEL_SHADER_RESOURCE だけでは、デバッグレイヤーがエラーにする）
    constexpr D3D12_RESOURCE_STATES kReadable = D3D12_RESOURCE_STATE_ALL_SHADER_RESOURCE;
}

void GroundFog::BeginPlay() {
    Tako::DX12Basic* dx12 = Tako::Renderer::GetInstance()->GetDX12Basic();
    object_ = GetOwner()->GetComponent<Tako::MeshComponent>()->GetObject3d();

    bool isCompiled = true;
    for (size_t i = 0; i < kPassCount; ++i) {
        shaders_[i] = dx12->GetShaderLibrary().TryGet({ kShaderFile, Tako::ShaderStage::Pixel, kEntries[i] });
        isCompiled &= shaders_[i] != nullptr;
    }
    // RenderTexture::Create は、RTV が尽きていると番兵の 0 番へ書いてしまうので、先に空きを数える（0 番は数に入っていない）
    const uint32_t freeRtvs = Tako::RtvManager::kMaxRTVCount - 1 - Tako::RtvManager::GetInstance()->GetAllocatedCount();
    if (!isCompiled || freeRtvs < flow_.size() + field_.size()) {
        Tako::Logger::Log("GroundFog: the simulation is off (FogSim.PS.hlsl did not compile, or free RTVs %u < 4)\n", freeRtvs);
        return;
    }
    for (Tako::RenderTexture* texture : { &flow_[0], &flow_[1], &field_[0], &field_[1] }) {
        texture->Create(dx12, kResolution, kResolution, DXGI_FORMAT_R16G16B16A16_FLOAT, Tako::Color{});
    }
    isReady_     = true;
    isFresh_     = true;
    pendingTime_ = 0.0f;
}

void GroundFog::LateTick(float deltaTime) {
    if (!isReady_) {
        return;
    }
    Tako::Actor* owner = GetOwner();
    // 窓はモデルの 1 マス単位で動かす（頂点も格子も、霧に対して滑らない）
    const float   cell   = windowSize_ / kMeshCells;
    Tako::Vector3 center = owner->GetWorldPosition();
    if (const Tako::Actor* target = owner->Resolve(target_)) {
        const Tako::Vector3 position = target->GetWorldPosition();
        center.x = std::round(position.x / cell) * cell;
        center.z = std::round(position.z / cell) * cell;
    }
    owner->SetWorldPosition(center);
    owner->GetTransform().scale = { windowSize_, 1.0f, windowSize_ };
    origin_ = { center.x - windowSize_ * 0.5f, center.z - windowSize_ * 0.5f };

    pendingTime_ = (std::min)(pendingTime_ + deltaTime, kMaxStep);
    if (pendingTime_ > 0.0f) {
        // 描画物へ値が写るのは Mesh の Draw の中。流れを進める Draw より前のここで、これから書く側を渡しておく
        object_->GetMaterialProperties().SetTexture("gFogField", field_[1 - fieldIndex_].srvIndex);
    }
}

void GroundFog::Draw() {
    if (!isReady_ || pendingTime_ <= 0.0f) {
        return;
    }
    Tako::DX12Basic*         dx12 = Tako::Renderer::GetInstance()->GetDX12Basic();
    const Tako::ProfileScope scope(dx12->GetProfiler(), "Ground Fog Sim");

    for (Burst& burst : bursts_) {
        FogSplat    splat = burst.splat;
        const float fade  = burst.remaining / burst.seconds;
        splat.clear  *= fade;
        splat.source *= fade;
        splat.lift   *= fade;
        AddSplat(splat);
        burst.remaining -= pendingTime_;
    }
    std::erase_if(bursts_, [](const Burst& burst) { return burst.remaining <= 0.0f; });

    // 静止から始めるときは、前の結果が全部窓の外になるずれを渡す（シェーダーが静止の値に置き換える）
    isFresh_ |= windowSize_ != steppedSize_;
    const Tako::Vector2 shift = isFresh_ ? Tako::Vector2{ kFreshShift, kFreshShift } : (origin_ - steppedOrigin_) / windowSize_;

    SimParams params{};
    params.window = { origin_.x, origin_.y, windowSize_, windowSize_ / kResolution };
    params.frame  = { shift.x, shift.y, pendingTime_, time_ };
    params.flow   = { calm_, swirl_, windSpeed_, windScale_ };
    params.field  = { recover_, liftDecay_, inflow_, driftDecay_ };
    params.count  = { static_cast<float>(splats_.size()), 0.0f, 0.0f, 0.0f };
    for (size_t i = 0; i < splats_.size(); ++i) {
        const FogSplat& splat = splats_[i];
        params.splats[i] = { { splat.from.x, splat.from.y, splat.to.x, splat.to.y },
                             { splat.radius, splat.clear, splat.source, splat.lift },
                             { splat.velocity.x, splat.velocity.y, splat.drag, 0.0f } };
    }
    const D3D12_GPU_VIRTUAL_ADDRESS constants = dx12->GetUploadAllocator().Push(params);

    Tako::CommandContext&       context = dx12->GetContext();
    const Tako::PostEffectFrame frame{ .dx12 = dx12 };
    // 最後に書いた flow_ と field_ を読んで、output へ描く
    const auto draw = [&](Pass pass, Tako::RenderTexture& output) {
        context.Transition(flow_[flowIndex_].resource, kReadable);
        context.Transition(field_[fieldIndex_].resource, kReadable);
        context.Transition(output.resource, D3D12_RESOURCE_STATE_RENDER_TARGET);
        Tako::CommandContext::ShaderBinder binder = Tako::BeginFullScreen(frame, *shaders_[pass], output);
        binder.BindCBV("gSim"_id, constants);
        binder.BindSRV("gFlow"_id, flow_[flowIndex_].srvIndex);
        binder.BindSRV("gField"_id, field_[fieldIndex_].srvIndex);
        Tako::DrawFullScreen(frame);
    };
    const auto drawFlow = [&](Pass pass) {
        draw(pass, flow_[1 - flowIndex_]);
        flowIndex_ = 1 - flowIndex_;
    };
    drawFlow(kVelocity);
    drawFlow(kDivergence);
    for (int32_t i = 0; i < pressureIterations_; ++i) {
        drawFlow(kPressure);
    }
    drawFlow(kProject);
    draw(kField, field_[1 - fieldIndex_]);
    fieldIndex_ = 1 - fieldIndex_;
    // この後のシーンの描画で、Mesh のシェーダーが読む
    context.Transition(field_[fieldIndex_].resource, kReadable);

    steppedOrigin_ = origin_;
    steppedSize_   = windowSize_;
    time_         += pendingTime_;
    pendingTime_   = 0.0f;
    isFresh_       = false;
    splats_.clear();
}

void GroundFog::EndPlay() {
    if (!isReady_) {
        return;
    }
    // Edit に戻った後は、マテリアルの既定のテクスチャ（白 = 静止の霧）で描く
    object_->GetMaterialProperties().Clear("gFogField");
    for (Tako::RenderTexture* texture : { &flow_[0], &flow_[1], &field_[0], &field_[1] }) {
        texture->Release();
    }
    isReady_ = false;
}

void GroundFog::AddSplat(const FogSplat& splat) {
    if (isReady_ && splats_.size() < kMaxSplats) {
        splats_.push_back(splat);
    }
}

void GroundFog::AddBurst(const FogSplat& splat, float seconds) {
    if (seconds > 0.0f) {
        bursts_.push_back({ splat, seconds, seconds });
    }
}

float GroundFog::GetGroundHeight() const {
    return GetOwner()->GetWorldPosition().y;
}
