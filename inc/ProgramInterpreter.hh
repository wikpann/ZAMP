#ifndef PROGRAMINTERPRETER_HH
#define PROGRAMINTERPRETER_HH

#include <fstream>
#include <mutex>
#include "Set4LibInterface.hh"
#include "Scene.hh"

class ProgramInterpreter {
private:
    Set4LibInterface _LibManager;
    Scene Scn;
    std::mutex mtx;

    void ExecProgram_thread(std::fstream *file);

public:
    bool ExecProgram(const char *FileName_Prog, const char *FileName_Prog2);
};

#endif