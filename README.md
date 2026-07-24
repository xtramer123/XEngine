<div align="center">

# ⚙️ XEngine

### *Un motor grafico 2D hecho con fe, sudor y mucho amor por los videojuegos*

*XE = **X**tramer **E**ngine*

![C++](https://img.shields.io/badge/C%2B%2B-17-blue?style=flat&logo=cplusplus&logoColor=white)
![SFML](https://img.shields.io/badge/SFML-2.6.1-green?style=flat)
![Dear ImGui](https://img.shields.io/badge/Dear%20ImGui-1.89.9-purple?style=flat)
![CMake](https://img.shields.io/badge/CMake-3.14-orange?style=flat&logo=cmake&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-yellow?style=flat)

</div>

---

## Que es XEngine?

XEngine es un **motor grafico en 2D** en etapa basica, creado por alguien que esta empezando en el mundo de la programacion de motores graficos. No soy un experto, de hecho soy bastante novato, pero con la ayuda de IA y muchas ganas de aprender, estoy construyendo este proyecto paso a paso.

La idea es aprender y entender como funciona un motor grafico por dentro, en 2D primero para poder asimilar mejor los conceptos antes de aventurarme al 3D.

> *"Si puedo entender cada linea de codigo en 2D, entonces estare listo para mas."*

---

## Caracteristicas actuales

- Ventana con renderizado vertical sync (VSync)
- Loop principal del motor (eventos, update, render)
- Panel de explorador de archivos integrado
- Panel de inspector con controls de color en tiempo real
- Interfaz grafica con Dear ImGui
- Sistema de dependencias automatico con CMake FetchContent

---

## Tecnologias

| Tecnologia | Uso |
|---|---|
| **C++17** | Lenguaje principal |
| **SFML 2.6.1** | Manejo de ventana, graficos, audio |
| **Dear ImGui 1.89.9** | Interfaz grafica del editor |
| **CMake 3.14** | Sistema de build y dependencias |

---

## Estructura del proyecto

```
XEngine/
├── CMakeLists.txt          # Configuracion del build
├── src/
│   ├── main.cpp            # Punto de entrada
│   ├── Motor/
│   │   ├── Engine.hpp      # Clase principal del motor
│   │   └── Engine.cpp      # Loop del motor
│   └── Editor/
│       ├── FileExplorer.hpp    # Explorador de archivos
│       ├── FileExplorer.cpp
│       ├── InspectorPanel.hpp  # Panel de propiedades
│       └── InspectorPanel.cpp
```

---

## Como compilar

### Requisitos
- CMake 3.14 o superior
- Un compilador compatible con C++17 (GCC, Clang, MSVC)
- Conexion a internet (para descargar las dependencias)

### Pasos

```bash
# Clonar el repositorio
git clone https://github.com/TU-USUARIO/XEngine.git
cd XEngine

# Crear carpeta de build
mkdir build
cd build

# Generar el proyecto con CMake
cmake ..

# Compilar
cmake --build .
```

> Las dependencias (SFML, ImGui, ImGui-SFML) se descargan automaticamente desde GitHub durante el primer build. Solo necesitas tener conexion a internet la primera vez.

---

## Acerca de mi

Soy **xtramer**, un programador aficionado que esta aprendiendo sobre motores graficos. No tengo experiencia profesional en esto, pero tengo muchas ganas de aprender y mejorar. Uso IA como herramienta de apoyo para entender conceptos y resolver problemas, pero siempre intento comprender lo que estoy escribiendo.

Este proyecto es mi forma de aprender programacion de motores graficos de la forma mas honesta posible.

---

## Contribuir

Si quieres ayudar o sugerir mejoras, eres bienvenido! Cualquier aporte es apreciado.

```bash
# Fork -> Branch -> Commit -> Pull Request
```

---

<div align="center">

*Hecho con mucha fe y un toque de Gemini* ✨

</div>
