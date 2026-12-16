#pragma once
#include "NPC.h"
#include "Spell.h"
#include <iosfwd>
#include <string>
#include <vector>

class Wizard : virtual public NPC
{
protected:
    short intellect{29};
    std::vector<Spell> spells;
    void SaveWizard(std::ostream& out) const;
    bool LoadWizard(std::istream& in);

public:
    Wizard();
    Wizard(std::string name, unsigned int lvl = 1);
    ~Wizard() override;
    void Create() override;
    void GetInfo() override;
    short GetIntellect() const;
    Spell& LearnSpell();
    void AddSpell(std::string name, unsigned int damage);
    void Recalculate() override;
    void SortSpells();
    void BestSpell() const;
    void EqualSpells() const;
    void ShowSpells() const;
    unsigned int GetBestSpellDamage() const;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    PlayerClass GetClass() const override;
};
