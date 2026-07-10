#pragma once
#include <SFML/Graphics.hpp>
#include "Editor/FileExplorer.hpp"
#include "Editor/InspectorPanel.hpp"
using namespace sf;

class Engine
{
private:
    RenderWindow E_Window;
    bool isRunning;
    Clock E_clock;
    //__Nuevos_Subsistemas___
    FileExplorer E_explorador;
    Clock m_ImguiClock;
    InspectorPanel E_inspector;
    // propiedades globales
    Color E_backgroundColor;

public:
    Engine();
    ~Engine();
    void run();

private:
    void procesarEvents();
    void Update(float deltaTime);
    void render();
};
