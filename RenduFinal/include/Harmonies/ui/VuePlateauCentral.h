#pragma once

#include <QGraphicsObject>
#include <QPixmap>
#include <vector>
#include "Harmonies/PlateauCentral.h"
#include "Harmonies/ui/VueEmplacement.h"
#include "Harmonies/ui/CarteItem.h"

namespace Harmonies {
namespace UI {

class VuePlateauCentral : public QGraphicsObject {
    Q_OBJECT
public:
    VuePlateauCentral(const Harmonies::PlateauCentral* modele, QGraphicsItem* parent = nullptr);

    void setModele(const Harmonies::PlateauCentral* modele);
    void mettreAJour();
    void setDebugVisuals(bool active);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    const Harmonies::PlateauCentral* plateau;
    QPixmap background;
    
    std::vector<VueEmplacement*> vuesEmplacements;
    std::vector<CarteItem*> vuesCartes;
    
    // Coordonnees pour les 5 emplacements (a calibrer)
    struct CoordCalibration {
        double x;
        double y;
    };
    std::vector<CoordCalibration> coordsEmplacements;

    void initialiserEmplacements();
    void nettoyerEmplacements();

signals:
    void emplacementClique(size_t index);
    void carteCentraleCliquee(Harmonies::Carte* carte);
};

}
}
