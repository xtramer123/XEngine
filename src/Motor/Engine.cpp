#include "Motor/Engine.hpp"
#include <imgui.h>
#include "imgui-SFML.h"

Engine::Engine()
    : isRunning(true)
    , E_backgroundColor(33, 33, 33)
    , E_extremoSeleccionado(-1)
{
    E_Window.create(sf::VideoMode({1280, 720}), "XEngine 0.0.1");
    E_Window.setVerticalSyncEnabled(true);

    if (!ImGui::SFML::Init(E_Window))
    {
    }

    E_extremos.push_back(make_unique<Extremo>("Extremo_1"));
    E_extremos.push_back(make_unique<Extremo>("Extremo_2"));
    E_extremos[1]->Posicion() = Vector2f(200.f, -100.f);
    E_extremos[1]->GetColor() = Color(50, 180, 220);
    E_extremos[1]->GetTipo() = TipoExtremo::Circulo;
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
    (void)dt;
    ImGui::SFML::Update(E_Window, m_ImguiClock.restart());
}

void Engine::render()
{
    E_Window.clear(E_backgroundColor);

    {
        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
        ImGui::Begin("ViewportFondo", nullptr,
            ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_NoFocusOnAppearing);

        Vector2f tamano = ImGui::GetContentRegionAvail();
        E_viewport.Draw(tamano, E_extremos, E_extremoSeleccionado);

        ImGui::End();
    }

    E_hierarchy.Draw(E_extremos, E_extremoSeleccionado);

    Extremo *sel = (E_extremoSeleccionado >= 0 && E_extremoSeleccionado < (int)E_extremos.size())
        ? E_extremos[E_extremoSeleccionado].get() : nullptr;
    E_inspector.draw(E_Window, E_backgroundColor, sel);

    E_explorador.Draw();

    ImGui::SFML::Render(E_Window);
    E_Window.display();
}
