#pragma once

#include <string>

class FileManager {

    std::string filename = "assets/evolution.txt";

    public:
    FileManager();
    ~FileManager();
    void write(const std::string& content);
    void writeGnuPlotHeader();


};