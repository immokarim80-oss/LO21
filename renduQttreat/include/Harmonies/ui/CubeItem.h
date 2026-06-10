#pragma once

#include <QGraphicsPixmapItem>
#include "Harmonies/Enums.h"

namespace Harmonies {
namespace UI {

class CubeItem : public QGraphicsPixmapItem {
public:
    CubeItem(TypeCube type, QGraphicsItem* parent = nullptr, int largeur = 60);

    TypeCube getType() const { return type; }

private:
    TypeCube type;
};

}
}
