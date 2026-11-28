#ifndef  COMMAND4MOVE_HH
#define  COMMAND4MOVE_HH

#include "AbstractInterp4Command.hh"

/*!
 * \file
 * \brief Definicja klasy Interp4Move
 *
 * Plik zawiera definicję klasy Interp4Move ...
 */

/*!
 * \brief Modeluje interpreter polecenia Move
 *
 *  Klasa modeluje interpreter polecenie dla modelu obiektu fizycznego,
 *  które wymusza jego ruch.
 */
class Interp4Move: public AbstractInterp4Command {
private:
    std::string _ObjectName;
    double _Speed;
    double _Distance;
    
    const double _PartialDelay;
public:
  /*!
   * \brief
   */
  Interp4Move();  
  /*!
   * \brief Wyświetla postać bieżącego polecenia (nazwę oraz wartości parametrów)
   */
  virtual void PrintSyntax() const override;
  virtual bool ReadParams(std::istream &rStrm_CmdList) override;
  virtual bool ExecCmd(Scene &Scn, ComChannel &Channel) override;

 };

#endif
