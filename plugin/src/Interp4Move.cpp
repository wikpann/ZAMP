#include <iostream>
#include "Interp4Move.hh"
#include "GeomObject.hh"
#include <unistd.h>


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
Interp4Move::Interp4Move() : _PartialDelay(0.5), _ObjectName(""), _Speed(0), _Distance(0) {}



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

  return true;
}

bool Interp4Move::ExecCmd(Scene &Scn, ComChannel &Channel)
{
  std::shared_ptr<GeomObject> p_object = Scn.FindGeomObject(_ObjectName);
  if(p_object == nullptr) {
    Scn.AddGeomObj(_ObjectName);
    p_object = Scn.FindGeomObject(_ObjectName);
  }
  // p_object->UseOrient_m().Normalize();
  // p_object->UsePos_m() = p_object->GetPos_m() + p_object->GetOrient_m() * _Distance;

  // std::cout << "Nowa pozycja obiektu " << _ObjectName << ": " << p_object->GetPos_m() << std::endl;

  double current_distance = 0;
  double one_step_distance = _Speed * _PartialDelay;
  {
    std::lock_guard<std::mutex> Lock(p_object->UseGuard());
    p_object->UseOrient_m().Normalize();
  }
  while(current_distance < _Distance) {
    std::ostringstream pos_string;
    {
      std::lock_guard<std::mutex> Lock(p_object->UseGuard());
      p_object->UsePos_m() = p_object->GetPos_m() + (p_object->GetOrient_m() * one_step_distance);
      pos_string << p_object->GetPos_m();
    }
    current_distance += one_step_distance;
    //std::cout << "Pozycja " << _ObjectName << ": " << p_object->GetPos_m() << std::endl;
    const std::string pos_message = "Pozycja " + _ObjectName + ": " + pos_string.str();
    Channel.Print(pos_message);
    usleep(static_cast<int>(_PartialDelay * 1000000));
  }


  return true;
}
