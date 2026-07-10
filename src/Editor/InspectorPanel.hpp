#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;

class InspectorPanel
{
private:
    float m_posicion_Inspector[2];
    float colorFondo[3]; // RGB pues

public:
    InspectorPanel(/* args */);
    ~InspectorPanel();
    void draw(RenderWindow &ventana, Color &colorFondoBack);
};
