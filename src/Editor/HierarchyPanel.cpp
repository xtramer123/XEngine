#include "Editor/HierarchyPanel.hpp"
#include <imgui.h>

HierarchyPanel::HierarchyPanel()
{
}

HierarchyPanel::~HierarchyPanel()
{
}

void HierarchyPanel::Draw(vector<unique_ptr<Extremo>> &extremos, int &seleccionado)
{
    ImGui::Begin("Jerarquia");

    if (ImGui::Button("+ Nuevo Extremo"))
    {
        int idx = (int)extremos.size();
        extremos.push_back(make_unique<Extremo>("Extremo_" + to_string(idx + 1)));
        seleccionado = idx;
    }

    ImGui::Separator();

    for (int i = 0; i < (int)extremos.size(); i++)
    {
        auto &ext = extremos[i];
        string etiqueta = ext->Nombre() + "##" + to_string(i);
        bool estaSeleccionado = (i == seleccionado);

        if (ImGui::Selectable(etiqueta.c_str(), &estaSeleccionado))
        {
            seleccionado = i;
        }

        if (ImGui::BeginDragDropSource())
        {
            ImGui::SetDragDropPayload("EXTREMO", &i, sizeof(int));
            ImGui::Text("%s", ext->Nombre().c_str());
            ImGui::EndDragDropSource();
        }

        if (ImGui::BeginPopupContextItem())
        {
            if (ImGui::MenuItem("Eliminar"))
            {
                extremos.erase(extremos.begin() + i);
                if (seleccionado == i)
                    seleccionado = -1;
                else if (seleccionado > i)
                    seleccionado--;
                ImGui::EndPopup();
                ImGui::End();
                return;
            }
            ImGui::EndPopup();
        }
    }

    ImGui::End();
}
