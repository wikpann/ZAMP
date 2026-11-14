#include "Scene.hh"

bool Scene::AddGeomObj(const std::string &ObjName)
{    
    std::shared_ptr<GeomObject> p_GeomObject(new GeomObject());
    
    if(this->FindGeomObject(ObjName) != nullptr) {
        std::cerr << "!!! Obiekt o nazwie " << ObjName << " już istnieje " << std::endl;
        return false;
    }
    p_GeomObject->SetName(ObjName);
    this->insert_or_assign(ObjName, p_GeomObject);
    return true;
}

std::shared_ptr<GeomObject> Scene::FindGeomObject(const std::string &ObjName)
{
    if(this->find(ObjName) == this->end()) {
        return nullptr;
    }
    
    return (*this)[ObjName];
}
