#include "Harmonies/ui/VuePartie.h"
#include <QPainter>

namespace Harmonies {
namespace UI {

VuePartie::VuePartie(Harmonies::Partie* partieModele, QGraphicsItem* parent)
    : QGraphicsObject(parent), partie(nullptr), vuePlateauCentral(nullptr), 
      espacementJoueursX(2000.0), plateauCentralOffsetY(-1650.0), plateauCentralScale(0.56)
{
    if (partieModele) {
        setModele(partieModele);
    }
}

VuePartie::~VuePartie() {
    nettoyerVues();
}

void VuePartie::setModele(Harmonies::Partie* partieModele) {
    partie = partieModele;
    initialiserVues();
}

void VuePartie::nettoyerVues() {
    if (vuePlateauCentral) {
        delete vuePlateauCentral;
        vuePlateauCentral = nullptr;
    }
    for (VueEspaceJoueur* v : vuesJoueurs) {
        delete v;
    }
    vuesJoueurs.clear();
}

void VuePartie::initialiserVues() {
    nettoyerVues();
    if (!partie) return;

    if (partie) {
        vuePlateauCentral = new VuePlateauCentral(&partie->getPlateauCentral(), this);
        connect(vuePlateauCentral, &VuePlateauCentral::emplacementClique, this, &VuePartie::emplacementPlateauCentralClique);
        connect(vuePlateauCentral, &VuePlateauCentral::carteCentraleCliquee, this, &VuePartie::carteCentraleCliquee);
        
        for (const Harmonies::Joueur& j : partie->getJoueurs()) {
            // Const_cast necessaire car VueEspaceJoueur prend un pointeur non-const 
            // pour permettre les interactions futures
            VueEspaceJoueur* vueEspace = new VueEspaceJoueur(const_cast<Harmonies::Joueur*>(&j), this);
            
            connect(vueEspace, &VueEspaceJoueur::casePlateauJoueurCliquee, this, &VuePartie::casePlateauJoueurCliquee);
            connect(vueEspace, &VueEspaceJoueur::carteJoueurCliquee, this, &VuePartie::carteJoueurCliquee);
            connect(vueEspace, &VueEspaceJoueur::jetonMainClique, this, &VuePartie::jetonMainClique);
            connect(vueEspace, &VueEspaceJoueur::choixEspritClique, this, [this](Harmonies::Joueur* joueur, int index) {
                emit choixEspritClique(joueur, index);
            });
            connect(vueEspace, &VueEspaceJoueur::jetonTricheClique, this, [this](Harmonies::CouleurJeton couleur) {
                emit jetonTricheClique(couleur);
            });

            vuesJoueurs.push_back(vueEspace);
        }
        
        appliquerLayout();
    }
}

void VuePartie::mettreAJour() {
    if (vuePlateauCentral) {
        vuePlateauCentral->mettreAJour();
    }
    for (VueEspaceJoueur* v : vuesJoueurs) {
        v->mettreAJour();
    }
    appliquerLayout();
}

void VuePartie::setPlateauCentralOffset(double yOffset) {
    plateauCentralOffsetY = yOffset;
    appliquerLayout();
}

void VuePartie::setPlateauCentralScale(double scale) {
    plateauCentralScale = scale;
    appliquerLayout();
}

void VuePartie::appliquerLayout() {
    if (vuesJoueurs.empty()) return;

    // 1. Positionner les joueurs horizontalement
    for (size_t i = 0; i < vuesJoueurs.size(); ++i) {
        vuesJoueurs[i]->setPos(i * espacementJoueursX, 0);
    }

    // 2. Centrer le plateau central par rapport aux joueurs
    // Le centre des joueurs est la moyenne des X
    double maxX = (vuesJoueurs.size() - 1) * espacementJoueursX;
    
    // La largeur du plateau central avec ses cartes (estimée)
    // L'image fait environ 1500 de large, + les cartes à droite (~1600 + 4*825 = ~4900). 
    // Au total disons 5500 de largeur non scalée.
    double largeurVirtuellePlateau = 5500.0;
    
    double centreJoueursX = maxX / 2.0;
    
    if (vuePlateauCentral) {
        vuePlateauCentral->setScale(plateauCentralScale);
        // On veut que le centre du plateau central tombe sur centreJoueursX
        double posPlateauX = centreJoueursX - ((largeurVirtuellePlateau * plateauCentralScale) / 2.0);
        vuePlateauCentral->setPos(posPlateauX, plateauCentralOffsetY);
    }
}

QRectF VuePartie::boundingRect() const {
    return childrenBoundingRect();
}

void VuePartie::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(painter);
    Q_UNUSED(option);
    Q_UNUSED(widget);
    // Tout est dessiné par les enfants
}

}
}
