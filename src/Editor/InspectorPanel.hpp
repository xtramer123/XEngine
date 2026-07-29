#pragma once
#include <SFML/Graphics.hpp>
#include "Motor/Extremo.hpp"
#include <cstdint>
using namespace sf;

class InspectorPanel
{
private:
    float colorFondo[3];
    char m_tituloBuf[128];

public:
    InspectorPanel();
    ~InspectorPanel();

    void draw(RenderWindow &ventana, Color &colorFondoBack, Extremo *extremo);
};
