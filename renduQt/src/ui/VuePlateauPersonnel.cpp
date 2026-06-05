#include "Harmonies/ui/VuePlateauPersonnel.h"
#include "Harmonies/ui/CaseItem.h"
#include "Harmonies/ui/JetonItem.h"
#include "Harmonies/ui/CubeItem.h"
#include <QGraphicsTextItem>
#include <QPainter>
#include <cmath>

namespace Harmonies {
namespace UI {

VuePlateauPersonnel::VuePlateauPersonnel(Harmonies::PlateauPersonnel* modele, QGraphicsItem* parent)
    : QGraphicsObject(parent), plateau(nullptr)
{
    if (modele) {
        setModele(modele);
    }
}

void VuePlateauPersonnel::setModele(Harmonies::PlateauPersonnel* modele) {
    supprimerGrille();
    plateau = modele;
    
    if (!plateau) return;
    
    char face = plateau->getFacePlateau();
    auto& ressources = RessourcesUI::getInstance();
    
    // Chargement des ressources depuis gestionnaire pour eviter redondance
    // et application des offset pour alignement des hexagones cliquables parfaite
    if (face == 'A' || face == 'a') {
        background = ressources.getPlateauFaceA();
        rayon = 106.0;
        offsetX = 724.0;
        offsetY = 555.0;
    } else {
        background = ressources.getPlateauFaceB();
        rayon = 107.0;
        offsetX = 725.0;
        offsetY = 559.0;
    }
    
    // On indique à Qt que notre taille a potentiellement changé avec
    // l'intégration du plateauPersonnel dans la vue du joueur puis de la partie
    prepareGeometryChange();
    
    dessinerGrille();
    mettreAJour();
}

void VuePlateauPersonnel::mettreAJour() {
    if (!plateau) return;
    
    for (const auto& paire : plateau->getGrille()) {
        const Harmonies::Coordonnee& coord = paire.first;
        const Harmonies::Case& caseJeu = paire.second;
        
        if (cases.count(coord)) {
            cases[coord]->mettreAJourContenu(caseJeu);
        }
    }
}

void VuePlateauPersonnel::setDebugVisuals(bool active) {
    for (auto& paire : cases) {
        paire.second->setDebugVisuals(active);
    }
}

void VuePlateauPersonnel::supprimerGrille() {
    // Supprime tous les enfants actuels (hexagones et textes)
    for (QGraphicsItem* item : childItems()) {
        delete item;
    }
    cases.clear();
}

QRectF VuePlateauPersonnel::boundingRect() const {
    // La taille globale de l'objet est la taille de l'image de fond
    if (background.isNull()) return QRectF();
    return background.rect();
}

void VuePlateauPersonnel::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    
    if (!background.isNull()) {
        // Affiche l'image du plateau
        painter->drawPixmap(0, 0, background);
    }
}

void VuePlateauPersonnel::dessinerGrille() {
    if (!plateau) return;
    
    for (const auto& paire : plateau->getGrille()) {
        const Harmonies::Coordonnee& coord = paire.first;
        const Harmonies::Case& caseJeu = paire.second;
        
        // Formule mathématique pour positionner la case
        // Offsets permettent de centrer sur l'image du plateau

        // rayon * 3/2 * coord.x = rayon * 1.5 * coord.x car le décalage sur x entre les centres des hexagones
        // est de rayon * 1.5 * coord.x sur un axe x horizontal de gauche à droite
        double px = offsetX + rayon * 3.0 / 2.0 * coord.x;

        // rayon * std::sqrt(3.0) / 2.0 car c'est le décalage sur y entre les centres des hexagones
        // * (coord.x - 2.0 * coord.y) car on utilise les coordonnées axiales et l'axe y est sur la droite
        // x - 2y (pour un repère orthonormé 2d)
        double py = offsetY + rayon * std::sqrt(3.0) / 2.0 * (coord.x - 2.0 * coord.y);
        
        // Création de l'hexagone cliquable
        CaseItem* hex = new CaseItem(coord, rayon, px, py, this);
        connect(hex, &CaseItem::caseCliquee, this, &VuePlateauPersonnel::casePlateauCliquee);
        
        cases[coord] = hex;
    }
}

}
}
