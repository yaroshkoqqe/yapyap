#pragma once

enum class Race
{
    Human = 0,
    Angel = 1,
    Demon = 2,
    Dragonborn = 3,
    Nephilim = 4
};

inline const char* GetRaceName(Race race)
{
    switch (race)
    {
    case Race::Angel: return "Ангел";
    case Race::Demon: return "Демон";
    case Race::Dragonborn: return "Драконорожденный";
    case Race::Nephilim: return "Нефалем";
    default: return "Человек";
    }
}
