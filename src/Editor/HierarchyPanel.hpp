#pragma once
#include <vector>
#include <memory>
#include "Motor/Extremo.hpp"
using namespace std;

class HierarchyPanel
{
public:
    HierarchyPanel();
    ~HierarchyPanel();

    void Draw(vector<unique_ptr<Extremo>> &extremos, int &seleccionado);
};
