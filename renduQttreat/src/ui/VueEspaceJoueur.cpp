#include "Harmonies/ui/VueEspaceJoueur.h"
#include <QFont>

// Mettre à 0 pour désactiver le mode triche dans l'interface
#define ENABLE_CHEAT_MODE 0


namespace Harmonies {
namespace UI {

VueEspaceJoueur::VueEspaceJoueur(Joueur* j, QGraphicsItem* parent)
    : QGraphicsObject(parent), joueurModele(j)
{
    texteInfos = new QGraphicsTextItem(this);
    // On mettra la position exacte dans mettreAJour() pour pouvoir le centrer
    texteInfos->setDefaultTextColor(QColor("#5c4033")); // Marron foncé
    QFont font = texteInfos->font();
    font.setBold(true);
    texteInfos->setFont(font);
    
    // Le plateau personnel du joueur
    vuePlateau = new VuePlateauPersonnel(&joueurModele->getPlateauModifiable(), this);
    vuePlateau->setPos(0, 0);
    
    connect(vuePlateau, &VuePlateauPersonnel::casePlateauCliquee, this, [this](Harmonies::Coordonnee coord) {
        emit casePlateauJoueurCliquee(joueurModele, coord);
    });

    mettreAJour();
}

QRectF VueEspaceJoueur::boundingRect() const {
    return childrenBoundingRect();
}

void VueEspaceJoueur::paint(QPainter* /*painter*/, const QStyleOptionGraphicsItem* /*option*/, QWidget* /*widget*/) {
    // Tout le rendu est délégué aux enfants (Plateau, Cartes, Textes)
}

void VueEspaceJoueur::mettreAJour() {
    if (!joueurModele) return;

    vuePlateau->mettreAJour();

    // Mise à jour des informations
    texteInfos->setPlainText(QString::fromStdString(joueurModele->getNom() + " - Score: " + std::to_string(joueurModele->getScore())));
    
    double textScale = 4.0;
    double textY = 1175.0;
    texteInfos->setScale(textScale);
    
    // Centrage dynamique par rapport à la largeur du plateau personnel
    double plateauWidth = vuePlateau->boundingRect().width();
    double textWidth = texteInfos->boundingRect().width() * textScale;
    double textX = (plateauWidth - textWidth) / 2.0;
    
    texteInfos->setPos(textX, textY);

    // Nettoyage des anciennes cartes et jetons
    for (auto* c : vuesCartes) {
        c->hide();
        c->deleteLater();
    }
    vuesCartes.clear();
    
    for (auto* j : vuesJetonsMain) {
        j->hide();
        j->deleteLater();
    }
    vuesJetonsMain.clear();
    
    for (auto* ce : vuesChoixEsprit) {
        ce->hide();
        ce->deleteLater();
    }
    vuesChoixEsprit.clear();

    for (auto* ct : vuesCartesTerminees) {
        ct->hide();
        ct->deleteLater();
    }
    vuesCartesTerminees.clear();

    for (auto* jt : vuesJetonsTriche) {
        jt->hide();
        jt->deleteLater();
    }
    vuesJetonsTriche.clear();

    // On rassemble toutes les cartes du joueur (Animaux + Esprit)
    std::vector<Carte*> toutesLesCartes;
    if (joueurModele->getCarteEsprit() && joueurModele->getCarteEsprit()->peutPlacerCube()) {
        toutesLesCartes.push_back(joueurModele->getCarteEspritModifiable());
    }
    for (const auto& c : joueurModele->getCartesAnimalActives()) {
        toutesLesCartes.push_back(c.get());
    }
    // Décalages validés par l'utilisateur
    double startX = -165;
    double startY = -750;
    double stepX = 450;
    double scale = 0.7;

    for (size_t i = 0; i < toutesLesCartes.size(); ++i) {
        CarteItem* item = new CarteItem(toutesLesCartes[i], this);
        item->setScale(scale);
        item->setPos(startX + i * stepX, startY);
        item->updateVisuals();
        
        connect(item, &CarteItem::carteCliquee, this, [this](Harmonies::Carte* carte) {
            emit carteJoueurCliquee(joueurModele, carte);
        });
        
        vuesCartes.push_back(item);
    }

    // Affichage des jetons en main
    const auto& jetons = joueurModele->getJetonsAPlacer();
    double jStartX = -150;
    double jStartY = 350;
    double jStepY = 150;
    double jScale = 0.5;

    for (size_t i = 0; i < jetons.size(); ++i) {
        JetonItem* item = new JetonItem(jetons[i].getCouleur(), this, 262, i);
        item->setScale(jScale);
        item->setPos(jStartX, jStartY + i * jStepY);
        
        connect(item, &JetonItem::jetonClique, this, [this](int index) {
            emit jetonMainClique(joueurModele, index);
        });
        
        vuesJetonsMain.push_back(item);
    }

    // Affichage du choix des cartes Esprit
    const auto& choixEsprits = joueurModele->getChoixEspritsInitiaux();
    double eStartX = 285;
    double eStartY = -750;
    double eStepX = 450;
    double eScale = 0.7;

    for (size_t i = 0; i < choixEsprits.size(); ++i) {
        CarteItem* item = new CarteItem(choixEsprits[i].get(), this);
        item->setScale(eScale);
        item->setPos(eStartX + i * eStepX, eStartY);
        item->updateVisuals();
        
        connect(item, &CarteItem::carteCliquee, this, [this, i](Harmonies::Carte* /*carte*/) {
            emit choixEspritClique(joueurModele, i);
        });
        
        vuesChoixEsprit.push_back(item);
    }

    // Affichage des cartes terminées (grisées) sous le plateau
    std::vector<Carte*> cartesTerminees;
    if (joueurModele->getCarteEsprit() && !joueurModele->getCarteEsprit()->peutPlacerCube()) {
        cartesTerminees.push_back(joueurModele->getCarteEspritModifiable());
    }
    for (const auto& c : joueurModele->getCartesAnimalSauvegardees()) {
        cartesTerminees.push_back(c.get());
    }

    double termStartY = 1300;
    double termStepX = 450;
    double termStepY = 750;
    double termScale = 0.7; // Demandé par l'utilisateur (même scale que les autres)

    // Organisation par groupes de 4 (géré par le maxCols et les divisions i/maxCols, i%maxCols plus bas)
    int maxCols = 4;
    double termStartX = -165; // Même point de départ X que les cartes actives

    for (size_t i = 0; i < cartesTerminees.size(); ++i) {
        CarteItem* item = new CarteItem(cartesTerminees[i], this, true); // grisee = true
        item->setScale(termScale);
        double x = termStartX + (i % maxCols) * termStepX;
        double y = termStartY + (i / maxCols) * termStepY;
        item->setPos(x, y);
        item->updateVisuals(); 
        
        vuesCartesTerminees.push_back(item);
    }

#if ENABLE_CHEAT_MODE
    // Affichage des jetons de triche (6 couleurs) à gauche du plateau personnel
    double tStartX = -300;
    double tStartY = 100;
    double tStepY = 150;
    double tScale = 0.5;

    std::vector<Harmonies::CouleurJeton> couleurs = {
        Harmonies::CouleurJeton::BLEU, Harmonies::CouleurJeton::MARRON,
        Harmonies::CouleurJeton::VERT, Harmonies::CouleurJeton::GRIS,
        Harmonies::CouleurJeton::ROUGE, Harmonies::CouleurJeton::JAUNE
    };

    for (size_t i = 0; i < couleurs.size(); ++i) {
        JetonItem* item = new JetonItem(couleurs[i], this, 262, i);
        item->setScale(tScale);
        item->setPos(tStartX, tStartY + i * tStepY);
        
        Harmonies::CouleurJeton coul = couleurs[i];
        connect(item, &JetonItem::jetonClique, this, [this, coul](int /*index*/) {
            emit jetonTricheClique(coul);
        });
        
        vuesJetonsTriche.push_back(item);
    }
#endif
}

}
}
