#pragma once

#include <cstdint>

#include <Vector3.h>


class Akuryo;
class Kamisama;
class Plate;

class Lane
{
public:
    enum class Side
    {
        Left,
        Right,

        Count
    };

    Lane() = default;
    ~Lane() = default;

    void Initialize(const Tako::Vector3& position, Plate* plate, Side side);

    const Tako::Vector3& GetPosition() const { return position_; }

    void AttachKamisama(Kamisama* kamisama);

    void DetachKamisama();

    void AttachAkuryo(Akuryo* akuryo);

    void DetachAkuryo();

    bool HasKamisama() const { return pKamisama_ != nullptr; }

    bool IsAttachedTo(Kamisama* kamisama) const { return pKamisama_ == kamisama; }

    void ReceiveInput(uint32_t amount) const;

    bool HasAkuryo() const { return pAkuryo_ != nullptr; }

    Plate* GetPlate() const { return pPlate_; }
    Kamisama* GetKamisama() const { return pKamisama_; }
    Side GetSide() const { return side_; }
    Akuryo* GetAkuryo() const { return pAkuryo_; }

private:

    Tako::Vector3 position_;
    Side side_ = Side::Left;

    Kamisama* pKamisama_ = nullptr;
    Plate* pPlate_ = nullptr;
    Akuryo* pAkuryo_ = nullptr;
};
