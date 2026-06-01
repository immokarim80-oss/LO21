#pragma once

#include <QGraphicsObject>
#include <QPen>
#include <QBrush>
#include <vector>
#include "Harmonies/Emplacement.h"

namespace Harmonies {
namespace UI {

class VueEmplacement : public QGraphicsObject {
    Q_OBJECT
public:
    VueEmplacement(size_t index, const Harmonies::Emplacement* modele, double rayonEmplacement = 40.0, QGraphicsItem* parent = nullptr);

    void setModele(const Harmonies::Emplacement* modele);
    void mettreAJour();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    size_t getIndex() const { return index; }
    void setDebugVisuals(bool active);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

signals:
    void emplacementClique(size_t index);

private:
    size_t index;
    const Harmonies::Emplacement* modele;
    double rayonEmplacement;

    QPen defaultPen;
    QBrush defaultBrush;
    QBrush hoverBrush;
    QBrush clickBrush;

    void dessinerJetons();
    void nettoyerJetons();
};

}
}
