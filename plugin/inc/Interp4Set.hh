#ifndef  COMMAND4Set_HH
#define  COMMAND4Set_HH

#include "AbstractInterp4Command.hh"
#include "GeomObject.hh"
/*!
 * \file
 * \brief Definicja klasy Interp4Set
 *
 * Plik zawiera definicję klasy Interp4Set ...
 */

struct Pos {
    double x = 0;
    double y = 0;
    double z = 0;
};

struct Angle {
    double phi = 0;
    double theta = 0;
    double psi = 0; 
};

/*!
 * \brief Modeluje interpreter polecenia Set
 *
 *  Klasa modeluje interpreter polecenie dla modelu obiektu fizycznego,
 *  które wymusza jego pozycję.
 */
class Interp4Set: public AbstractInterp4Command {
private:
    std::string _ObjectName;
    Pos _Position;
    Angle _Angle;
public:
  /*!
   * \brief
   */
  Interp4Set();  
  /*!
   * \brief Wyświetla postać bieżącego polecenia (nazwę oraz wartości parametrów)
   */
  virtual void PrintSyntax() const override;
  virtual bool ReadParams(std::istream &rStrm_CmdList) override;
  virtual bool ExecCmd(Scene &Scn, ComChannel &Channel) override;
 };

#endif
