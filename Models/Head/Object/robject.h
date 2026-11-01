#ifndef ROBJECT_H
#define ROBJECT_H

#include "Models/Head/filemanager.h"
#include <QObject>
#include <ui_executableobjects.h>

class RObject
{


public:
    explicit RObject(FileManager::RootObj robj, bool falag);
    virtual ~RObject() = default;
    FileManager::RootObj getRObj();
    bool isDraggable();
protected:
    FileManager::RootObj obj;
    bool isDrag;
};

#endif // ROBJECT_H
