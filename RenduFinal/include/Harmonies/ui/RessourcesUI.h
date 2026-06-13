#pragma once
#include <QPixmap>
#include <QHash>
#include <QPen>
#include <QBrush>
#include "Harmonies/Enums.h"

namespace Harmonies {
namespace UI {

class RessourcesUI {
private:
    static RessourcesUI* instance;

    QPixmap plateauFaceA;
    QPixmap plateauFaceB;
    
    QPixmap spriteSheetJetons;
    QHash<CouleurJeton, QPixmap> jetonsCache;
    
    QPixmap spriteSheetCubes;
    QHash<TypeCube, QPixmap> cubesCache;
    
    QPixmap spriteSheetCartes;
    QHash<int, QPixmap> cartesCache;
    
    // Stylos et Pinceaux partagés
    QPen styloBordureBlanche;
    QBrush pinceauBlancTransparent;
    QBrush pinceauJauneSurvol;
    QBrush pinceauVertClick;
    
    RessourcesUI();
    ~RessourcesUI() = default;
    
    void decouperJetons();
    void decouperCubes();

public:
    // Suppression de la copie et de l'affectation
    RessourcesUI(const RessourcesUI&) = delete;
    RessourcesUI& operator=(const RessourcesUI&) = delete;

    static RessourcesUI& getInstance();
    static void libererInstance();

    QPixmap getJetonPixmap(CouleurJeton couleur);
    QPixmap getCubePixmap(TypeCube type);
    QPixmap getCartePixmap(int idCarte);

    // Accesseurs pour la charte graphique centrale
    const QPen& getStyloBordureBlanche() const { return styloBordureBlanche; }
    const QBrush& getPinceauBlancTransparent() const { return pinceauBlancTransparent; }
    const QBrush& getPinceauJauneSurvol() const { return pinceauJauneSurvol; }
    const QBrush& getPinceauVertClick() const { return pinceauVertClick; }

    const QPixmap& getPlateauFaceA();
    const QPixmap& getPlateauFaceB();
};

}
}
