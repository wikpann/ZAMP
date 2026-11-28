#include <iostream>
#include "Interp4Pause.hh"


using std::cout;
using std::endl;


extern "C" {
  AbstractInterp4Command* CreateCmdInterp(void);
}




/*!
 * \brief Tworzy obiekt klasy Interp4Pause.
 *
 * Tworzy obiekt klasy Interp4Pause.
 * \return Zwraca wskaźnik na obiekt klasy bazowej utworzonego
 *         obiektu klas Inter4Pause.
 */
AbstractInterp4Command* CreateCmdInterp(void)
{
  return new Interp4Pause();
}


/*!
 *
 */
Interp4Pause::Interp4Pause()
{
  _ObjectName = "";
  _PauseTime = 0;
}



/*!
 * Wyświetla składnię polecenia.
 */
void Interp4Pause::PrintSyntax() const
{
  cout << "   Pause  NazwaObiektu  CzasPausyMs[ms]" << endl;
}

bool Interp4Pause::ReadParams(std::istream &rStrm_CmdList) {
  rStrm_CmdList >> _ObjectName >> _PauseTime;

  if(rStrm_CmdList.fail()) {
    std::cerr << "!!! Pause: Błędny format lub za mało parametrów." << std::endl;
    return false;
  }

  if (_PauseTime < 0) {
    std::cerr << "!!! Pause: Czas zatrzymania nie może być ujemny." << std::endl;
    return false;
  }

  return true;
}

bool Interp4Pause::ExecCmd(Scene &Scn, ComChannel &Channel)
{
    std::shared_ptr<GeomObject> p_object = Scn.FindGeomObject(_ObjectName);
    if(p_object == nullptr) {
      Scn.AddGeomObj(_ObjectName);
      p_object = Scn.FindGeomObject(_ObjectName);
    }
    std::cout << "Czas zatrzymania obiektu: " << _ObjectName << ": " << _PauseTime << std::endl;

    return true;
}