#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Editor/FileExplorer.hpp"
#include "Editor/InspectorPanel.hpp"
#include "Editor/ViewportPanel.hpp"
#include "Editor/HierarchyPanel.hpp"
#include "Motor/Extremo.hpp"
using namespace sf;
using namespace std;

class Engine
{
private:
    RenderWindow E_Window;
    bool isRunning;
    Clock E_clock;
    Clock m_ImguiClock;
    FileExplorer E_explorador;
    InspectorPanel E_inspector;
    ViewportPanel E_viewport;
    HierarchyPanel E_hierarchy;
    int E_extremoSeleccionado;
    vector<unique_ptr<Extremo>> E_extremos;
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
