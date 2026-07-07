#pragma once
#include <filesystem>
#include <string>
using namespace std;

class FileExplorer
{
private:
    filesystem::path E_RutaActual;

public:
    FileExplorer(/* args */);
    ~FileExplorer();
    void Draw();
};
