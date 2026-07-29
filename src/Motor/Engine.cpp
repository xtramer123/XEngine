#include "Motor/Engine.hpp"
#include "imgui-SFML.h"

Engine::Engine() : isRunning(true), E_backgroundColor(33, 33, 33)
{
    E_Window.create(sf::VideoMode({1280, 720}), "XEngine 0.0.1");
    E_Window.setVerticalSyncEnabled(true);

    if (!ImGui::SFML::Init(E_Window))
    {
    }
}

Engine::~Engine()
{
    ImGui::SFML::Shutdown();
}

void Engine::run()
{
    while (E_Window.isOpen() && isRunning)
    {
        float deltaTime = E_clock.restart().asSeconds();
        procesarEvents();
        Update(deltaTime);
        render();
    }
}

void Engine::procesarEvents()
{
    while (const auto event = E_Window.pollEvent())
    {
        ImGui::SFML::ProcessEvent(E_Window, *event);
        if (event->is<sf::Event::Closed>())
        {
            E_Window.close();
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::Escape)
                isRunning = false;
        }
    }
}

void Engine::Update(float dt)
{
    ImGui::SFML::Update(E_Window, m_ImguiClock.restart());
}

void Engine::render()
{
    E_Window.clear(E_backgroundColor);
    E_explorador.Draw();
    E_inspector.draw(E_Window, E_backgroundColor);
    ImGui::SFML::Render(E_Window);
    E_Window.display();
}
