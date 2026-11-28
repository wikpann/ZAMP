#include <thread>
#include "ProgramInterpreter.hh"
#include "LibInterface.hh"

ProgramInterpreter::ProgramInterpreter()
{
  _LibManager.AddPlugin("Move");
  _LibManager.AddPlugin("Pause");
  _LibManager.AddPlugin("Rotate");
  _LibManager.AddPlugin("Set");
}

bool ProgramInterpreter::ExecProgram(const char *FileName_Prog1, const char *FileName_Prog2)
{
  std::fstream file1(FileName_Prog1);
  std::fstream file2(FileName_Prog2);

  if(!file1.is_open()) {
    std::cerr << "Nie udało się otworzyć pliku nr 1" << std::endl;
    return false;
  }
  if(!file2.is_open()) {
    std::cerr << "Nie udało się otworzyć pliku nr 2" << std::endl;
    return false;
  }
  
  std::thread thread1(&ProgramInterpreter::ExecProgram_thread, this, &file1);
  std::thread thread2(&ProgramInterpreter::ExecProgram_thread, this, &file2);

  thread1.join();
  thread2.join();

  return true;
}

void ProgramInterpreter::ExecProgram_thread(std::fstream *file) {
  std::string cmd_name;
  while(*file >> cmd_name) {
    std::shared_ptr<LibInterface> cmd = _LibManager.FindPlugin(cmd_name);
    if(cmd == nullptr) {
      std::cerr << "Wtyczka o nazwie " << cmd_name << " nie została dodana do Set4LibInterface" << std::endl;
    }
    AbstractInterp4Command* interp = cmd->CreateCmd();
    interp->ReadParams(*file);
    interp->ExecCmd(_Scn, _Channel);
    delete interp;
  }
}
///?