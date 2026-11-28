#include <iostream>
#include "Interp4Set.hh"


using std::cout;
using std::endl;


extern "C" {
  AbstractInterp4Command* CreateCmdInterp(void);
}




/*!
 * \brief Tworzy obiekt klasy Interp4Set.
 *
 * Tworzy obiekt klasy Interp4Set.
 * \return Zwraca wskaźnik na obiekt klasy bazowej utworzonego
 *         obiektu klas Inter4Set.
 */
AbstractInterp4Command* CreateCmdInterp(void)
{
  return new Interp4Set();
}


/*!
 *
 */
Interp4Set::Interp4Set()
{
  _ObjectName = "";
}



/*!
 * Wyświetla składnię polecenia.
 */
void Interp4Set::PrintSyntax() const
{
  cout << "   Set  NazwaObiektu  WspX  WspY  WspZ  KatOX[stopnie]  KatOY[stopnie]  KatOZ[stopnie]" << endl;
}

bool Interp4Set::ReadParams(std::istream &rStrm_CmdList) {
  rStrm_CmdList >> _ObjectName >> _Position.x >> _Position.y >> _Position.z >> _Angle.phi >> _Angle.theta >> _Angle.psi;

  if(rStrm_CmdList.fail()) {
    std::cerr << "!!! Rotate: Błędny format lub za mało parametrów " << std::endl;
    return false;
  }

  if (_Position.x < 0 || _Position.y < 0 || _Position.z < 0) {
    std::cerr << "!!! Set: Współrzędne położnia nie mogą być ujemne " << std::endl;
    return false;
  }
  if (_Angle.phi < 0 || _Angle.theta < 0 || _Angle.psi < 0) {
    std::cerr << "!!! Set: Kąty orientacji nie mogą być ujemne " << std::endl;
    return false;
  }


  return true;
}

bool Interp4Set::ExecCmd(Scene &Scn, ComChannel &Channel)
{
    std::shared_ptr<GeomObject> p_object = Scn.FindGeomObject(_ObjectName);
    if(p_object == nullptr) {
      Scn.AddGeomObj(_ObjectName);
      p_object = Scn.FindGeomObject(_ObjectName);
    }
    std::cout << "Współrzędne obiektu " << _ObjectName << "[x;y;z;phi;theta;psi]: " << _Position.x << ";" << _Position.y << ";" << _Position.z << ";" << _Angle.phi << ";" << _Angle.theta << ";"<< _Angle.psi <<std::endl;
  
    return true;
}