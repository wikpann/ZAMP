#include <iostream>
#include <fstream>
#include "AbstractInterp4Command.hh"
#include "LibInterface.hh"
#include "Set4LibInterface.hh"

using namespace std;

int main(int argc, char* argv[])
{
  ///////
  std::string line;

  if(argc < 2) {
    std::cout << "Za mała liczba argumentów" << std::endl;
    return 1;
  }
  std::fstream file(argv[1]);

  if(!file.is_open()) {
    std::cerr << "Nie udało się otworzyć pliku" << std::endl;
    return 1;
  }
  //////

  Set4LibInterface plugins;
  
  std::string cmd_name;
  while(file >> cmd_name) {
    std::shared_ptr<LibInterface> cmd = plugins.FindPlugin(cmd_name);
    if(cmd == nullptr) {
      plugins.AddPlugin(cmd_name);
      cmd = plugins.FindPlugin(cmd_name);
    }
    cmd->CreateCmd()->ReadParams(file);
    cmd->CreateCmd()->PrintSyntax();
  }

  return 0;
}
