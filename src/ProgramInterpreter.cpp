#include <fstream>
#include <thread>
#include <mutex>
#include "ProgramInterpreter.hh"
#include "LibInterface.hh"

bool ProgramInterpreter::ExecProgram(const char *FileName_Prog, const char *FileName_Prog2)
{
  std::fstream file(FileName_Prog);
  std::fstream file(FileName_Prog2);

  if(!file.is_open()) {
    std::cerr << "Nie udało się otworzyć pliku" << std::endl;
    return false;
  }
  
  std::string cmd_name;
  while(file >> cmd_name) {
    std::shared_ptr<LibInterface> cmd = _LibManager.FindPlugin(cmd_name);
    if(cmd == nullptr) {
      _LibManager.AddPlugin(cmd_name);
      cmd = _LibManager.FindPlugin(cmd_name);
    }
    AbstractInterp4Command* interp = cmd->CreateCmd();
    interp->ReadParams(file);
    interp->ExecCmd(Scn);
  }
  return true;
}