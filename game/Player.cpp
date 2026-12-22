#include "Player.h"
#include "CharacterFactory.h"
#include "GameEvents.h"
#include <fstream>
#include <utility>

void Player::Create(std::unique_ptr<NPC> character)
{
    currentCharacter = std::move(character);
    if (currentCharacter)
    {
        if (events != nullptr)
            currentCharacter->SetEvents(*events);
        currentCharacter->Create();
    }
}

NPC* Player::GetCharacter()
{
    return currentCharacter.get();
}

const NPC* Player::GetCharacter() const
{
    return currentCharacter.get();
}

void Player::GetInfo() const
{
    if (currentCharacter)
        currentCharacter->GetInfo();
}

void Player::SetCharacter(std::unique_ptr<NPC> character)
{
    currentCharacter = std::move(character);
    if (currentCharacter && events != nullptr)
        currentCharacter->SetEvents(*events);
}

void Player::SetEvents(GameEvents& value)
{
    events = &value;
    if (currentCharacter)
        currentCharacter->SetEvents(value);
}

bool Player::Save(const std::string& filename) const
{
    if (!currentCharacter)
        return false;

    std::ofstream file(filename, std::ios::trunc);
    if (!file)
        return false;

    file << "YAPYAP_SAVE_V1\n"
         << static_cast<int>(currentCharacter->GetClass()) << '\n';
    currentCharacter->Save(file);
    file.close();
    return static_cast<bool>(file);
}

bool Player::Load(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file)
        return false;

    std::string version;
    int type = 0;
    if (!(file >> version >> type) ||
        (version != "YAPYAP_SAVE_V1" && version != "YAPYAP_SAVE_V2") ||
        type < static_cast<int>(PlayerClass::Warrior) ||
        type > static_cast<int>(PlayerClass::Paladin))
        return false;

    if (version == "YAPYAP_SAVE_V2")
    {
        int legacyValue = 0;
        unsigned int legacyCount = 0;
        if (!(file >> legacyValue >> legacyCount))
            return false;
    }
    std::unique_ptr<NPC> hero = CreateCharacter(static_cast<PlayerClass>(type));
    if (!hero)
        return false;
    if (!hero->Load(file))
        return false;
    if (events != nullptr)
        hero->SetEvents(*events);

    currentCharacter = std::move(hero);
    return true;
}

