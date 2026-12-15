#pragma once

#include <Script.h>
#include <Vector2.h>
#include <string>
#include <optional>
#include <unordered_map>


namespace Tako
{
    class MeshComponent;
}

TCLASS()
class HappyObjectDirector : public Tako::Script
{
    GENERATED_BODY()

public:


    void BeginPlay() override;


    void Tick(float deltaTime) override;


#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif // TAKO_EDITOR

private:
    using SnapId = int;

    void Spawn();
    void SetRandomModel(Tako::MeshComponent* component);
    Tako::Vector3 GenerateRandomPosition();
    std::optional<float> PickSpawnX();
    void CreateSnappedTable();
    void ImGuiSnapTable();

    TPROPERTY(Edit, Tooltip = "生成範囲 X軸")
    Tako::Vector2 spawnRangeX_ = {};

    TPROPERTY(Edit, Tooltip = "生成座標 Y軸")
    float spawnY_ = 0.0f;

    TPROPERTY(Edit, Tooltip = "生成場所 Z軸")
    float spawnZ_ = 0.0f;

    TPROPERTY(Edit, Tooltip = "Zをどのくらいふくらませるか")
    float spawnWidthZ_ = 0.0f;

    TPROPERTY(Edit, Tooltip = "生成時にスナップする幅（0ならスナップしない）")
    float snapWidth_ = 0.0f;

    TPROPERTY(Edit, Tooltip = "生成時スナップのオフセット")
    float snapOffset_ = 0.0f;

    TPROPERTY(Edit, Required, Asset = "Model")
    std::vector<std::string> happyObjectModelPathes_;

    TPROPERTY(Edit, Tooltip = "Prefabのスケールを上書きする（空欄ならPrefabのスケールを使う）")
    std::optional<Tako::Vector3> prefabScaleOverride_ = std::nullopt;

    TPROPERTY(Edit, Asset = "AnimationClip", Tooltip = "生成時に再生するアニメーション名（空欄なら再生しない）")
    std::string spawnAnimationName_ = "";

    std::vector<Tako::Actor*> happyObjects_;
    
    // 生成済みのX座標を管理するテーブル。スナップ幅が有効な場合に使用する
    std::unordered_map<SnapId, float> snapIdToXTable_;

    // スナップIDの残りを管理するテーブル。スナップ幅が有効な場合に使用する
    std::vector<SnapId> snapIdQueue_;


    #ifdef TAKO_EDITOR
    bool showSnapTable_ = false;
    int numSpawn_ = 10;
    #endif // TAKO_EDITOR
};
