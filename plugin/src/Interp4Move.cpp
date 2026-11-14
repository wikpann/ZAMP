#include <iostream>
#include "Interp4Move.hh"


using std::cout;
using std::endl;


extern "C" {
  AbstractInterp4Command* CreateCmdInterp(void);
}




/*!
 * \brief Tworzy obiekt klasy Interp4Move.
 *
 * Tworzy obiekt klasy Interp4Move.
 * \return Zwraca wskaźnik na obiekt klasy bazowej utworzonego
 *         obiektu klas Inter4Move.
 */
AbstractInterp4Command* CreateCmdInterp(void)
{
  return new Interp4Move();
}


/*!
 *
 */
Interp4Move::Interp4Move()
{
  _ObjectName = "";
  _Speed = 0;
  _Distance = 0;
}



/*!
 * Wyświetla składnię polecenia.
 */
void Interp4Move::PrintSyntax() const
{
  cout << "   Move  NazwaObiektu  Szybkosc[m/s]  DlugoscDrogi[m]" << endl;
}


bool Interp4Move::ReadParams(std::istream &rStrm_CmdList) {
  rStrm_CmdList >> _ObjectName >> _Speed >> _Distance;

  if(rStrm_CmdList.fail()) {
    std::cerr << "!!! Move: Błędny format lub za mało parametrów." << std::endl;
    return false;
  }

  if (_Distance < 0) {
    std::cerr << "!!! Move: Długość drogi nie może być ujemna." << std::endl;
    return false;
  }
  std::cout << _Speed << std::endl;

  return true;
}