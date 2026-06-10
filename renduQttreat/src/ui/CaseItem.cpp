#include "Harmonies/ui/CaseItem.h"
#include "Harmonies/ui/RessourcesUI.h"
#include "Harmonies/ui/JetonItem.h"
#include "Harmonies/ui/CubeItem.h"
#include <QPolygonF>
#include <QDebug>
#include <cmath>
#include <QCursor>

namespace Harmonies {
namespace UI {

CaseItem::CaseItem(const Coordonnee& c, double rayon, double px, double py, QGraphicsItem* parent)
    : QGraphicsPolygonItem(parent), coord(c)
{
    // Création polygone vide (liste de points décimaux) qui va stocker nos 6 sommets
    QPolygonF hexagone;

    // Calcul de la position des 6 sommets de l'hexagone (de i = 0 à i = 5)
    for (int i = 0; i < 6; ++i) {
        // Un hexagone régulier divise les 360° d'un cercle en 6 angles de 60°.
        // Ici, le premier sommet (i = 0) sera à 0° (à droite), ce qui génère
        // un hexagone à bord supérieur plat ("Flat-Topped").
        double angle_deg = 60.0 * i;
        
        // Conversion des degrés en radians (Degrés * PI / 180) pour les fonctions trigonométriques
        double angle_rad = M_PI / 180.0 * angle_deg;
        
        // Formule mathématique pour projeter un angle et un rayon en coordonnées (X, Y) :
        // X = Rayon * Cosinus(Angle)
        // Y = Rayon * Sinus(Angle)
        // << ajoute ce nouveau point (QPointF) à la liste de sommets
        hexagone << QPointF(rayon * std::cos(angle_rad), rayon * std::sin(angle_rad));
    }

    // Validation du composant graphique avec ce polygone à 6 côtés
    setPolygon(hexagone);

    // Placement dans la fenetre parente aux positions suivantes
    setPos(px, py);

    // Permet d'accepter les événements de survol (hover)
    setAcceptHoverEvents(true);

    // Récupération de la charte graphique centrale
    auto& res = RessourcesUI::getInstance();
    hoverBrush = res.getPinceauBlancTransparent();

    // Par défaut, la case est configurée en mode normal (jeu classique, grille invisible)
    setDebugVisuals(false);
}

void CaseItem::setDebugVisuals(bool active) {
    auto& res = RessourcesUI::getInstance();

    if (active) {
        // Mode debug : grille blanche visible et fond blanc translucide
        defaultPen = res.getStyloBordureBlanche();
        defaultBrush = res.getPinceauBlancTransparent();
        hoverBrush = res.getPinceauJauneSurvol();
        clickBrush = res.getPinceauVertClick();
        
        if (!debugText) {
            debugText = new QGraphicsTextItem(QString("%1, %2").arg(coord.x).arg(coord.y), this);
            QFont f = debugText->font();
            f.setBold(true);
            f.setPointSize(12);
            debugText->setFont(f);
            debugText->setDefaultTextColor(Qt::white);
            QRectF textRect = debugText->boundingRect();
            debugText->setPos(-textRect.width() / 2, -textRect.height() / 2);
            debugText->setAcceptedMouseButtons(Qt::NoButton);
            debugText->setZValue(100);
        }
        debugText->setVisible(true);
    } else {
        // Mode normal : bordures invisibles et fond transparent
        defaultPen = QPen(Qt::NoPen);
        defaultBrush = QBrush(Qt::transparent);
        clickBrush = QBrush(Qt::transparent);
        hoverBrush = res.getPinceauBlancTransparent();
        if (debugText) debugText->setVisible(false);
    }

    setPen(defaultPen);
    setBrush(defaultBrush);
}

void CaseItem::hoverEnterEvent(QGraphicsSceneHoverEvent *event) {
    setBrush(hoverBrush);
    setCursor(Qt::PointingHandCursor);
    QGraphicsPolygonItem::hoverEnterEvent(event);
}

void CaseItem::hoverLeaveEvent(QGraphicsSceneHoverEvent *event) {
    setBrush(defaultBrush);
    setCursor(Qt::ArrowCursor);
    QGraphicsPolygonItem::hoverLeaveEvent(event);
}

void CaseItem::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    setBrush(clickBrush);
    qDebug() << "Clic sur la case : (" << coord.x << "," << coord.y << ")";
    
    emit caseCliquee(coord);
    
    QGraphicsPolygonItem::mousePressEvent(event);
}

void CaseItem::mettreAJourContenu(const Harmonies::Case& caseJeu) {
    // Nettoyer les enfants actuels (jetons et cubes)
    for (QGraphicsItem* item : childItems()) {
        if (item != debugText) {
            delete item;
        }
    }

    // Recréer les jetons
    const auto& jetons = caseJeu.getJetons();
    for (size_t i = 0; i < jetons.size(); ++i) {
        JetonItem* jeton = new JetonItem(jetons[i].getCouleur(), this, 130);

        jeton->setPos(0, -20.0 * i); // Ajustement de la hauteur pour correspondre à la taille réduite
        jeton->setZValue(i);
    }
    
    // Recréer le cube s'il y en a un
    const Harmonies::Cube* occupant = caseJeu.getOccupant();
    if (occupant != nullptr) {
        CubeItem* cube = new CubeItem(occupant->getType(), this);
        cube->setPos(0, -25.0 * jetons.size());
        cube->setZValue(jetons.size() + 1);
    }
}

}
}
