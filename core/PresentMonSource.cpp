#include "PresentMonSource.h"
#include <sstream>
#include <chrono>
#include <random>
#ifdef _WIN32
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#endif

PresentMonSource::PresentMonSource(int pid, std::string presentmonPath)
    : pid_(pid), path_(std::move(presentmonPath)) {}

PresentMonSource::~PresentMonSource(){ stop(); }

void PresentMonSource::start(Callback cb) {
    if(running_) return;
    running_ = true;
    worker_ = std::jthread([this, cb](std::stop_token st){
#ifdef _WIN32
        SECURITY_ATTRIBUTES sa{sizeof(SECURITY_ATTRIBUTES)};
        sa.bInheritHandle = TRUE;
        sa.lpSecurityDescriptor = nullptr;
        HANDLE readPipe, writePipe;
        CreatePipe(&readPipe, &writePipe, &sa, 0);
        SetHandleInformation(readPipe, HANDLE_FLAG_INHERIT, 0);

        std::string cmd = path_ + " --no_csv --output_std --filter_pid " + std::to_string(pid_);
        STARTUPINFOA si{}; si.cb = sizeof(si);
        si.dwFlags |= STARTF_USESTDHANDLES;
        si.hStdOutput = writePipe;
        si.hStdError = writePipe;
        PROCESS_INFORMATION pi{};
        if(!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)){
            running_ = false; return; }
        CloseHandle(writePipe);
        int fd = _open_osfhandle((intptr_t)readPipe, _O_TEXT);
        FILE* stream = _fdopen(fd, "r");
        char line[1024];
        // skip header
        fgets(line, sizeof(line), stream);
        while(!st.stop_requested() && running_ && fgets(line, sizeof(line), stream)){
            std::string_view sv(line);
            // PresentMon CSV columns: Application,ProcessID,SwapChainAddress,Runtime,SyncInterval,...,msBetweenPresents
            std::stringstream ss(std::string(sv));
            std::string token; int col=0; int pid=0; double tpf=0.0;
            while(std::getline(ss, token, ',')){
                if(col==1) pid = std::atoi(token.c_str());
                if(col==10) tpf = std::atof(token.c_str());
                ++col;
            }
            if(pid==pid_) cb(tpf);
        }
        fclose(stream);
        TerminateProcess(pi.hProcess,0);
        CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
#else
        using namespace std::chrono_literals;
        std::mt19937 rng{std::random_device{}()};
        std::normal_distribution<double> dist(16.0, 4.0);
        while(!st.stop_requested() && running_){
            std::this_thread::sleep_for(16ms);
            cb(std::max(0.0, dist(rng)));
        }
#endif
    });
}

void PresentMonSource::stop() {
    running_ = false;
    if(worker_.joinable()) worker_.request_stop();
}
