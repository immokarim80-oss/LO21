#include "Harmonies/ui/RessourcesUI.h"
#include <QDebug>
#include <QPainter>
#include <QPainterPath>

namespace Harmonies {
namespace UI {

RessourcesUI* RessourcesUI::instance = nullptr;

RessourcesUI& RessourcesUI::getInstance() {
    if (instance == nullptr) {
        instance = new RessourcesUI();
    }
    return *instance;
}

void RessourcesUI::libererInstance() {
    if (instance != nullptr) {
        delete instance;
        instance = nullptr;
    }
}

RessourcesUI::RessourcesUI() {
    if (!spriteSheetJetons.load(":/assets/images/Jetons.png")) {
        qWarning() << "Erreur: Impossible de charger Jetons.png !";
    } else {
        decouperJetons();
    }
    
    if (!spriteSheetCubes.load(":/assets/images/cubes.png")) {
        qWarning() << "Erreur: Impossible de charger cubes.png !";
    } else {
        decouperCubes();
    }
    
    if (!spriteSheetCartes.load(":/assets/images/cartes.png")) {
        qWarning() << "Erreur: Impossible de charger cartes.png !";
    }

    // Initialisation des stylos et pinceaux de la charte graphique
    styloBordureBlanche = QPen(Qt::white, 2);
    pinceauBlancTransparent = QBrush(QColor(255, 255, 255, 40));
    pinceauJauneSurvol = QBrush(QColor(255, 255, 0, 100));
    pinceauVertClick = QBrush(QColor(0, 255, 0, 150));
}

const QPixmap& RessourcesUI::getPlateauFaceA() {
    if (plateauFaceA.isNull()) {
        plateauFaceA.load(":/assets/images/plateauPersonnelFaceA.png");
    }
    return plateauFaceA;
}

const QPixmap& RessourcesUI::getPlateauFaceB() {
    if (plateauFaceB.isNull()) {
        plateauFaceB.load(":/assets/images/plateauPersonnelFaceB.png");
    }
    return plateauFaceB;
}

void RessourcesUI::decouperJetons() {
    // Calcul dynamique de la taille (1 colonne, 6 lignes)
    int largeur = spriteSheetJetons.width();
    int hauteur = spriteSheetJetons.height() / 6;
    
    // L'enum CouleurJeton a été correspond exactement
    // à l'ordre des sprites (BLEU=0, MARRON=1, etc.)
    for (int i = 0; i < 6; ++i) {
        QRect zone(0, i * hauteur, largeur, hauteur);
        CouleurJeton couleur = static_cast<CouleurJeton>(i);
        jetonsCache[couleur] = spriteSheetJetons.copy(zone);
    }
}

QPixmap RessourcesUI::getJetonPixmap(CouleurJeton couleur) {
    if (jetonsCache.contains(couleur)) {
        return jetonsCache[couleur];
    }
    return QPixmap();
}

void RessourcesUI::decouperCubes() {
    // Calcul dynamique de la taille (1 colonne, 2 lignes)
    int largeur = spriteSheetCubes.width();
    int hauteur = spriteSheetCubes.height() / 2;
    
    // Ordre ESPRIT (Haut), ANIMAL (Bas)
    TypeCube ordre[] = {
        TypeCube::ESPRIT,
        TypeCube::ANIMAL
    };
    
    for (int i = 0; i < 2; ++i) {
        QRect zone(0, i * hauteur, largeur, hauteur);
        cubesCache[ordre[i]] = spriteSheetCubes.copy(zone);
    }
}

QPixmap RessourcesUI::getCubePixmap(TypeCube type) {
    if (cubesCache.contains(type)) {
        return cubesCache[type];
    }
    return QPixmap();
}

QPixmap RessourcesUI::getCartePixmap(int idCarte) {
    if (cartesCache.contains(idCarte)) {
        return cartesCache[idCarte];
    }
    // Image tableau de cartes de 10 par 5
    // Les ids des cartes on étés choisis en fonction de leur place dans le tableau
    // Les ids sont croissants de gauche a droite et de haut en bas
    int largeur_carte = spriteSheetCartes.width() / 10;
    int hauteur_carte = spriteSheetCartes.height() / 5;
    
    // Les IDs commencent à 1, donc on soustrait 1 pour l'index base 0
    int index = idCarte - 1;
    if (index < 0) index = 0; // sécurité

    int x = (index % 10) * largeur_carte;
    int y = (index / 10) * hauteur_carte;
    
    // On extrait la carte avec sa position en fonction de l'id
    QRect zone(x, y, largeur_carte, hauteur_carte);
    QPixmap cartePix = spriteSheetCartes.copy(zone);

    // Arrondir les bords de la carte
    QPixmap carteArrondie(cartePix.size());
    carteArrondie.fill(Qt::transparent);

    QPainter painter(&carteArrondie);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    QPainterPath path;
    int rayon = 30; // Rayon de l'arrondi (à ajuster si besoin)
    path.addRoundedRect(carteArrondie.rect(), rayon, rayon);

    painter.setClipPath(path);
    painter.drawPixmap(0, 0, cartePix);
    painter.end();

    cartesCache[idCarte] = carteArrondie;
    return carteArrondie;
}

}
}
