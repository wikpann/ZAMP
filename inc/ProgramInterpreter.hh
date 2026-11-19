#ifndef PROGRAMINTERPRETER_HH
#define PROGRAMINTERPRETER_HH

#include "Set4LibInterface.hh"
#include "Scene.hh"

class ProgramInterpreter {
private:
    Set4LibInterface _LibManager;
    Scene Scn;

public:
    bool ExecProgram(const char *FileName_Prog, const char *FileName_Prog2);
    

};

#endif