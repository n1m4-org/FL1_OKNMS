#include "GameFlowTimeUp.h"

#include <UILayout.h>
#include <Input.h>
#include <TransitionManager.h>
#include <SceneManager.h>
#include <system/Microcontroller/MiconMessage.h>
#include <Source/system/EventListener.h>
#include <utility/Sound.h>

namespace
{
    const std::string kLayoutName = "UIFinish";
    const std::string kFinishTextName = "finish";
    const std::string kFinishBackgroundName = "background";
    const std::string kAnimationFinishIn = "AnimFinishIn";
    const std::string kAnimationFinishBgIn = "AnimFinishBGIn";
    const std::string kNextSceneName = "title";
    const std::string kGuideTextName = "guide";
    constexpr float kDisplayInputGuideDelay = 1.5f; // 入力ガイドを表示するまでの遅延時間（秒）
    constexpr float kInputGuideFadeInDuration = 2.0f; // 入力ガイドのフェードイン時間（秒）
}

using namespace Tako;

void GameFlowTimeUp::Begin()
{
    pLayoutComponent_ = GetContext().FindLayoutComponent(kLayoutName);
    PlayFinishInAnimation();
    PlayFinishBgInAnimation();
    state_ = State::AnimFinishIn;

    /// マイコンが反応したときのイベントを購読する
    auto pFuncOnMiconEvent = [this](const Event::MiconSensorOnEvent&)
    {
        OnMiconOnEvent();
    };

    ssMiconOn_ = EventListener::GetInstance()->Subscribe<Event::MiconSensorOnEvent>(pFuncOnMiconEvent);
  
    // BGMを停止して、タイムアップのSEを鳴らす
    Sound::Stop(GetContext().pOwner, "BGM_Game");
    Sound::Play(GetContext().pOwner, "SE_TimeUp");
}

void GameFlowTimeUp::Tick(float deltaTime)
{
    if (state_ == State::AnimFinishIn)
    {
        if (!pLayoutComponent_) return;
        bool isPlaying = pLayoutComponent_->GetLayout().GetAnimator().IsPlaying(kAnimationFinishIn, kFinishTextName);
        if (!isPlaying)
        {
            state_ = State::GoNextScene;
            timePointFinishIn_ = elapsedTime_;
        }
    }

    else if (state_ == State::GoNextScene)
    {
        if (Input::GetInstance()->TriggerKey(DIK_SPACE))
        {
            SceneManager::GetInstance()->ChangeScene(kNextSceneName, TransitionManager::EffectType::BlackFade, 0.8f);
        }

        // FinishInアニメーションが終了してからの経過時間
        float timeSinceFinishIn = elapsedTime_ - timePointFinishIn_;

        if (timeSinceFinishIn >= kDisplayInputGuideDelay)
        {
            /// 入力ガイドの表示とフェードイン
            auto& layout = pLayoutComponent_->GetLayout();
            layout.SetVisible(kGuideTextName, true);

            // フェードインの処理
            float alpha = (timeSinceFinishIn - kDisplayInputGuideDelay) / kInputGuideFadeInDuration; // フェードインの時間を0.5秒とする
            alpha = std::clamp(alpha, 0.0f, 1.0f);
            layout.SetAlpha(kGuideTextName, alpha);
            layout.SetTextOutlineAlpha(kGuideTextName, alpha);
        }
    }


    elapsedTime_ += deltaTime;
}

void GameFlowTimeUp::End()
{
    if (!pLayoutComponent_) return;

    auto& layout = pLayoutComponent_->GetLayout();
    layout.GetAnimator().Play(kAnimationFinishIn, kFinishTextName);
    layout.GetAnimator().Play(kAnimationFinishBgIn, kFinishBackgroundName);
    layout.SetVisible(kFinishTextName, false);
    layout.SetVisible(kFinishBackgroundName, false);
}

void GameFlowTimeUp::PlayFinishInAnimation()
{
    if (!pLayoutComponent_) return;

    auto& layout = pLayoutComponent_->GetLayout();
    layout.SetVisible(kFinishTextName, true);
    layout.GetAnimator().Play(kAnimationFinishIn, kFinishTextName);
}

void GameFlowTimeUp::PlayFinishBgInAnimation()
{
    if (!pLayoutComponent_) return;

    auto& layout = pLayoutComponent_->GetLayout();
    layout.SetVisible(kFinishBackgroundName, true);
    layout.GetAnimator().Play(kAnimationFinishBgIn, kFinishBackgroundName);
}

void GameFlowTimeUp::OnMiconOnEvent() const
{
    // 次のシーンへ遷移可能な状態だったら
    if (state_ == State::GoNextScene)
    {
        SceneManager::GetInstance()->ChangeScene(kNextSceneName, TransitionManager::EffectType::BlackFade, 0.8f);
    }
}
