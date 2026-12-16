#pragma once
#include <string>
#include <iosfwd>
#include "PlayerClass.h"
#include "Race.h"

class GameEvents;

class NPC
{
protected:
    std::string name{"npc"};
    unsigned int damage{2};
    unsigned int health{10};
    short lvl{1};
    unsigned int armor{5};

private:
    bool isEnemy{true};
    GameEvents* events{nullptr};
    Race race{Race::Human};

public:
    virtual ~NPC() = default;

    void SetEvents(GameEvents& value);
    unsigned int GetDamage() const;
    Race GetRace() const;
    void SetRace(Race value);
    unsigned int GetHealth() const;
    void SetHealth(unsigned int value);
    unsigned int ReceiveDamage(unsigned int amount);
    unsigned int GetArmor() const;
    short GetLevel() const;
    void SetName(const std::string& value);
    const std::string& GetName() const;
    virtual void GetInfo();
    virtual void Create();
    virtual void Save(std::ostream& out) const;
    virtual bool Load(std::istream& in);
    virtual PlayerClass GetClass() const;
    void LvlUp();
    virtual void Recalculate();

    friend void TakeDamage(NPC* npc, unsigned int damage);

    bool operator==(const NPC& other) const;
    bool operator!=(const NPC& other) const;
    bool operator<(const NPC& other) const;
    bool operator>(const NPC& other) const;
    bool operator<=(const NPC& other) const;
    bool operator>=(const NPC& other) const;
};

void TakeDamage(NPC* npc, unsigned int damage);
