cmake_minimum_required(VERSION 3.14)
project(XEngine VERSION 0.1.0 LANGUAGES C CXX)

# 1. Configurar el estándar de C++17 (Requerido para <filesystem>)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 2. Descargar dependencias desde GitHub automáticamente
include(FetchContent)

# ==============================================================================
# 2. DEPENDENCIAS DESDE GITHUB (FetchContent)
# ==============================================================================
include(FetchContent)

# --- 2.1. SFML ---
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        2.6.1
)
set(SFML_BUILD_EXAMPLES OFF CACHE INTERNAL "")
set(SFML_BUILD_TESTS OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(SFML)

# Truco para que imgui-sfml sepa dónde está SFML
set(SFML_DIR "${XEngine_BINARY_DIR}/_deps/sfml-build" CACHE PATH "Path to SFML" FORCE)


# --- 2.2. DEAR IMGUI (El motor de interfaz original) ---
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.89.9 # Una versión estable y muy compatible con imgui-sfml v2.6
)
FetchContent_MakeAvailable(imgui)

# Truco para que imgui-sfml sepa dónde se descargó el código de ImGui
set(IMGUI_DIR "${XEngine_BINARY_DIR}/_deps/imgui-src" CACHE PATH "Path to ImGui" FORCE)


# --- 2.3. IMGUI-SFML (El conector) ---
FetchContent_Declare(
    ImGui-SFML
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG        v2.6
)
FetchContent_MakeAvailable(ImGui-SFML)

# 3. Buscar todos tus archivos fuentes dentro de src/
file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS 
    "src/*.cpp"
    "src/*.h"
    "src/*.hpp"
)

# 4. Crear tu ejecutable
add_executable(XEngine ${SRC_FILES})

# 5. Configurar carpetas de inclusión
target_include_directories(XEngine PRIVATE src)

# 6. Enlazar SFML e ImGui-SFML
target_link_libraries(XEngine PRIVATE 
    sfml-graphics 
    sfml-window 
    sfml-system 
    sfml-audio
    ImGui-SFML::ImGui-SFML
)