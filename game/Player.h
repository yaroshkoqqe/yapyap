#pragma once
#include "NPC.h"
#include <memory>
#include <string>

class GameEvents;

class Player
{
private:
    std::unique_ptr<NPC> currentCharacter{nullptr};
    GameEvents* events{nullptr};

public:
    void Create(std::unique_ptr<NPC> character);
    NPC* GetCharacter();
    const NPC* GetCharacter() const;
    void GetInfo() const;
    void SetCharacter(std::unique_ptr<NPC> character);
    void SetEvents(GameEvents& value);
    bool Save(const std::string& filename) const;
    bool Load(const std::string& filename);
};
