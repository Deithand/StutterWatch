#include "Config.h"
#include <fstream>
#include <sstream>

Config Config::Load(const std::string& path) {
    Config cfg;
    std::ifstream f(path);
    if(!f) return cfg;
    std::string line;
    while(std::getline(f,line)) {
        std::istringstream iss(line);
        std::string key;
        if(!(iss >> key)) continue;
        if(key=="threshold_ms") iss >> cfg.threshold_ms;
        else if(key=="overlay") { int b; iss>>b; cfg.overlay = b!=0; }
    }
    return cfg;
}
