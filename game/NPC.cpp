#include "NPC.h"
#include "GameEvents.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <istream>
#include <ostream>

void NPC::SetEvents(GameEvents& value)
{
    events = &value;
}

unsigned int NPC::GetDamage() const
{
    double multiplier = 1.0;
    if (race == Race::Demon) multiplier = 1.2;
    else if (race == Race::Dragonborn || race == Race::Nephilim) multiplier = 1.1;
    return static_cast<unsigned int>(damage * multiplier);
}

Race NPC::GetRace() const
{
    return race;
}

void NPC::SetRace(Race value)
{
    double oldMultiplier = race == Race::Dragonborn ? 1.2 : race == Race::Nephilim ? 1.1 : 1.0;
    double newMultiplier = value == Race::Dragonborn ? 1.2 : value == Race::Nephilim ? 1.1 : 1.0;
    if (oldMultiplier != newMultiplier)
        health = static_cast<unsigned int>(health / oldMultiplier * newMultiplier);
    race = value;
}

unsigned int NPC::GetHealth() const
{
    return health;
}

void NPC::SetHealth(unsigned int value)
{
    health = value;
}

unsigned int NPC::ReceiveDamage(unsigned int amount)
{
    unsigned int effectiveArmor = GetArmor();
    unsigned int applied = amount > effectiveArmor ? amount - effectiveArmor : 0;
    applied = std::min(applied, health);
    health -= applied;
    return applied;
}

unsigned int NPC::GetArmor() const
{
    double multiplier = race == Race::Angel ? 1.2 : race == Race::Nephilim ? 1.1 : 1.0;
    return static_cast<unsigned int>(armor * multiplier);
}

short NPC::GetLevel() const
{
    return lvl;
}

void NPC::SetName(const std::string& value)
{
    name = value;
}

const std::string& NPC::GetName() const
{
    return name;
}

void NPC::GetInfo()
{
    std::cout << "Имя: " << name << '\n';
    std::cout << "Здоровье: " << health << '\n';
    std::cout << "Урон: " << GetDamage() << '\n';
    std::cout << "Уровень: " << lvl << '\n';
    std::cout << "Броня: " << GetArmor() << '\n';
}

void NPC::Create()
{
}

void NPC::Save(std::ostream& out) const
{
    out << std::quoted(name) << '\n'
        << lvl << '\n'
        << health << '\n'
        << damage << '\n'
        << armor << '\n'
        << isEnemy << '\n';
}

bool NPC::Load(std::istream& in)
{
    return static_cast<bool>(in >> std::quoted(name) >> lvl >> health >> damage >> armor >> isEnemy);
}

PlayerClass NPC::GetClass() const
{
    return PlayerClass::none;
}

void NPC::LvlUp()
{
    ++lvl;
    Recalculate();
    if (events != nullptr)
        events->NotifyLvlUp(name, lvl);
}

void NPC::Recalculate()
{
    unsigned int bonus = static_cast<unsigned int>(1 + lvl * 0.1);
    damage += bonus;
    health += bonus;
    armor += bonus;
}

void TakeDamage(NPC* npc, unsigned int amount)
{
    if (npc == nullptr)
        return;

    unsigned int reducedDamage = npc->ReceiveDamage(amount);
    std::cout << npc->name << " получил урон " << reducedDamage << '\n';
    std::cout << "Оставшееся здоровье = " << npc->health << '\n';
}

bool NPC::operator==(const NPC& other) const
{
    return lvl == other.lvl;
}

bool NPC::operator!=(const NPC& other) const
{
    return !(*this == other);
}

bool NPC::operator<(const NPC& other) const
{
    return lvl < other.lvl;
}

bool NPC::operator>(const NPC& other) const
{
    return other < *this;
}

bool NPC::operator<=(const NPC& other) const
{
    return !(other < *this);
}

bool NPC::operator>=(const NPC& other) const
{
    return !(*this < other);
}
