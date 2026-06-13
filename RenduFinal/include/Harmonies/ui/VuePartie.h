#pragma once

#include <QGraphicsObject>
#include <vector>
#include "Harmonies/Partie.h"
#include "Harmonies/ui/VuePlateauCentral.h"
#include "Harmonies/ui/VueEspaceJoueur.h"

namespace Harmonies {
namespace UI {

class VuePartie : public QGraphicsObject {
    Q_OBJECT
public:
    explicit VuePartie(Harmonies::Partie* partieModele, QGraphicsItem* parent = nullptr);
    ~VuePartie();

    void setModele(Harmonies::Partie* partieModele);
    void mettreAJour();

    // Paramètres d'agencement modifiables via la fonction de test
    void setPlateauCentralOffset(double yOffset);
    void setPlateauCentralScale(double scale);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

signals:
    void casePlateauJoueurCliquee(Harmonies::Joueur* joueur, Harmonies::Coordonnee coord);
    void carteJoueurCliquee(Harmonies::Joueur* joueur, Harmonies::Carte* carte);
    void emplacementPlateauCentralClique(size_t index);
    void carteCentraleCliquee(Harmonies::Carte* carte);
    void jetonMainClique(Harmonies::Joueur* joueur, int index);
    void choixEspritClique(Harmonies::Joueur* joueur, int index);
    void jetonTricheClique(Harmonies::CouleurJeton couleur);

private:
    Harmonies::Partie* partie;
    
    VuePlateauCentral* vuePlateauCentral;
    std::vector<VueEspaceJoueur*> vuesJoueurs;
    
    double espacementJoueursX;
    double plateauCentralOffsetY;
    double plateauCentralScale;

    void nettoyerVues();
    void initialiserVues();
    void appliquerLayout();
};

}
}
