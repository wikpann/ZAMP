#ifndef PROGRAMINTERPRETER_HH
#define PROGRAMINTERPRETER_HH

#include <fstream>
#include <mutex>
#include "Set4LibInterface.hh"
#include "Scene.hh"
#include "ComChannel.hh"

class ProgramInterpreter {
private:
    Set4LibInterface _LibManager;
    Scene _Scn;
    ComChannel _Channel;

    void ExecProgram_thread(std::fstream *file);

public:
    ProgramInterpreter();
    bool ExecProgram(const char *FileName_Prog, const char *FileName_Prog2);
};

#endif