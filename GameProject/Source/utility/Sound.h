#pragma once

#include <string>

namespace Tako { class Actor; }

namespace Sound
{
    /// <summary>
    /// 名前が name の Audio Source を最初から鳴らす。from 自身に無ければ、同じシーンの「Sound」Actor から探す
    /// </summary>
    void Play(const Tako::Actor* from, const std::string& name);

    /// <summary>
    /// 名前が name の Audio Source の音を、鳴っている音を止めずに重ねて鳴らす（ループはしない）
    /// </summary>
    void PlayOneShot(const Tako::Actor* from, const std::string& name);

    void Stop(const Tako::Actor* from, const std::string& name);
}
