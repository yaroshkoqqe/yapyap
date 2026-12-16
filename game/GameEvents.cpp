#include "GameEvents.h"
#include <algorithm>

void GameEvents::Subscribe(IGameEventListener& listener)
{
    if (std::find(listeners.begin(), listeners.end(), &listener) == listeners.end())
        listeners.push_back(&listener);
}

void GameEvents::Unsubscribe(IGameEventListener& listener)
{
    listeners.erase(
        std::remove(listeners.begin(), listeners.end(), &listener),
        listeners.end());
}

void GameEvents::NotifyLvlUp(const std::string& name, int lvl)
{
    for (IGameEventListener* listener : listeners)
    {
        if (listener != nullptr)
            listener->OnLvlUp(name, lvl);
    }
}
