#include "cli.h"
#include <iostream>
#include <sstream>

Options parseArgs(int argc, char** argv){
    Options opt;
    for(int i=1;i<argc;++i){
        std::string a=argv[i];
        if(a=="--target" && i+1<argc) opt.target=argv[++i];
        else if(a=="--record" && i+1<argc) opt.recordPath=argv[++i];
        else if(a=="--overlay") opt.overlay=true;
        else if(a=="--threshold-ms" && i+1<argc) opt.threshold=std::stod(argv[++i]);
        else if(a=="--percentiles" && i+1<argc){
            std::stringstream ss(argv[++i]); std::string tok;
            while(std::getline(ss,tok,',')) opt.percentiles.push_back(std::stoi(tok));
        }
        else if(a=="--pid" && i+1<argc) opt.pid = std::stoi(argv[++i]);
        else if(a=="--help"){
            std::cout << "Usage: stutterwatch --target <title|pid> [--record out.csv] [--overlay]\n";
            std::exit(0);
        }
    }
    return opt;
}
