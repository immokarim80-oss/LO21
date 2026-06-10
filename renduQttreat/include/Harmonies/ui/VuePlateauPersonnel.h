#pragma once

#include <QGraphicsObject>
#include <QPixmap>
#include <map>
#include "Harmonies/PlateauPersonnel.h"
#include "Harmonies/ui/RessourcesUI.h"
#include "Harmonies/ui/CaseItem.h"

namespace Harmonies {
namespace UI {

class VuePlateauPersonnel : public QGraphicsObject {
    Q_OBJECT
public:
    VuePlateauPersonnel(Harmonies::PlateauPersonnel* modele, QGraphicsItem* parent = nullptr);
    
    void setModele(Harmonies::PlateauPersonnel* modele);
    void mettreAJour();
    void setDebugVisuals(bool active);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    Harmonies::PlateauPersonnel* plateau;
    QPixmap background;
    std::map<Harmonies::Coordonnee, CaseItem*> cases;
    
    // Constantes de calibration (déterminées précédemment)
    double rayon;
    double offsetX;
    double offsetY;
    
    void dessinerGrille();
    void supprimerGrille();

signals:
    void casePlateauCliquee(Harmonies::Coordonnee coord);
};

}
}
