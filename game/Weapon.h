#pragma once
#include <array>
#include <random>
#include <string>
#include <string_view>
#include "WeaponQuality.h"

struct Weapon
{
    std::string name{"weapon"};
    unsigned int damage{1}; // базовый урон до применения множителя редкости
    WeaponQuality quality{WeaponQuality::common};

    unsigned int GetEffectiveDamage() const
    {
        switch (quality)
        {
        case WeaponQuality::uncommon: return damage * 115 / 100;
        case WeaponQuality::rare: return damage * 130 / 100;
        case WeaponQuality::epic: return damage * 150 / 100;
        case WeaponQuality::legendary: return damage * 180 / 100;
        case WeaponQuality::common:
        case WeaponQuality::none:
        default: return damage;
        }
    }

    bool operator==(const Weapon& other) const
    {
        return name == other.name && damage == other.damage && quality == other.quality;
    }
    bool operator!=(const Weapon& other) const { return !(*this == other); }
    bool operator<(const Weapon& other) const
    {
        if (GetEffectiveDamage() != other.GetEffectiveDamage())
            return GetEffectiveDamage() < other.GetEffectiveDamage();
        if (quality != other.quality)
            return quality < other.quality;
        return name > other.name;
    }
    bool operator>(const Weapon& other) const { return other < *this; }
    bool operator<=(const Weapon& other) const { return !(other < *this); }
    bool operator>=(const Weapon& other) const { return !(*this < other); }
};

inline const char* GetWeaponQualityName(WeaponQuality quality)
{
    switch (quality)
    {
    case WeaponQuality::common: return "Обычное";
    case WeaponQuality::uncommon: return "Необычное";
    case WeaponQuality::rare: return "Редкое";
    case WeaponQuality::epic: return "Эпическое";
    case WeaponQuality::legendary: return "Легендарное";
    default: return "Нет качества";
    }
}

inline Weapon GenerateRandomWeapon(unsigned int level = 1)
{
    static thread_local std::mt19937 generator{std::random_device{}()};
    static constexpr std::array<int, 5> weights{50, 25, 15, 8, 2};
    static constexpr std::array<std::string_view, 10> names{
        "Ржавый меч", "Охотничий клинок", "Стальной топор", "Сабля дозорного",
        "Молот грома", "Клинок хранителя", "Топор берсерка", "Меч затмения",
        "Клинок дракона", "Меч древних"
    };
    std::discrete_distribution<int> qualityDistribution(weights.begin(), weights.end());
    std::uniform_int_distribution<std::size_t> nameDistribution(0, names.size() - 1);
    std::uniform_int_distribution<unsigned int> damageDistribution(5 + level * 2, 10 + level * 3);

    Weapon weapon;
    weapon.name = names[nameDistribution(generator)];
    weapon.quality = static_cast<WeaponQuality>(qualityDistribution(generator) + 1);
    weapon.damage = damageDistribution(generator);
    return weapon;
}
