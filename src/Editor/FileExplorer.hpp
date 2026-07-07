#pragma once
#include <filesystem>
#include <string>
using namespace std;

class FileExplorer
{
private:
    filesystem::path E_CurrentFile;

public:
    FileExplorer(/* args */);
    ~FileExplorer();
    void Draw();
};
