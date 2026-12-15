#include "ants/handler/file_manager.hpp"
#include <fstream>

FileManager::FileManager() {
    remove(filename.c_str());
    writeGnuPlotHeader();
}

FileManager::~FileManager() {}

void FileManager::write(const std::string& content) {
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        file << content << std::endl;
        file.close();
    }
}

void FileManager::writeGnuPlotHeader() {
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        file << "Day Scouts Soldiers Workers FoodStock" << std::endl;
        file.close();
    }
}