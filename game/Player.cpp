#include "Player.h"
#include "CharacterFactory.h"
#include "GameEvents.h"
#include <fstream>
#include <utility>
#include <array>
#include <random>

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
    raceSpins = currentCharacter ? 5u : 0u;
    if (currentCharacter) currentCharacter->SetRace(Race::Human);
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

    file << "YAPYAP_SAVE_V2\n"
         << static_cast<int>(currentCharacter->GetClass()) << '\n'
         << static_cast<int>(currentCharacter->GetRace()) << ' ' << raceSpins << '\n';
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

    Race race = Race::Human;
    unsigned int spins = 0;
    if (version == "YAPYAP_SAVE_V2")
    {
        int raceValue = 0;
        if (!(file >> raceValue >> spins) || raceValue < 0 || raceValue > 4)
            return false;
        race = static_cast<Race>(raceValue);
    }
    std::unique_ptr<NPC> hero = CreateCharacter(static_cast<PlayerClass>(type));
    if (!hero)
        return false;
    hero->SetRace(race);
    if (!hero->Load(file))
        return false;
    if (events != nullptr)
        hero->SetEvents(*events);
    raceSpins = spins;

    currentCharacter = std::move(hero);
    return true;
}

unsigned int Player::GetRaceSpins() const
{
    return raceSpins;
}

Race Player::RollRace()
{
    if (!currentCharacter || raceSpins == 0)
        return currentCharacter ? currentCharacter->GetRace() : Race::Human;
    static thread_local std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(1, 100);
    int roll = distribution(generator);
    Race result = roll <= 12 ? Race::Angel : roll <= 24 ? Race::Demon : roll <= 42 ? Race::Dragonborn : roll <= 47 ? Race::Nephilim : Race::Human;
    --raceSpins;
    currentCharacter->SetRace(result);
    return result;
}
