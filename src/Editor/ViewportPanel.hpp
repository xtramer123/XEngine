#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Motor/Extremo.hpp"
using namespace sf;
using namespace std;

class ViewportPanel
{
private:
    RenderTexture E_renderTexture;
    float E_zoom;
    bool E_arrastrando;
    int E_indiceArrastre;
    Vector2f E_offsetArrastre;

    void DibujarGrid(RenderTarget &target) const;
    void DibujarEjes(RenderTarget &target) const;
    Vector2f ScreenToWorld(const Vector2f &mouseLocal, const Vector2f &tamVp, float anchoM, float altoM) const;

public:
    ViewportPanel();
    ~ViewportPanel();

    void Draw(const Vector2f &tamanoDisponible,
              vector<unique_ptr<Extremo>> &extremos,
              int &seleccionado);
};
