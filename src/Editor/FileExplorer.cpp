#include "Editor/FileExplorer.hpp"
#include <imgui.h>
using namespace ImGui;
FileExplorer::FileExplorer()
{
    E_CurrentFile = filesystem::current_path() / "assets";
    if (!filesystem::exists(E_CurrentFile))
    {
        filesystem::create_directories(E_CurrentFile);
    }
}

void FileExplorer::Draw()
{
    Begin("Explorador de Recursos");
    if (E_CurrentFile.filename() != "assets")
    {
        if (Button("<- Volver"))
        {
            E_CurrentFile = E_CurrentFile.parent_path();
        }
        SameLine();
    }

    // Mostrar ruta actual de forma visual
    Text("Directorio Actual: %s", E_CurrentFile.filename().string().c_str());
    Separator();

    // recorrer disco duro
    for (const auto &entry : filesystem::directory_iterator(E_CurrentFile))
    {
        const auto &path = entry.path();
        string fileNameStr = path.filename().string();

        if (entry.is_directory())
        {
            if (Button(("[Carpeta]" + fileNameStr).c_str()))
            {
                E_CurrentFile /= path.filename();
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