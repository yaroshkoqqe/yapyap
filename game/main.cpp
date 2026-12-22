#include <Windows.h>
#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <algorithm>
#include <array>
#include <clocale>
#include <cstring>
#include <memory>
#include <string>
#include "Player.h"
#include "PlayerClass.h"
#include "GameState.h"
#include "CharacterFactory.h"
#include "Warrior.h"
#include "Wizard.h"
#include "Paladin.h"
#include "WeaponQuality.h"
#include "GameEvents.h"
#include "GameLog.h"
#include "GameStatistics.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Player player;
    GameEvents events;
    GameLog log;
    GameStatistics statistics;
    events.Subscribe(log);
    events.Subscribe(statistics);
    player.SetEvents(events);

    GameState currentState = GameState::MainMenu;
    int selectedClass = 0;
    int selectedQuality = 0;
    std::array<const char*, 3> classes{"Воин", "Маг", "Паладин"};
    std::array<const char*, 5> qualities{"Обычное", "Необычное", "Редкое", "Эпическое", "Легендарное"};
    std::array<PlayerClass, 3> classValues{PlayerClass::Warrior, PlayerClass::Wizard, PlayerClass::Paladin};
    std::array<WeaponQuality, 5> qualityValues{WeaponQuality::common, WeaponQuality::uncommon, WeaponQuality::rare, WeaponQuality::epic, WeaponQuality::legendary};
    std::array<char, 64> heroName{};
    std::memcpy(heroName.data(), "Герой", sizeof("Герой"));
    std::string status;
    int compareWeaponA = 0;
    int compareWeaponB = 1;
    int equipWeaponIndex = 0;

    sf::RenderWindow window(sf::VideoMode({1000, 700}), "yapyap");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window, false))
        return 1;

    ImGuiIO& io = ImGui::GetIO();
    io.FontDefault = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/arial.ttf", 18.0f, nullptr, io.Fonts->GetGlyphRangesCyrillic());
    if (io.FontDefault == nullptr)
        io.FontDefault = io.Fonts->AddFontDefault();
    if (!ImGui::SFML::UpdateFontTexture())
    {
        ImGui::SFML::Shutdown();
        return 1;
    }

    sf::Clock clock;

    while (window.isOpen() && currentState != GameState::Exit)
    {
        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                currentState = GameState::Exit;
        }

        if (currentState == GameState::Exit)
            break;

        ImGui::SFML::Update(window, clock.restart());
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(560.0f, 600.0f), ImGuiCond_Always);

        switch (currentState)
        {
        case GameState::MainMenu:
        {
            ImGui::Begin("yapyap", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove);
            ImGui::SetCursorPosX((ImGui::GetWindowWidth() - ImGui::CalcTextSize("RPG").x) * 0.5f);
            ImGui::Text("RPG");
            ImGui::Separator();
            if (ImGui::Button("Создать героя", ImVec2(-1, 42)))
                currentState = GameState::CharacterCreation;
            if (ImGui::Button("Сюжет", ImVec2(-1, 42)))
                currentState = GameState::Story;
            if (ImGui::Button("Характеристики", ImVec2(-1, 42)))
                currentState = GameState::CharacterInfo;
            if (ImGui::Button("Повысить уровень", ImVec2(-1, 42)))
            {
                if (NPC* character = player.GetCharacter())
                {
                    character->LvlUp();
                    status = "Уровень повышен.";
                }
                else
                    status = "Сначала создай героя.";
            }
            if (ImGui::Button("Инвентарь оружия", ImVec2(-1, 42)))
                currentState = GameState::CharacterInfo;
            if (ImGui::Button("Сохранить игру", ImVec2(-1, 42)))
                status = player.Save("save.txt") ? "Игра сохранена." : "Не удалось сохранить игру.";
            if (ImGui::Button("Загрузить игру", ImVec2(-1, 42)))
                status = player.Load("save.txt") ? "Игра загружена." : "Не удалось загрузить игру.";
            if (ImGui::Button("Статистика", ImVec2(-1, 42)))
            {
                statistics.Show();
                status = "Статистика выведена в консоль.";
            }
            if (!status.empty())
                ImGui::TextWrapped("%s", status.c_str());
            if (ImGui::Button("Выход", ImVec2(-1, 42)))
                currentState = GameState::Exit;
            ImGui::End();
            break;
        }
        case GameState::CharacterCreation:
        {
            ImGui::Begin("Создание героя", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove);
            ImGui::Text("Выбери класс, имя и качество начального предмета:");
            ImGui::Combo("Класс", &selectedClass, classes.data(), static_cast<int>(classes.size()));
            ImGui::InputText("Имя", heroName.data(), heroName.size());
            ImGui::Combo("Качество", &selectedQuality, qualities.data(), static_cast<int>(qualities.size()));
            if (ImGui::Button("Создать", ImVec2(-1, 42)))
            {
                auto character = CreateCharacter(classValues[static_cast<std::size_t>(selectedClass)]);
                if (character)
                {
                    character->SetName(heroName.data());
                    if (auto* warrior = dynamic_cast<Warrior*>(character.get()))
                    {
                        warrior->AddWeapon("Кулаки", 1);
                        warrior->GetWeapon().quality = qualityValues[static_cast<std::size_t>(selectedQuality)];
                    }
                    if (auto* wizard = dynamic_cast<Wizard*>(character.get()))
                    {
                        wizard->AddSpell("Вспышка", 1);
                        wizard->LearnSpell().quality = qualityValues[static_cast<std::size_t>(selectedQuality)];
                    }
                    player.SetCharacter(std::move(character));
                    status = "Герой создан.";
                    currentState = GameState::MainMenu;
                }
                else
                    status = "Не удалось создать героя.";
            }
            if (ImGui::Button("Назад", ImVec2(-1, 42)))
                currentState = GameState::MainMenu;
            ImGui::End();
            break;
        }
        case GameState::Story:
        {
            ImGui::Begin("Сюжет", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove);
            ImGui::TextWrapped("У тракта пропал караван. Следы ведут в сторону старых руин. Путешественнику предстоит выяснить, что произошло.");
            if (ImGui::Button("Назад", ImVec2(-1, 42)))
                currentState = GameState::MainMenu;
            ImGui::End();
            break;
        }
        case GameState::CharacterInfo:
        {
            ImGui::Begin("Характеристики героя", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove);
            NPC* character = player.GetCharacter();
            if (character)
            {
                ImGui::Text("Имя: %s", character->GetName().c_str());
                const char* className = "Герой";
                if (character->GetClass() == PlayerClass::Warrior)
                    className = "Воин";
                else if (character->GetClass() == PlayerClass::Wizard)
                    className = "Маг";
                else if (character->GetClass() == PlayerClass::Paladin)
                    className = "Паладин";
                ImGui::Text("Класс: %s", className);
                ImGui::Text("Уровень: %d", character->GetLevel());
                if (!status.empty()) ImGui::TextWrapped("%s", status.c_str());
                ImGui::Text("Здоровье: %u", character->GetHealth());
                ImGui::Text("Урон: %u", character->GetDamage());
                ImGui::Text("Броня: %u", character->GetArmor());
                if (auto* warrior = dynamic_cast<Warrior*>(character))
                {
                    ImGui::Text("Сила: %d", warrior->GetStrength());
                    ImGui::Separator();
                    ImGui::Text("Инвентарь оружия");
                    if (ImGui::Button("Найти случайное оружие"))
                    {
                        warrior->AddRandomWeapon(static_cast<unsigned int>(character->GetLevel()));
                        status = "Новое оружие добавлено в инвентарь и экипировано.";
                    }
                    for (std::size_t i = 0; i < warrior->GetWeaponCount(); ++i)
                    {
                        const Weapon* weapon = warrior->GetWeaponAt(i);
                        if (!weapon) continue;
                        ImGui::PushID(static_cast<int>(i));
                        ImGui::Text("%zu. %s | %s | урон: %u (итого %u)%s",
                            i + 1, weapon->name.c_str(), GetWeaponQualityName(weapon->quality),
                            weapon->damage, weapon->GetEffectiveDamage(),
                            i + 1 == warrior->GetWeaponCount() ? " [Экипировано]" : "");
                        ImGui::PopID();
                    }
                    const int weaponCount = static_cast<int>(warrior->GetWeaponCount());
                    if (weaponCount > 0)
                    {
                        equipWeaponIndex = std::clamp(equipWeaponIndex, 0, weaponCount - 1);
                        ImGui::SliderInt("Выбрать оружие для экипировки", &equipWeaponIndex, 0, weaponCount - 1);
                        if (ImGui::Button("Экипировать выбранное"))
                        {
                            warrior->EquipWeapon(static_cast<std::size_t>(equipWeaponIndex));
                            status = "Оружие экипировано.";
                        }
                    }
                    if (weaponCount > 1)
                    {
                        compareWeaponA = std::clamp(compareWeaponA, 0, weaponCount - 1);
                        compareWeaponB = std::clamp(compareWeaponB, 0, weaponCount - 1);
                        ImGui::Text("Сравнение оружия");
                        ImGui::SliderInt("Первое оружие", &compareWeaponA, 0, weaponCount - 1);
                        ImGui::SliderInt("Второе оружие", &compareWeaponB, 0, weaponCount - 1);
                        const Weapon* first = warrior->GetWeaponAt(static_cast<std::size_t>(compareWeaponA));
                        const Weapon* second = warrior->GetWeaponAt(static_cast<std::size_t>(compareWeaponB));
                        if (first && second && compareWeaponA != compareWeaponB)
                        {
                            const int difference = static_cast<int>(first->GetEffectiveDamage()) - static_cast<int>(second->GetEffectiveDamage());
                            ImGui::Text("%s: %u урона", first->name.c_str(), first->GetEffectiveDamage());
                            ImGui::Text("%s: %u урона", second->name.c_str(), second->GetEffectiveDamage());
                            ImGui::Text("Разница: %+d", difference);
                        }
                    }
                    if (!status.empty()) ImGui::TextWrapped("%s", status.c_str());
                }
                if (auto* wizard = dynamic_cast<Wizard*>(character))
                    ImGui::Text("Интеллект: %d", wizard->GetIntellect());
            }
            else
                ImGui::TextWrapped("Герой ещё не создан. Создай героя или загрузи сохранение.");
            if (ImGui::Button("Назад", ImVec2(-1, 42)))
                currentState = GameState::MainMenu;
            ImGui::End();
            break;
        }
        case GameState::Exit:
            break;
        }

        window.clear(sf::Color(30, 30, 40));
        ImGui::SFML::Render(window);
        window.display();
    }

    events.Unsubscribe(log);
    events.Unsubscribe(statistics);
    ImGui::SFML::Shutdown();
    return 0;
}
