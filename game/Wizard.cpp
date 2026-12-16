#include "Wizard.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <istream>
#include <ostream>
#include <utility>

Wizard::Wizard()
{
    damage = 27;
    health = 21;
    armor = 10;
}

Wizard::Wizard(std::string value, unsigned int level) : Wizard()
{
    name = std::move(value);
    for (unsigned int i = 1; i < level; ++i)
        LvlUp();
}

Wizard::~Wizard()
{
    std::cout << name << " испускает дух" << '\n';
}

void Wizard::Create()
{
    std::cout << "Вы создали мага\nЗадайте имя игрока\n";
    std::cin >> name;
    LearnSpell();
}

void Wizard::GetInfo()
{
    NPC::GetInfo();
    std::cout << "Интеллект: " << intellect << '\n';
    if (!spells.empty())
        std::cout << "Заклинание: " << spells.back().name
                  << ", урон: " << spells.back().damage << '\n';
}

short Wizard::GetIntellect() const
{
    return intellect;
}

Spell& Wizard::LearnSpell()
{
    if (spells.empty())
    {
        Spell spell;
        spell.name = "Вспышка";
        spell.damage = 1;
        spells.push_back(spell);
        std::cout << name << " изучил заклинание " << spells.back().name << '\n';
    }
    return spells.back();
}

void Wizard::AddSpell(std::string value, unsigned int valueDamage)
{
    Spell spell;
    spell.name = std::move(value);
    spell.damage = valueDamage;
    spells.push_back(std::move(spell));
}

void Wizard::Recalculate()
{
    unsigned int bonus = static_cast<unsigned int>(1 + lvl * intellect * 0.1);
    damage += bonus;
    health += bonus;
    armor += bonus;
}

void Wizard::SortSpells()
{
    std::sort(spells.begin(), spells.end());
}

void Wizard::BestSpell() const
{
    if (spells.empty())
    {
        std::cout << "Нет доступных заклинаний." << '\n';
        return;
    }

    const auto best = std::max_element(spells.begin(), spells.end());
    std::cout << "Лучшее заклинание: " << best->name
              << ", урон: " << best->damage
              << ", качество: " << static_cast<int>(best->quality) << '\n';
}

void Wizard::EqualSpells() const
{
    if (spells.size() < 2)
    {
        std::cout << "Недостаточно заклинаний для сравнения." << '\n';
        return;
    }

    for (std::size_t i = 0; i < spells.size(); ++i)
    {
        for (std::size_t j = i + 1; j < spells.size(); ++j)
        {
            if (spells[i] == spells[j])
                std::cout << "Заклинания " << spells[i].name << " и "
                          << spells[j].name << " одинаковые." << '\n';
        }
    }
}

void Wizard::ShowSpells() const
{
    if (spells.empty())
    {
        std::cout << "Заклинания отсутствуют." << '\n';
        return;
    }

    for (const auto& spell : spells)
        std::cout << "Название: " << spell.name
                  << " | Урон: " << spell.damage
                  << " | Качество: " << static_cast<int>(spell.quality) << '\n';
}

void Wizard::SaveWizard(std::ostream& out) const
{
    out << intellect << '\n' << spells.size() << '\n';
    for (const Spell& spell : spells)
        out << std::quoted(spell.name) << ' ' << spell.damage << ' '
            << static_cast<int>(spell.quality) << '\n';
}

bool Wizard::LoadWizard(std::istream& in)
{
    std::size_t count = 0;
    if (!(in >> intellect >> count) || count > 1000)
        return false;

    spells.clear();
    for (std::size_t i = 0; i < count; ++i)
    {
        Spell spell;
        int quality = 0;
        if (!(in >> std::quoted(spell.name) >> spell.damage >> quality) ||
            quality < 0 || quality > 5)
            return false;
        spell.quality = static_cast<WeaponQuality>(quality);
        spells.push_back(std::move(spell));
    }
    return true;
}

void Wizard::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWizard(out);
}

bool Wizard::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWizard(in);
}

PlayerClass Wizard::GetClass() const
{
    return PlayerClass::Wizard;
}

unsigned int Wizard::GetBestSpellDamage() const
{
    if (spells.empty())
        return 0;
    const auto best = std::max_element(spells.begin(), spells.end());
    return best->damage;
}
