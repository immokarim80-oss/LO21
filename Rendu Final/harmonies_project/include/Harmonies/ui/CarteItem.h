#pragma once

#include <QGraphicsPixmapItem>
#include <QGraphicsSceneHoverEvent>
#include <QGraphicsSceneMouseEvent>
#include <vector>
#include "Harmonies/Carte.h"

#include <QObject>

namespace Harmonies {
namespace UI {

class CarteItem : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    explicit CarteItem(Carte* carte, QGraphicsItem* parent = nullptr, bool grisee = false);
    ~CarteItem() = default;

    Carte* getCarte() const { return carte; }
    void updateVisuals(); // Pour l'affichage des cubes (plus tard)

protected:
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

signals:
    void carteCliquee(Carte* carte);

private:
    Carte* carte;
    bool estGrisee;
    std::vector<QGraphicsPixmapItem*> cubesVisuals;
    void dessinerCubes();
};

}
}
