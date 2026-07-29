#include "Editor/InspectorPanel.hpp"
#include <imgui.h>
#include <cstdint>

InspectorPanel::InspectorPanel(/* args */)
{
    // inicializar la posicion en pantalla;
    m_posicion_Inspector[0] = 100.f; // x
    m_posicion_Inspector[1] = 100.f; // y

    colorFondo[0] = 0.13f; // r
    colorFondo[1] = 0.13f; // g
    colorFondo[2] = 0.13f; // b
}

InspectorPanel::~InspectorPanel()
{
}

void InspectorPanel::draw(RenderWindow &ventana, Color &colorFondoBack)
{
    ImGui::Begin("Inspector de propiedades");
    ImGui::Text("Configuracion de Ventana");
    ImGui::Separator();
    ImGui::Text("Resolucion: %u x %u", ventana.getSize().x, ventana.getSize().y);

    // control de entrada de texto y cambiar titulo
    static char buffeTitulo[128] = "XEngine 0.0.1";
    if (ImGui::InputText("Titulo de Ventana", buffeTitulo, IM_ARRAYSIZE(buffeTitulo)))
    {
        ventana.setTitle(buffeTitulo);
    }
    ImGui::Spacing();
    ImGui::Separator();
    // seccion de modificacion de entidades
    ImGui::Text("Transform del Objeto");
    ImGui::SliderFloat("Posicion x", &m_posicion_Inspector[0], 0.0f, (float)ventana.getSize().x);
    ImGui::SliderFloat("Posicion y", &m_posicion_Inspector[1], 0.0f, (float)ventana.getSize().y);

    ImGui::Spacing();
    ImGui::Separator();
    // editar color de fondo del motor;
    ImGui::Text("Color de fondo del motor");
    if (ImGui::ColorEdit3("Fondo", colorFondo))
    {
        colorFondoBack.r = static_cast<std::uint8_t>(colorFondo[0] * 255.0f);
        colorFondoBack.g = static_cast<std::uint8_t>(colorFondo[1] * 255.0f);
        colorFondoBack.b = static_cast<std::uint8_t>(colorFondo[2] * 255.0f);
    }
    ImGui::End();
}