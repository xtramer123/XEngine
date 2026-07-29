#include "Editor/InspectorPanel.hpp"
#include <imgui.h>
#include <cstring>
#include <tinyfiledialogs.h>

InspectorPanel::InspectorPanel()
{
    colorFondo[0] = 0.13f;
    colorFondo[1] = 0.13f;
    colorFondo[2] = 0.13f;
    std::strcpy(m_tituloBuf, "XEngine 0.0.1");
}

InspectorPanel::~InspectorPanel()
{
}

void InspectorPanel::draw(RenderWindow &ventana, Color &colorFondoBack, Extremo *extremo)
{
    ImGui::Begin("Inspector");

    ImGui::SeparatorText("Motor");

    ImGui::Text("Resolucion: %u x %u", ventana.getSize().x, ventana.getSize().y);

    if (ImGui::InputText("Titulo", m_tituloBuf, IM_ARRAYSIZE(m_tituloBuf)))
    {
        ventana.setTitle(m_tituloBuf);
    }

    ImGui::Text("Color de fondo");
    if (ImGui::ColorEdit3("Fondo", colorFondo))
    {
        colorFondoBack.r = static_cast<uint8_t>(colorFondo[0] * 255.f);
        colorFondoBack.g = static_cast<uint8_t>(colorFondo[1] * 255.f);
        colorFondoBack.b = static_cast<uint8_t>(colorFondo[2] * 255.f);
    }

    ImGui::SeparatorText("Extremo");

    if (!extremo)
    {
        ImGui::TextDisabled("Ningun extremo seleccionado");
        ImGui::End();
        return;
    }

    char nombreBuf[128];
    std::strncpy(nombreBuf, extremo->Nombre().c_str(), sizeof(nombreBuf));
    nombreBuf[sizeof(nombreBuf) - 1] = '\0';

    if (ImGui::InputText("Nombre", nombreBuf, IM_ARRAYSIZE(nombreBuf)))
    {
        extremo->Nombre() = std::string(nombreBuf);
    }

    float pos[2] = {extremo->Posicion().x, extremo->Posicion().y};
    if (ImGui::DragFloat2("Posicion", pos, 1.f))
    {
        extremo->Posicion() = Vector2f(pos[0], pos[1]);
    }

    float rot = extremo->Rotacion();
    if (ImGui::SliderFloat("Rotacion", &rot, -180.f, 180.f))
    {
        extremo->Rotacion() = rot;
    }

    float esc[2] = {extremo->Escala().x, extremo->Escala().y};
    if (ImGui::DragFloat2("Escala", esc, 0.1f, 0.1f, 10.f))
    {
        extremo->Escala() = Vector2f(esc[0], esc[1]);
    }

    float tam[2] = {extremo->Tamano().x, extremo->Tamano().y};
    if (ImGui::DragFloat2("Tamano", tam, 1.f, 1.f, 512.f))
    {
        extremo->Tamano() = Vector2f(tam[0], tam[1]);
    }

    Color c = extremo->GetColor();
    float col[3] = {c.r / 255.f, c.g / 255.f, c.b / 255.f};
    if (ImGui::ColorEdit3("Color", col))
    {
        extremo->GetColor() = Color(
            static_cast<uint8_t>(col[0] * 255.f),
            static_cast<uint8_t>(col[1] * 255.f),
            static_cast<uint8_t>(col[2] * 255.f)
        );
    }

    const char *tipos[] = {"Rectangulo", "Circulo", "Sprite"};
    int tipoActual = static_cast<int>(extremo->GetTipo());
    if (ImGui::Combo("Tipo", &tipoActual, tipos, IM_ARRAYSIZE(tipos)))
    {
        extremo->GetTipo() = static_cast<TipoExtremo>(tipoActual);
    }

    if (extremo->GetTipo() != TipoExtremo::Sprite)
    {
        if (ImGui::Button("Asignar Sprite"))
        {
            char const *filter[] = {"*.png", "*.jpg", "*.jpeg", "*.bmp"};
            char const *archivo = tinyfd_openFileDialog(
                "Seleccionar imagen", "", 4, filter, "Imagenes", 0);
            if (archivo)
            {
                extremo->CargarSprite(archivo);
            }
        }
    }
    else
    {
        if (ImGui::Button("Cambiar Sprite"))
        {
            char const *filter[] = {"*.png", "*.jpg", "*.jpeg", "*.bmp"};
            char const *archivo = tinyfd_openFileDialog(
                "Seleccionar imagen", "", 4, filter, "Imagenes", 0);
            if (archivo)
            {
                extremo->CargarSprite(archivo);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Quitar Sprite"))
        {
            extremo->GetTipo() = TipoExtremo::Rectangulo;
            extremo->Tamano() = Vector2f(60.f, 60.f);
        }
    }

    ImGui::End();
}
