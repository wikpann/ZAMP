#ifndef SCENE_HH
#define SCENE_HH
#include <memory>
#include <map>
#include "GeomObject.hh"


class Scene : public std::map<std::string, std::shared_ptr<GeomObject>> {
public:
    bool AddGeomObj(const std::string &ObjName);
    std::shared_ptr<GeomObject> FindGeomObject(const std::string &ObjName);
};

#endif