#include "Editor/FileExplorer.hpp"
#include <imgui.h>
#include <tinyfiledialogs.h>
#include <fstream>
using namespace ImGui;

FileExplorer::FileExplorer()
{
    E_RutaActual = filesystem::current_path() / "assets";
    if (!filesystem::exists(E_RutaActual))
    {
        filesystem::create_directories(E_RutaActual);
    }
}

void FileExplorer::ImportarAssets()
{
    char const * lFilterPatterns[2] = {"*.png", "*.jpg"};
    char const * lResult = tinyfd_openFileDialog(
        "Importar Asset",
        "",
        2,
        lFilterPatterns,
        "Imagenes (*.png,*.jpg)",
        1
    );

    if (!lResult) return;

    string resultado(lResult);
    size_t pos = 0;
    while (pos < resultado.size())
    {
        size_t barra = resultado.find('|', pos);
        string rutaOrigen;
        if (barra == string::npos)
        {
            rutaOrigen = resultado.substr(pos);
            pos = resultado.size();
        }
        else
        {
            rutaOrigen = resultado.substr(pos, barra - pos);
            pos = barra + 1;
        }

        filesystem::path origen(rutaOrigen);
        filesystem::path destino = E_RutaActual / origen.filename();

        if (filesystem::exists(destino)) continue;

        filesystem::copy(origen, destino);
    }
}

void FileExplorer::Draw()
{
    Begin("Explorador de Recursos");
    if (E_RutaActual.filename() != "assets")
    {
        if (Button("<- Volver"))
        {
            E_RutaActual = E_RutaActual.parent_path();
        }
        SameLine();
    }

    Text("Directorio Actual: %s", E_RutaActual.filename().string().c_str());
    SameLine();

    if (Button("+ Importar"))
    {
        ImportarAssets();
    }

    Separator();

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
            Text("  %s", fileNameStr.c_str());
        }
    }
    ImGui::End();
}

FileExplorer::~FileExplorer()
{
}
