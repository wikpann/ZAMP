#include <iostream>
#include "Interp4Rotate.hh"
#include <unistd.h>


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
Interp4Rotate::Interp4Rotate() : _PartialDelay(0.1), _ObjectName(""), _Axis("OX"), _AngularVel(0), _RotationAngle(0) {}

/*!
 * Wyświetla składnię polecenia.
 */
void Interp4Rotate::PrintSyntax() const
{
  cout << "   Rotate  NazwaObiektu  NazwaOsi[OX|OY|OZ]  SzybkoscKatowa[stopnie/s]  KatObrotu[stopnie]" << endl;
}

bool Interp4Rotate::ReadParams(std::istream &rStrm_CmdList) {
  rStrm_CmdList >> _ObjectName >> _Axis >> _AngularVel >> _RotationAngle;

  if(rStrm_CmdList.fail()) {
    std::cerr << "!!! Rotate: Błędny format lub za mało parametrów " << std::endl;
    return false;
  }

  if (_Axis != "OX" && _Axis != "OY" && _Axis != "OZ") {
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
    
    double current_angle = 0.0;
    double step_angle_deg = _AngularVel * _PartialDelay;
    double step_rad = step_angle_deg * M_PI / 180.0;;

    double c = std::cos(step_rad);
    double s = std::sin(step_rad);
    
    while (std::abs(current_angle) < std::abs(_RotationAngle)) {
      std::ostringstream orient_string;
      {
        std::lock_guard<std::mutex> Lock(p_object->UseGuard());
        g3d::Vector orient = p_object->GetOrient_m();
        g3d::Vector rotated = orient;

        double x = orient[0];
        double y = orient[1];
        double z = orient[2];

        if (_Axis == "OX") {
          rotated[1] = y * c - z * s;
          rotated[2] = y * s + z * c;
        } else if (_Axis == "OY") {
          rotated[0] = x * c + z * s;
          rotated[2] = -x * s + z * c;
        } else if (_Axis == "OZ") {
          rotated[0] = x * c - y * s;
          rotated[1] = x * s + y * c;
        }

        rotated.Normalize();
        p_object->UseOrient_m() = rotated;
        orient_string << rotated;
      }

      current_angle += step_angle_deg;
      Channel.Print("Orientacja " + _ObjectName + ": " + orient_string.str());
      Channel.Print("------------------------------------");
      usleep(static_cast<int>(_PartialDelay * 1000000));
    }
    return true;
}