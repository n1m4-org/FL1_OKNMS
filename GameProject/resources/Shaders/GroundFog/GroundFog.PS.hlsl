// 地面の霧：視線が霧の中を通る長さから濃さを決める。奥の物（gDepthTexture）までが近い所は薄くなるので、物との境目に線が出ない
#include "GroundFog.hlsli"
#include "Light.hlsli"

Texture2D<float> gDepthTexture : register(t9); // 不透明までを描いたシーンの深度（エンジンが渡す）

// 深度バッファの値を、視点からの奥行き（ビュー空間の z）に直す
float ViewDepthOf(float depth)
{
    float4 view = mul(float4(0.0, 0.0, depth, 1.0), gView.projInverse);
    return view.z / view.w;
}

// 模様を引く位置（位置 − 模様のずれ）が、位置に対して何倍の広さを覆うか（1 で元のまま、2 なら同じ広さに 2 倍の模様）
float PatternSqueeze(float2 fieldUv, float windowSize)
{
    float2 size;
    gFogField.GetDimensions(size.x, size.y);
    float2 texel = 1.0 / size;
    float2 alongX = gFogField.SampleLevel(gLinearClamp, fieldUv + float2(texel.x, 0.0), 0).ba
                  - gFogField.SampleLevel(gLinearClamp, fieldUv - float2(texel.x, 0.0), 0).ba;
    float2 alongZ = gFogField.SampleLevel(gLinearClamp, fieldUv + float2(0.0, texel.y), 0).ba
                  - gFogField.SampleLevel(gLinearClamp, fieldUv - float2(0.0, texel.y), 0).ba;
    alongX *= 0.5 * size.x / windowSize;
    alongZ *= 0.5 * size.y / windowSize;
    return (1.0 - alongX.x) * (1.0 - alongZ.y) - alongX.y * alongZ.x;
}

float4 main(FogVertex input) : SV_TARGET
{
    float4 field = gFogField.Sample(gLinearClamp, input.fieldUv);

    // 視線が霧の中を通る長さ：下の地面までと、奥の物までの、短い方
    float3 toPixel = input.worldPos - gView.worldPos;
    float range = length(toPixel);
    float toGround = input.thickness / max(-toPixel.y / range, 0.15);
    float sceneDepth = ViewDepthOf(gDepthTexture.SampleLevel(gPointClamp, input.pos.xy / gView.screenSize, 0));
    float toScene = max(sceneDepth - input.viewDepth, 0.0) * range / input.viewDepth;
    float path = min(toGround, toScene);

    // 模様は、流れでずれた位置で引く（流れに乗って伸び、渦を巻く）。時間でもゆっくり形を変える
    float3 patternPosition = float3((input.worldPos.xz - field.ba) * gMaterial.detailScale, gView.time * 0.12);
    // 引く位置を別のノイズでずらして、丸い塊を筋のある形に崩す
    float2 warp = float2(FogNoise(patternPosition * 0.5 + 17.0), FogNoise(patternPosition * 0.5 + 43.0)) - 0.5;
    float cloud = FogCloud(patternPosition + float3(warp * 2.0, 0.0));
    // 押し縮められた所は、模様を消して一様にする（縮んだ模様は細い同心の縞になり、水の波紋に見える）
    float detail = gMaterial.detail * (1.0 - smoothstep(1.2, 1.8, PatternSqueeze(input.fieldUv, input.windowSize)));
    // ノイズは 0.5 の周りに固まるので、幅を広げて、薄い所と濃い所をはっきり分ける
    float pattern = lerp(1.0, smoothstep(0.25, 0.75, cloud) * 2.0, detail);

    // 持ち上がった霧は、同じ量が高く広がった分と、空気に混ざって散る分で薄くする（盛り上がった所が、濃い塊や膜に見えない）
    float airy = saturate(1.0 - gMaterial.liftHeight * (1.0 - field.g) / max(input.thickness, 0.001));
    float alpha = 1.0 - exp(-gMaterial.density * field.r * pattern * path * airy * airy);
    alpha *= saturate(toScene / max(gMaterial.softDepth, 0.001)) * gMaterial.color.a;

    // ponytail: スポットライトと影は受けない。要るなら HalfTone.PS.hlsl と同じ形で足す
    // 持ち上がった所は、面の向きの陰影も弱める（滑らかな土手に見えない）
    float3 normal = normalize(lerp(float3(0.0, 1.0, 0.0), normalize(input.normal), airy));
    float3 light = gDirectionalLight.color.rgb * gDirectionalLight.intensity * lerp(1.0, saturate(dot(normal, -gDirectionalLight.direction)), gMaterial.lit);
    for (int i = 0; i < gNumPointLights; i++)
    {
        PointLight lamp = gPointLights[i];
        float attenuation = lamp.enable != 0 ? PointLightAttenuation(lamp, input.worldPos) : 0.0;
        float3 toLamp = normalize(lamp.position - input.worldPos);
        light += lamp.color.rgb * lamp.intensity * attenuation * lerp(1.0, saturate(dot(normal, toLamp)), gMaterial.lit);
    }

    return float4(gMaterial.color.rgb * (light + gMaterial.ambient), alpha);
}
