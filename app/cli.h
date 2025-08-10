#pragma once
#include <string>
#include <vector>

struct Options {
    std::string target;
    std::string recordPath;
    bool overlay = false;
    double threshold = 25.0;
    std::vector<int> percentiles{95,99};
    int pid = 0;
};

Options parseArgs(int argc, char** argv);
