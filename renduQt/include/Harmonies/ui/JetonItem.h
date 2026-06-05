#pragma once

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QGraphicsSceneMouseEvent>
#include "Harmonies/Enums.h"
#include "Harmonies/Jeton.h"

namespace Harmonies {
namespace UI {

class JetonItem : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    JetonItem(CouleurJeton couleur, QGraphicsItem* parent = nullptr, int largeur = 262, int indexDansMain = -1);

    CouleurJeton getCouleur() const { return couleur; }

signals:
    void jetonClique(int index);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    CouleurJeton couleur;
    int indexDansMain;
};

}
}
