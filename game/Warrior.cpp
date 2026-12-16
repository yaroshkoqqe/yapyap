#include "Warrior.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <istream>
#include <ostream>
#include <utility>

Warrior::Warrior()
{
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(std::string value, unsigned int level) : Warrior()
{
    name = std::move(value);
    for (unsigned int i = 1; i < level; ++i)
        LvlUp();
}

Warrior::~Warrior()
{
    std::cout << name << " пал смертью храбрых" << '\n';
}

void Warrior::Create()
{
    std::cout << "Вы создали воина\nЗадайте имя игрока\n";
    std::cin >> name;
    GetWeapon();
}

void Warrior::GetInfo()
{
    NPC::GetInfo();
    std::cout << "Сила: " << strenght << '\n';
    if (!weapons.empty())
        std::cout << "Оружие: " << weapons.back().name
                  << ", урон: " << weapons.back().damage << '\n';
}

short Warrior::GetStrength() const
{
    return strenght;
}

Weapon& Warrior::GetWeapon()
{
    if (weapons.empty())
    {
        Weapon weapon;
        weapon.name = "Кулаки";
        weapon.damage = 1;
        weapons.push_back(weapon);
        std::cout << name << " взял в руки оружие " << weapons.back().name << '\n';
    }
    return weapons.back();
}

void Warrior::AddWeapon(std::string value, int valueDamage)
{
    Weapon weapon;
    weapon.name = std::move(value);
    weapon.damage = valueDamage > 0 ? static_cast<unsigned int>(valueDamage) : 0;
    weapons.push_back(weapon);
}

void Warrior::Recalculate()
{
    unsigned int bonus = static_cast<unsigned int>(1 + lvl * strenght * 0.1);
    damage += bonus;
    health += bonus;
    armor += bonus;
}

void Warrior::SortWeapons()
{
    std::sort(weapons.begin(), weapons.end());
}

void Warrior::BestWeapon() const
{
    if (weapons.empty())
    {
        std::cout << "Нет доступного оружия." << '\n';
        return;
    }

    const auto best = std::max_element(weapons.begin(), weapons.end());
    std::cout << "Лучшее оружие: " << best->name
              << ", урон: " << best->damage
              << ", качество: " << static_cast<int>(best->quality) << '\n';
}

void Warrior::EqualWeapons() const
{
    if (weapons.size() < 2)
    {
        std::cout << "Недостаточно оружия для сравнения." << '\n';
        return;
    }

    for (std::size_t i = 0; i < weapons.size(); ++i)
    {
        for (std::size_t j = i + 1; j < weapons.size(); ++j)
        {
            if (weapons[i] == weapons[j])
                std::cout << "Оружие " << weapons[i].name << " и "
                          << weapons[j].name << " одинаковое." << '\n';
        }
    }
}

void Warrior::ShowWeapons() const
{
    if (weapons.empty())
    {
        std::cout << "Оружие отсутствует." << '\n';
        return;
    }

    for (const auto& weapon : weapons)
        std::cout << "Название: " << weapon.name
                  << " | Урон: " << weapon.damage
                  << " | Качество: " << static_cast<int>(weapon.quality) << '\n';
}

void Warrior::SaveWarrior(std::ostream& out) const
{
    out << strenght << '\n' << weapons.size() << '\n';
    for (const Weapon& weapon : weapons)
        out << std::quoted(weapon.name) << ' ' << weapon.damage << ' '
            << static_cast<int>(weapon.quality) << '\n';
}

bool Warrior::LoadWarrior(std::istream& in)
{
    std::size_t count = 0;
    if (!(in >> strenght >> count) || count > 1000)
        return false;

    weapons.clear();
    for (std::size_t i = 0; i < count; ++i)
    {
        Weapon weapon;
        int quality = 0;
        if (!(in >> std::quoted(weapon.name) >> weapon.damage >> quality) ||
            quality < 0 || quality > 5)
            return false;
        weapon.quality = static_cast<WeaponQuality>(quality);
        weapons.push_back(std::move(weapon));
    }
    return true;
}

void Warrior::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWarrior(out);
}

bool Warrior::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWarrior(in);
}

PlayerClass Warrior::GetClass() const
{
    return PlayerClass::Warrior;
}

unsigned int Warrior::GetBestWeaponDamage() const
{
    if (weapons.empty())
        return 0;
    const auto best = std::max_element(weapons.begin(), weapons.end());
    return best->damage;
}
