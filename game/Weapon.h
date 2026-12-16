#pragma once
#include <string>
#include "WeaponQuality.h"

struct Weapon
{
    std::string name{"weapon"};
    unsigned int damage{1};
    WeaponQuality quality{WeaponQuality::none};

    bool operator==(const Weapon& other) const
    {
        return name == other.name && damage == other.damage && quality == other.quality;
    }

    bool operator!=(const Weapon& other) const
    {
        return !(*this == other);
    }

    bool operator<(const Weapon& other) const
    {
        if (damage != other.damage)
            return damage < other.damage;
        return quality < other.quality;
    }

    bool operator>(const Weapon& other) const
    {
        return other < *this;
    }

    bool operator<=(const Weapon& other) const
    {
        return !(other < *this);
    }

    bool operator>=(const Weapon& other) const
    {
        return !(*this < other);
    }
};
