#include "Harmonies/ui/JetonItem.h"
#include "Harmonies/ui/RessourcesUI.h"

namespace Harmonies {
namespace UI {

JetonItem::JetonItem(CouleurJeton c, QGraphicsItem* parent, int largeur, int indexDansMain)
    : QObject(), QGraphicsPixmapItem(parent), couleur(c), indexDansMain(indexDansMain)
{
    QPixmap img = RessourcesUI::getInstance().getJetonPixmap(c);
    
    double scaleFactor = (double)largeur / img.width();
    
    setPixmap(img);
    setScale(scaleFactor);
    
    // Pour centrer l'image
    int w = img.width();
    int h = img.height();
    
    // On décale le dessin pour que le centre de l'image (en bas) soit sur (0,0)
    setOffset(-w / 2.0, -h / 2.0);
    
    if (indexDansMain != -1) {
        setAcceptedMouseButtons(Qt::LeftButton);
    } else {
        // Le jeton ne doit pas bloquer les clics destinés à l'hexagone en dessous
        setAcceptedMouseButtons(Qt::NoButton);
    }
}

void JetonItem::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (indexDansMain != -1) {
        emit jetonClique(indexDansMain);
    }
    QGraphicsPixmapItem::mousePressEvent(event);
}

}
}
