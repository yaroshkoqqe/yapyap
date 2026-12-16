#pragma once
#include "NPC.h"
#include "Weapon.h"
#include <iosfwd>
#include <string>
#include <vector>

class Warrior : virtual public NPC
{
protected:
    short strenght{21};
    std::vector<Weapon> weapons;
    void SaveWarrior(std::ostream& out) const;
    bool LoadWarrior(std::istream& in);

public:
    Warrior();
    Warrior(std::string name, unsigned int lvl = 1);
    ~Warrior() override;
    void Create() override;
    void GetInfo() override;
    short GetStrength() const;
    Weapon& GetWeapon();
    void AddWeapon(std::string name, int damage);
    void Recalculate() override;
    void SortWeapons();
    void BestWeapon() const;
    void EqualWeapons() const;
    void ShowWeapons() const;
    unsigned int GetBestWeaponDamage() const;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    PlayerClass GetClass() const override;
};
