#include "Editor/ViewportPanel.hpp"
#include <imgui.h>
#include <imgui-SFML.h>
#include <cmath>

ViewportPanel::ViewportPanel()
    : E_zoom(1.f)
    , E_arrastrando(false)
    , E_indiceArrastre(-1)
{
    (void)E_renderTexture.resize({800, 600});
}

ViewportPanel::~ViewportPanel()
{
}

Vector2f ViewportPanel::ScreenToWorld(const Vector2f &local, const Vector2f &tamVp, float anchoM, float altoM) const
{
    return Vector2f(
        (local.x / tamVp.x - 0.5f) * anchoM,
        (0.5f - local.y / tamVp.y) * altoM
    );
}

void ViewportPanel::DibujarGrid(RenderTarget &target) const
{
    float tamano = 50.f * E_zoom;
    int numLineas = 20;

    VertexArray lineas(PrimitiveType::Lines);

    Color colorGrid(70, 70, 70);
    Color colorEje(100, 100, 100);

    for (int i = -numLineas; i <= numLineas; i++)
    {
        float posX = i * tamano;
        float posY = i * tamano;
        Color c = (i == 0) ? colorEje : colorGrid;

        Vertex vx1, vx2;
        vx1.position = Vector2f(posX, -numLineas * tamano);
        vx1.color = c;
        vx2.position = Vector2f(posX, numLineas * tamano);
        vx2.color = c;
        lineas.append(vx1);
        lineas.append(vx2);

        Vertex vy1, vy2;
        vy1.position = Vector2f(-numLineas * tamano, posY);
        vy1.color = c;
        vy2.position = Vector2f(numLineas * tamano, posY);
        vy2.color = c;
        lineas.append(vy1);
        lineas.append(vy2);
    }

    target.draw(lineas);
}

void ViewportPanel::DibujarEjes(RenderTarget &target) const
{
    float largo = 150.f * E_zoom;

    VertexArray ejes(PrimitiveType::Lines, 4);

    ejes[0].position = Vector2f(-largo, 0.f);
    ejes[0].color = Color::Red;
    ejes[1].position = Vector2f(largo, 0.f);
    ejes[1].color = Color::Red;

    ejes[2].position = Vector2f(0.f, -largo);
    ejes[2].color = Color::Green;
    ejes[3].position = Vector2f(0.f, largo);
    ejes[3].color = Color::Green;

    target.draw(ejes);

    CircleShape puntaX(6.f);
    puntaX.setOrigin({6.f, 6.f});
    puntaX.setPosition({largo, 0.f});
    puntaX.setFillColor(Color::Red);
    target.draw(puntaX);

    CircleShape puntaY(6.f);
    puntaY.setOrigin({6.f, 6.f});
    puntaY.setPosition({0.f, largo});
    puntaY.setFillColor(Color::Green);
    target.draw(puntaY);
}

int HitTest(const vector<unique_ptr<Extremo>> &extremos, const Vector2f &worldPos)
{
    for (int i = 0; i < (int)extremos.size(); i++)
    {
        Vector2f diff = extremos[i]->Posicion() - worldPos;
        float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        float radio = std::max(extremos[i]->Tamano().x, extremos[i]->Tamano().y) * 0.5f
                      * std::max(extremos[i]->Escala().x, extremos[i]->Escala().y);
        if (dist < std::max(radio, 30.f))
            return i;
    }
    return -1;
}

void ViewportPanel::Draw(const Vector2f &tamanoDisponible,
                         vector<unique_ptr<Extremo>> &extremos,
                         int &seleccionado)
{
    (void)E_renderTexture.resize(Vector2u(
        static_cast<unsigned>(tamanoDisponible.x),
        static_cast<unsigned>(tamanoDisponible.y)
    ));

    float anchoM = tamanoDisponible.x * E_zoom;
    float altoM = tamanoDisponible.y * E_zoom;

    Color fondoViewport(25, 25, 30);
    E_renderTexture.clear(fondoViewport);

    View vista(Vector2f(0.f, 0.f), Vector2f(anchoM, altoM));
    E_renderTexture.setView(vista);

    DibujarGrid(E_renderTexture);
    DibujarEjes(E_renderTexture);

    for (auto &extremo : extremos)
    {
        extremo->Dibujar(E_renderTexture);
    }

    if (seleccionado >= 0 && seleccionado < (int)extremos.size())
    {
        auto &ext = extremos[seleccionado];
        Vector2f tamFinal = Vector2f(
            ext->Tamano().x * ext->Escala().x + 8.f,
            ext->Tamano().y * ext->Escala().y + 8.f
        );
        RectangleShape borde(tamFinal);
        borde.setOrigin(tamFinal / 2.f);
        borde.setPosition(ext->Posicion());
        borde.setRotation(degrees(ext->Rotacion()));
        borde.setFillColor(Color::Transparent);
        borde.setOutlineColor(Color(255, 200, 50));
        borde.setOutlineThickness(2.f);
        E_renderTexture.draw(borde);
    }

    E_renderTexture.display();

    ImGui::Image(E_renderTexture.getTexture(),
                 Vector2f(static_cast<float>(E_renderTexture.getSize().x),
                          static_cast<float>(E_renderTexture.getSize().y)));

    Vector2f imgMin = ImGui::GetItemRectMin();
    Vector2f imgMax = ImGui::GetItemRectMax();
    Vector2f imgSize = imgMax - imgMin;

    ImGui::SetCursorScreenPos(imgMin);
    ImGui::InvisibleButton("##vp_interact", imgSize);
    bool btnHov = ImGui::IsItemHovered();
    bool btnAct = ImGui::IsItemActive();
    bool btnActed = ImGui::IsItemActivated();
    bool btnDeact = ImGui::IsItemDeactivated();

    if (btnHov && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
        ImGui::OpenPopup("ViewportCtx");

    if (ImGui::BeginPopup("ViewportCtx"))
    {
        if (ImGui::MenuItem("Nuevo Extremo"))
        {
            int idx = (int)extremos.size();
            extremos.push_back(make_unique<Extremo>("Extremo_" + to_string(idx + 1)));
            seleccionado = idx;
        }
        if (seleccionado >= 0 && ImGui::MenuItem("Eliminar"))
        {
            extremos.erase(extremos.begin() + seleccionado);
            seleccionado = -1;
            E_arrastrando = false;
            E_indiceArrastre = -1;
        }
        ImGui::EndPopup();
    }

    Vector2f mousePos = ImGui::GetMousePos();
    Vector2f local = mousePos - imgMin;

    Vector2f world = ScreenToWorld(local, imgSize, anchoM, altoM);

    if (btnDeact)
    {
        E_arrastrando = false;
        E_indiceArrastre = -1;
    }

    if (btnActed)
    {
        int hit = HitTest(extremos, world);
        if (hit >= 0)
        {
            seleccionado = hit;
            E_arrastrando = true;
            E_indiceArrastre = hit;
            E_offsetArrastre = extremos[hit]->Posicion() - world;
        }
        else
        {
            seleccionado = -1;
        }
    }

    if (E_arrastrando && btnAct)
    {
        if (E_indiceArrastre >= 0 && E_indiceArrastre < (int)extremos.size())
        {
            extremos[E_indiceArrastre]->Posicion() = world + E_offsetArrastre;
        }
    }
}
