#pragma once
#include <filesystem>
#include <string>
#include <vector>
using namespace std;

class FileExplorer
{
private:
    filesystem::path E_RutaActual;
    void ImportarAssets();

public:
    FileExplorer();
    ~FileExplorer();
    void Draw();
};
