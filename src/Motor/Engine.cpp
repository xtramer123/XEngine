#include "Motor/Engine.hpp"
#include "imgui-SFML.h"

Engine::Engine() : isRunning(true), E_backgroundColor(33, 33, 33)
{
    E_Window.create(VideoMode(1280, 720), "XEngine 0.0.1");
    E_Window.setVerticalSyncEnabled(true);

    if (!ImGui::SFML::Init(E_Window))
    {
        /* code */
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
    Event event;
    while (E_Window.pollEvent(event))
    {
        ImGui::SFML::ProcessEvent(E_Window, event);
        if (event.type == Event::Closed)
        {
            E_Window.close();
        }
        if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
            isRunning = false;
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