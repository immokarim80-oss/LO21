#pragma once

#include <QGraphicsPolygonItem>
#include <QGraphicsSceneHoverEvent>
#include <QGraphicsSceneMouseEvent>
#include <QPen>
#include <QBrush>
#include <QGraphicsTextItem>
#include <QObject>
#include <QFont>

#include "Harmonies/Case.h" // Coordonnee
namespace Harmonies {
namespace UI {

class CaseItem : public QObject, public QGraphicsPolygonItem {
    Q_OBJECT
public:
    CaseItem(const Coordonnee& coord, double rayon, double px, double py, QGraphicsItem* parent = nullptr);

    Coordonnee getCoordonnee() const { return coord; }
    
    // Définit le style visuel de la case (debug ou normal)
    void setDebugVisuals(bool active);

    // Met à jour l'affichage des jetons et cubes contenus dans cette case
    void mettreAJourContenu(const Harmonies::Case& caseJeu);

protected:
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

signals:
    void caseCliquee(Coordonnee coord);

private:
    Coordonnee coord;
    QPen defaultPen;
    QBrush defaultBrush;
    QBrush hoverBrush;
    QBrush clickBrush;
    QGraphicsTextItem* debugText = nullptr;
};

}
}
