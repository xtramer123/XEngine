#include "Motor/Extremo.hpp"

Extremo::Extremo(const string &nombre)
    : m_nombre(nombre)
    , m_posicion(0.f, 0.f)
    , m_rotacion(0.f)
    , m_escala(1.f, 1.f)
    , m_color(200, 120, 50)
    , m_tipo(TipoExtremo::Rectangulo)
    , m_tamano(60.f, 60.f)
{
}

void Extremo::CargarSprite(const string &rutaArchivo)
{
    auto tex = make_shared<Texture>();
    if (tex->loadFromFile(rutaArchivo))
    {
        m_texture = tex;
        m_tipo = TipoExtremo::Sprite;
        m_tamano = Vector2f(static_cast<float>(tex->getSize().x),
                            static_cast<float>(tex->getSize().y));
    }
}

void Extremo::Dibujar(RenderTarget &target) const
{
    if (m_tipo == TipoExtremo::Sprite && m_texture)
    {
        Sprite sprite(*m_texture);
        sprite.setOrigin(m_tamano / 2.f);
        sprite.setPosition(m_posicion);
        sprite.setRotation(degrees(m_rotacion));
        sprite.setScale(m_escala);
        sprite.setColor(m_color);
        target.draw(sprite);
        return;
    }

    if (m_tipo == TipoExtremo::Circulo)
    {
        CircleShape shape(m_tamano.x / 2.f);
        shape.setOrigin(m_tamano / 2.f);
        shape.setPosition(m_posicion);
        shape.setRotation(degrees(m_rotacion));
        shape.setScale(m_escala);
        shape.setFillColor(m_color);
        target.draw(shape);
    }
    else
    {
        RectangleShape shape(m_tamano);
        shape.setOrigin(m_tamano / 2.f);
        shape.setPosition(m_posicion);
        shape.setRotation(degrees(m_rotacion));
        shape.setScale(m_escala);
        shape.setFillColor(m_color);
        target.draw(shape);
    }
}
