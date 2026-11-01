#include "Models/Head/Object/robject.h"

RObject::RObject(FileManager::RootObj robj, bool falag)
    : obj(robj),
    isDrag(falag)
{}

FileManager::RootObj RObject::getRObj() {return obj;};

bool RObject::isDraggable() {return isDrag;};
