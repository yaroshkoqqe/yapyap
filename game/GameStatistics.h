#pragma once
#include "IGameEventListener.h"

class GameStatistics : public IGameEventListener
{
private:
    unsigned int totalLevelsGained{0};

public:
    void OnLvlUp(const std::string& name, int lvl) override;
    void Show() const;
};
