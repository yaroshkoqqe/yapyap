#include "Paladin.h"
#include <iostream>
#include <istream>
#include <ostream>

Paladin::Paladin()
{
    intellect = 25;
    strenght = 19;
    health = 25;
    damage = 25;
    armor = 12;
}

Paladin::~Paladin()
{
    std::cout << "Отправляется к праотцам" << '\n';
}

void Paladin::Create()
{
    std::cout << "Вы создали паладина\nЗадайте имя игрока\n";
    std::cin >> name;
    LearnSpell();
    GetWeapon();
}

void Paladin::GetInfo()
{
    NPC::GetInfo();
    std::cout << "Сила: " << strenght << '\n';
    std::cout << "Интеллект: " << intellect << '\n';
    if (!weapons.empty())
        std::cout << "Оружие: " << weapons.back().name
                  << ", урон: " << weapons.back().damage << '\n';
    if (!spells.empty())
        std::cout << "Заклинание: " << spells.back().name
                  << ", урон: " << spells.back().damage << '\n';
}

void Paladin::Recalculate()
{
    unsigned int bonus = static_cast<unsigned int>(1 + lvl * (strenght + intellect) * 0.05);
    damage += bonus;
    health += bonus;
    armor += bonus;
}

void Paladin::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWarrior(out);
    SaveWizard(out);
}

bool Paladin::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWarrior(in) && LoadWizard(in);
}

PlayerClass Paladin::GetClass() const
{
    return PlayerClass::Paladin;
}
