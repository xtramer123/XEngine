#pragma once
#include <SFML/Graphics.hpp>
#include "Editor/FileExplorer.hpp"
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

public:
    Engine();
    ~Engine();
    void run();

private:
    void procesarEvents();
    void Update(float deltaTime);
    void render();
};
