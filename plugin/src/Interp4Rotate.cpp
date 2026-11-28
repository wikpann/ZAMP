#include <iostream>
#include "Interp4Rotate.hh"


using std::cout;
using std::endl;


extern "C" {
  AbstractInterp4Command* CreateCmdInterp(void);
}




/*!
 * \brief Tworzy obiekt klasy Interp4Rotate.
 *
 * Tworzy obiekt klasy Interp4Rotate.
 * \return Zwraca wskaźnik na obiekt klasy bazowej utworzonego
 *         obiektu klas Inter4Rotate.
 */
AbstractInterp4Command* CreateCmdInterp(void)
{
  return new Interp4Rotate();
}


/*!
 *
 */
Interp4Rotate::Interp4Rotate()
{
  _ObjectName = "";
  _Axis = 'x';
  _AngularVel = 0;
  _RotationAngle = 0;
}



/*!
 * Wyświetla składnię polecenia.
 */
void Interp4Rotate::PrintSyntax() const
{
  cout << "   Rotate  NazwaObiektu  NazwaOsi[x|y|z]  SzybkoscKatowa[stopnie/s]  KatObrotu[stopnie]" << endl;
}

bool Interp4Rotate::ReadParams(std::istream &rStrm_CmdList) {
  rStrm_CmdList >> _ObjectName >> _Axis >> _AngularVel >> _RotationAngle;

  if(rStrm_CmdList.fail()) {
    std::cerr << "!!! Rotate: Błędny format lub za mało parametrów " << std::endl;
    return false;
  }

  if (_Axis != 'x' && _Axis != 'y' && _Axis != 'z') {
    std::cerr << "!!! Rotate: Nieprawidłowa nazwa osi " << std::endl;
    return false;
  }
  if (_RotationAngle < 0) {
    std::cerr << "!!! Rotate: Kąt obrotu nie może być ujemny " << std::endl;
    return false;
  }


  return true;
}

bool Interp4Rotate::ExecCmd(Scene &Scn, ComChannel &Channel)
{
    std::shared_ptr<GeomObject> p_object = Scn.FindGeomObject(_ObjectName);
    if(p_object == nullptr) {
      Scn.AddGeomObj(_ObjectName);
      p_object = Scn.FindGeomObject(_ObjectName);
    }

    std::cout << "Parametry obrotu obiektu " << _ObjectName << " [oś;szybkość kątowa;kąt obrotu]: " << _Axis << ";" << _AngularVel << ";" <<_RotationAngle << std::endl;

    return true;
}