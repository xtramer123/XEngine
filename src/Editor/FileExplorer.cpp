#include "Editor/FileExplorer.hpp"
#include <imgui.h>
using namespace ImGui;
FileExplorer::FileExplorer()
{
    E_RutaActual = filesystem::current_path() / "assets";
    if (!filesystem::exists(E_RutaActual))
    {
        filesystem::create_directories(E_RutaActual);
    }
}

void FileExplorer::Draw()
{
    Begin("Explorador de Recursos");
    if (E_RutaActual.filename() != "assets")
    {
        if (Button("<- Volver"))
        {
            // aqui regresamos a la ruta si estamos en una subcarpeta
            E_RutaActual = E_RutaActual.parent_path();
        }
        SameLine();
    }

    // Mostrar ruta actual de forma visual
    Text("Directorio Actual: %s", E_RutaActual.filename().string().c_str());
    Separator();

    // recorrer disco duro
    for (const auto &entry : filesystem::directory_iterator(E_RutaActual))
    {
        const auto &path = entry.path();
        string fileNameStr = path.filename().string();

        if (entry.is_directory())
        {
            if (Button(("[Carpeta] -> " + fileNameStr).c_str()))
            {
                E_RutaActual /= path.filename();
            }
        }
        else
        {
            Text("📄 %s", fileNameStr.c_str());
        }
    }
    ImGui::End();
}

FileExplorer::~FileExplorer()
{
}