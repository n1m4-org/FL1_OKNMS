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
#endif

    /// 生成済みのHappyObjectをすべて破壊する
    void DestroyAll();

private:
    using SnapId = int;

    /// HappyObjectを生成する
    void Spawn();

    /// 設定されたモデルからランダムに選択してメッシュコンポーネントに設定する
    void SetRandomModel(Tako::MeshComponent* component);

    /// ランダムな座標を生成する
    Tako::Vector3 GeneratePosition();

    /// スナップ幅が有効な場合、スナップIDの残りからランダムにX座標を取得する
    std::optional<float> PickSpawnX();

    /// スナップ幅が有効な場合、スナップIDとX座標の対応表を作成する
    void CreateSnappedTable();

    /// デバッグ用のスナップテーブル表示用のウィジェット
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

    TPROPERTY(Edit, Tooltip = "まとめて消すときのデスポーン間隔")
    float despawnInterval_ = 0.0f;

    // 生成済みのHappyObjectを管理する配列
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
