#include "Harmonies/ui/VuePlateauCentral.h"
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <iostream>

namespace Harmonies {
namespace UI {

VuePlateauCentral::VuePlateauCentral(const Harmonies::PlateauCentral* modele, QGraphicsItem* parent)
    : QGraphicsObject(parent), plateau(nullptr)
{
    // Chargement de l'image de fond
    background.load(":/assets/images/PlateauCentral.png");
    
    // Coordonnées pour les 5 emplacements (calibrées)
    coordsEmplacements = {
        {400, 300},
        {980, 300},
        {1180, 864},
        {694, 1200},
        {230, 860}
    };

    if (modele) {
        setModele(modele);
    }
}

void VuePlateauCentral::setModele(const Harmonies::PlateauCentral* modele) {
    plateau = modele;
    initialiserEmplacements();
    mettreAJour();
}

void VuePlateauCentral::nettoyerEmplacements() {
    for (VueEmplacement* v : vuesEmplacements) {
        delete v;
    }
    vuesEmplacements.clear();
}

void VuePlateauCentral::setDebugVisuals(bool active) {
    for (VueEmplacement* vueEmp : vuesEmplacements) {
        vueEmp->setDebugVisuals(active);
    }
}

void VuePlateauCentral::initialiserEmplacements() {
    nettoyerEmplacements();
    if (!plateau) return;

    const std::vector<Harmonies::Emplacement>& emplacements = plateau->getEmplacements();
    
    for (size_t i = 0; i < emplacements.size(); ++i) {
        const auto& emp = emplacements[i];
        VueEmplacement* vueEmp = new VueEmplacement(i, &emp, 182.74, this);
        vueEmp->setPos(coordsEmplacements[i].x, coordsEmplacements[i].y);
        connect(vueEmp, &VueEmplacement::emplacementClique, this, &VuePlateauCentral::emplacementClique);
        vuesEmplacements.push_back(vueEmp);
    }
}

void VuePlateauCentral::mettreAJour() {
    if (!plateau) return;
    
    const std::vector<Harmonies::Emplacement>& emplacements = plateau->getEmplacements();
    for (size_t i = 0; i < vuesEmplacements.size() && i < emplacements.size(); ++i) {
        vuesEmplacements[i]->setModele(&emplacements[i]);
    }
    
    // Nettoyage des anciennes cartes
    for (CarteItem* c : vuesCartes) {
        c->hide();
        c->deleteLater();
    }
    vuesCartes.clear();
    
    // Ajout des nouvelles cartes
    const auto& cartesVisibles = plateau->getCartesAnimalVisibles();
    
    double startX = 1600.0;
    double startY = 60.0;
    double stepX = 825.0;
    
    for (size_t i = 0; i < cartesVisibles.size(); ++i) {
        if (cartesVisibles[i]) {
            CarteItem* item = new CarteItem(cartesVisibles[i].get(), this);
            item->setScale(1.25);
            item->setPos(startX + i * stepX, startY);
            connect(item, &CarteItem::carteCliquee, this, &VuePlateauCentral::carteCentraleCliquee);
            vuesCartes.push_back(item);
        }
    }
    
    // On met a jour l'affichage global si besoin
    update();
}

QRectF VuePlateauCentral::boundingRect() const {
    if (background.isNull()) return QRectF();
    return background.rect();
}

void VuePlateauCentral::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    
    if (!background.isNull()) {
        painter->drawPixmap(0, 0, background);
    }
}

void VuePlateauCentral::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        // Mode calibration : on affiche les coordonnees du clic
        std::cout << "Clic sur PlateauCentral -> X: " << event->pos().x() << ", Y: " << event->pos().y() << std::endl;
        
        // On n'accepte pas forcement l'evenement si on veut que les clics se propagent 
        // aux VueEmplacement en dessous s'il y en a
        QGraphicsObject::mousePressEvent(event);
    } else {
        QGraphicsObject::mousePressEvent(event);
    }
}

}
}
