#include "Harmonies/ui/VueEmplacement.h"
#include "Harmonies/ui/JetonItem.h"
#include "Harmonies/ui/RessourcesUI.h"
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QCursor>
#include <cmath>
#include <iostream>

namespace Harmonies {
namespace UI {

VueEmplacement::VueEmplacement(size_t index, const Harmonies::Emplacement* modele, double rayon, QGraphicsItem* parent)
    : QGraphicsObject(parent), index(index), modele(modele), rayonEmplacement(rayon)
{
    setDebugVisuals(false);
    setAcceptedMouseButtons(Qt::LeftButton);
    setCursor(Qt::PointingHandCursor);
    mettreAJour();
}

void VueEmplacement::setModele(const Harmonies::Emplacement* modele) {
    this->modele = modele;
    mettreAJour();
}

void VueEmplacement::nettoyerJetons() {
    for (QGraphicsItem* item : childItems()) {
        delete item;
    }
}

void VueEmplacement::mettreAJour() {
    nettoyerJetons();
    dessinerJetons();
}

void VueEmplacement::dessinerJetons() {
    if (!modele) return;

    const std::vector<Harmonies::Jeton>& jetons = modele->getJetons();
    size_t nbJetons = jetons.size();

    // Pour l'affichage, on va les répartir autour du centre.
    // S'il n'y a qu'un jeton, on le met au centre.
    // S'il y en a 2, on les espace un peu.
    // S'il y en a 3, on les met en triangle.
    
    double distanceCentre = 100; // Distance par rapport au centre de l'emplacement

    for (size_t i = 0; i < nbJetons; ++i) {
        // On donne une largeur plus grande (ex: 200) pour qu'ils soient plus gros sur le plateau central
        JetonItem* jetonItem = new JetonItem(jetons[i].getCouleur(), this, 200);
        
        double angle = 0.0;
        double dx = 0.0;
        double dy = 0.0;
        
        if (nbJetons == 1) {
            dx = 0;
            dy = 0;
        } else if (nbJetons == 2) {
            angle = i * M_PI; // 0 ou 180 degrés
            dx = distanceCentre * std::cos(angle);
            dy = distanceCentre * std::sin(angle);
        } else if (nbJetons == 3) {
            angle = i * (2.0 * M_PI / 3.0) - (M_PI / 2.0); // Triangle, pointe en haut (-90 degrés)
            dx = distanceCentre * std::cos(angle);
            dy = distanceCentre * std::sin(angle);
        }
        
        jetonItem->setPos(dx, dy);
    }
}

QRectF VueEmplacement::boundingRect() const {
    return QRectF(-rayonEmplacement, -rayonEmplacement, rayonEmplacement * 2, rayonEmplacement * 2);
}

void VueEmplacement::setDebugVisuals(bool active) {
    auto& res = RessourcesUI::getInstance();

    if (active) {
        // Mode debug : grille blanche visible et fond blanc translucide
        defaultPen = res.getStyloBordureBlanche();
        defaultBrush = res.getPinceauBlancTransparent();
        hoverBrush = res.getPinceauJauneSurvol();
        clickBrush = res.getPinceauVertClick();
    } else {
        // Mode normal : bordures invisibles et fond transparent
        defaultPen = QPen(Qt::NoPen);
        defaultBrush = QBrush(Qt::transparent);
        clickBrush = QBrush(Qt::transparent);
        hoverBrush = res.getPinceauBlancTransparent();
    }
    
    update();
}

void VueEmplacement::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    
    painter->setPen(defaultPen);
    painter->setBrush(defaultBrush);
    painter->drawEllipse(boundingRect());
}

void VueEmplacement::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        std::cout << "Emplacement " << index << " clique!" << std::endl;
        emit emplacementClique(index);
        event->accept();
    } else {
        QGraphicsObject::mousePressEvent(event);
    }
}

}
}
