#ifndef GEOMOBJECT_HH
#define GEOMOBJECT_HH
#include <string>
#include "g3dVector.hh"

class GeomObject {
private:
    std::string &Name;
    g3d::Vector _Pos_m;

public:
    const std::string &GetName() const;
    void SetName(const std::string &Name);
    const g3d::Vector GetPos_m() const;
    g3d::Vector &UsePos_m();
};

#endif