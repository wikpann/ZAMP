#include "GeomObject.hh"

GeomObject::GeomObject()
{
    Name = "Object";
    _Pos_m.SetZero();
    _Orient_m = g3d::Vector(1, 0, 0);
}

const std::string &GeomObject::GetName() const
{
    return Name;
}

void GeomObject::SetName(const std::string &Name)
{
    this->Name = Name;
}

const g3d::Vector GeomObject::GetPos_m() const
{
    return _Pos_m;
}

g3d::Vector &GeomObject::UsePos_m()
{
    return _Pos_m;
}

const g3d::Vector GeomObject::GetOrient_m() const
{
    return _Orient_m;
}

g3d::Vector &GeomObject::UseOrient_m()
{
    return _Orient_m;
}

std::mutex &GeomObject::UseGuard()
{
    return _Guard;
}
