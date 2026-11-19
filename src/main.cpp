#include <iostream>
#include "AbstractInterp4Command.hh"
#include "LibInterface.hh"
#include "Set4LibInterface.hh"
#include "ProgramInterpreter.hh"

int main(int argc, char* argv[])
{
  ///////
  if(argc < 2) {
    std::cout << "Za mała liczba argumentów" << std::endl;
    return 1;
  }

  //////

  ProgramInterpreter intpr;
  intpr.ExecProgram(argv[1], argv[2]);

  return 0;
}
