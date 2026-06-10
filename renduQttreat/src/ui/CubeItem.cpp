#include "Harmonies/ui/CubeItem.h"
#include "Harmonies/ui/RessourcesUI.h"

namespace Harmonies {
namespace UI {

CubeItem::CubeItem(TypeCube t, QGraphicsItem* parent, int largeur)
    : QGraphicsPixmapItem(parent), type(t)
{
    QPixmap img = RessourcesUI::getInstance().getCubePixmap(t);
    
    double scaleFactor = (double)largeur / img.width();
    
    setPixmap(img);
    setScale(scaleFactor);
    
    // Centrage sur (0,0)
    int w = img.width();
    int h = img.height();
    
    // On décale le dessin
    setOffset(-w / 2.0, -h / 2.0);
    
    setAcceptedMouseButtons(Qt::NoButton);
}

}
}
