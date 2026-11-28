#ifndef SCENE_HH
#define SCENE_HH
#include <memory>
#include <map>
#include "GeomObject.hh"
#include <mutex>


class Scene : public std::map<std::string, std::shared_ptr<GeomObject>> {
private:
    std::mutex _Guard;
public:
    bool AddGeomObj(const std::string &ObjName);
    std::shared_ptr<GeomObject> FindGeomObject(const std::string &ObjName);
};

#endif