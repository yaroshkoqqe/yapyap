#include <iostream>
#include <limits>
#include <clocale>
#include <memory>
#include "NPC.h"
#include "Player.h"
#include "PlayerClass.h"
#include "GameState.h"
#include "CharacterFactory.h"
#include "WeaponQuality.h"
#include "Warrior.h"
#include "Wizard.h"
#include "Paladin.h"
#include "GameEvents.h"
#include "GameLog.h"
#include "GameStatistics.h"

using namespace std;

int ReadNumber()
{
    int value{};
    while (!(cin >> value))
    {
        cout << "Нужно ввести число: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return value;
}

int main()
{
    setlocale(LC_ALL, "Ru");

    Player player;
    GameEvents events;
    GameLog log;
    GameStatistics statistics;
    events.Subscribe(log);
    events.Subscribe(statistics);
    player.SetEvents(events);

    GameState state = GameState::CharacterCreation;

    while (state != GameState::Exit)
    {
        switch (state)
        {
        case GameState::CharacterCreation:
        {
            cout << "Приветствую, путник! Присядь у костра да расскажи, кто ты." << endl;
            cout << "1 - воин\n2 - маг\n3 - паладин\n";
            int choice = ReadNumber();

            if (choice < 1 || choice > 3)
            {
                cout << "Такого героя нет. Попробуй ещё раз." << endl;
                break;
            }

            auto character = CreateCharacter(static_cast<PlayerClass>(choice));
            if (!character)
            {
                cout << "Не удалось создать персонажа." << endl;
                break;
            }

            player.Create(std::move(character));

            cout << "Выбери качество оружия и заклинаний:" << endl;
            cout << "1 - обычное\n2 - необычное\n3 - редкое\n4 - эпическое\n5 - легендарное\n";
            int qualityChoice = ReadNumber();
            if (qualityChoice < 1 || qualityChoice > 5)
            {
                cout << "Некорректный выбор. Установлено обычное качество." << endl;
                qualityChoice = 1;
            }

            WeaponQuality quality = static_cast<WeaponQuality>(qualityChoice);
            NPC* hero = player.GetCharacter();
            if (auto warrior = dynamic_cast<Warrior*>(hero))
                warrior->GetWeapon().quality = quality;
            if (auto wizard = dynamic_cast<Wizard*>(hero))
                wizard->LearnSpell().quality = quality;

            player.GetInfo();
            state = GameState::MainMenu;
            break;
        }
        case GameState::MainMenu:
        {
            cout << "\n=== Главное меню ===\n";
            cout << "1 - сюжет\n2 - характеристики\n3 - повысить уровень\n";
            cout << "4 - инвентарь\n5 - сохранить игру\n6 - загрузить игру\n";
            cout << "7 - статистика уровня\n8 - выход\n";
            int choice = ReadNumber();

            if (choice == 1)
                state = GameState::Story;
            else if (choice == 2)
                state = GameState::CharacterInfo;
            else if (choice == 3)
            {
                if (NPC* hero = player.GetCharacter())
                    hero->LvlUp();
                else
                    cout << "Сначала создай персонажа." << endl;
            }
            else if (choice == 4)
            {
                NPC* hero = player.GetCharacter();
                if (auto warrior = dynamic_cast<Warrior*>(hero))
                {
                    warrior->ShowWeapons();
                    warrior->BestWeapon();
                    warrior->EqualWeapons();
                }
                if (auto wizard = dynamic_cast<Wizard*>(hero))
                {
                    wizard->ShowSpells();
                    wizard->BestSpell();
                    wizard->EqualSpells();
                }
                if (hero == nullptr)
                    cout << "Сначала создай персонажа." << endl;
            }
            else if (choice == 5)
                cout << (player.Save("save.txt") ? "Игра сохранена." : "Не удалось сохранить игру.") << endl;
            else if (choice == 6)
                cout << (player.Load("save.txt") ? "Игра загружена." : "Не удалось загрузить игру.") << endl;
            else if (choice == 7)
                statistics.Show();
            else if (choice == 8)
                state = GameState::Exit;
            else
                cout << "Такого пункта нет. Выбери число от 1 до 8." << endl;
            break;
        }
        case GameState::Story:
            cout << "\nУ тракта пропал караван. Следы ведут в сторону старых руин..." << endl;
            state = GameState::MainMenu;
            break;
        case GameState::CharacterInfo:
            player.GetInfo();
            state = GameState::MainMenu;
            break;
        case GameState::Exit:
            break;
        }
    }

    events.Unsubscribe(log);
    events.Unsubscribe(statistics);
    cout << "До новых встреч, путник!" << endl;
    return 0;
}
