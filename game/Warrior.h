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
    void AddWeapon(std::string name, int damage, WeaponQuality quality = WeaponQuality::common);
    void AddRandomWeapon(unsigned int level = 1);
    std::size_t GetWeaponCount() const;
    const Weapon* GetWeaponAt(std::size_t index) const;
    bool EquipWeapon(std::size_t index);
    bool CompareWeapons(std::size_t first, std::size_t second) const;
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
