#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>
using namespace sf;
using namespace std;

enum class TipoExtremo
{
    Rectangulo,
    Circulo,
    Sprite
};

class Extremo
{
private:
    string m_nombre;
    Vector2f m_posicion;
    float m_rotacion;
    Vector2f m_escala;
    Color m_color;
    TipoExtremo m_tipo;
    shared_ptr<Texture> m_texture;
    Vector2f m_tamano;

public:
    Extremo(const string &nombre = "Extremo");

    void Dibujar(RenderTarget &target) const;

    void CargarSprite(const string &rutaArchivo);

    string &Nombre() { return m_nombre; }
    const string &Nombre() const { return m_nombre; }

    Vector2f &Posicion() { return m_posicion; }
    const Vector2f &Posicion() const { return m_posicion; }

    float &Rotacion() { return m_rotacion; }
    float Rotacion() const { return m_rotacion; }

    Vector2f &Escala() { return m_escala; }
    const Vector2f &Escala() const { return m_escala; }

    Color &GetColor() { return m_color; }
    const Color &GetColor() const { return m_color; }

    TipoExtremo &GetTipo() { return m_tipo; }
    TipoExtremo GetTipo() const { return m_tipo; }

    Vector2f &Tamano() { return m_tamano; }
    const Vector2f &Tamano() const { return m_tamano; }

    bool TieneSprite() const { return m_texture != nullptr; }
    shared_ptr<Texture> GetTexture() const { return m_texture; }
};
