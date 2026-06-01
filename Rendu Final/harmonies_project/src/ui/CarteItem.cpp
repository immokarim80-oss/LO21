#include "Harmonies/ui/CarteItem.h"
#include "Harmonies/ui/RessourcesUI.h"
#include "Harmonies/ui/CubeItem.h"
#include <QDebug>
#include <QCursor>

namespace Harmonies {
namespace UI {

CarteItem::CarteItem(Carte* c, QGraphicsItem* parent, bool grisee) 
    : QGraphicsPixmapItem(parent), carte(c), estGrisee(grisee) 
{
    setAcceptHoverEvents(true);
    if (carte) {
        QPixmap pix = RessourcesUI::getInstance().getCartePixmap(carte->getId());
        if (estGrisee) {
            // Conversion manuelle pour préserver la transparence (canal alpha)
            QImage img = pix.toImage().convertToFormat(QImage::Format_ARGB32);
            for (int y = 0; y < img.height(); ++y) {
                QRgb *line = (QRgb *)img.scanLine(y);
                for (int x = 0; x < img.width(); ++x) {
                    QRgb pixel = line[x];
                    int gray = qGray(pixel);
                    // On recrée la couleur grise mais on garde l'alpha (transparence) d'origine
                    line[x] = qRgba(gray, gray, gray, qAlpha(pixel));
                }
            }
            pix = QPixmap::fromImage(img);
        }
        setPixmap(pix);
    }
}

void CarteItem::hoverEnterEvent(QGraphicsSceneHoverEvent *event) {
    setCursor(Qt::PointingHandCursor);
    QGraphicsPixmapItem::hoverEnterEvent(event);
}

void CarteItem::hoverLeaveEvent(QGraphicsSceneHoverEvent *event) {
    setCursor(Qt::ArrowCursor);
    QGraphicsPixmapItem::hoverLeaveEvent(event);
}

void CarteItem::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (carte && !estGrisee) {
        qDebug() << "Clic sur la carte (ID :" << carte->getId() << ")";
        emit carteCliquee(carte);
    }
    QGraphicsPixmapItem::mousePressEvent(event);
}

void CarteItem::updateVisuals() {
    // TODO Logique de perte de cube
    if (!estGrisee) {
        dessinerCubes();
    }
}

void CarteItem::dessinerCubes() {
    for (auto* cube : cubesVisuals) {
        delete cube;
    }
    cubesVisuals.clear();

    if (!carte) return;

    int maxCubes = 0;
    int placesCubes = 0;
    TypeCube typeCube = carte->getTypeCube();

    if (auto* animal = dynamic_cast<CarteAnimal*>(carte)) {
        maxCubes = animal->getCubesMax();
        placesCubes = animal->getCubesPlaces();
    } else if (auto* esprit = dynamic_cast<CarteEsprit*>(carte)) {
        maxCubes = 1;
        placesCubes = esprit->estCubePlace() ? 1 : 0;
    }

    // L'ancien QGraphicsPixmapItem dessinait le coin supérieur gauche à (startX, startY).
    // Le nouveau CubeItem est centré. Il faut donc décaler le point de départ
    // de la moitié de sa taille affichée (largeur: 87, hauteur: ~98).
    double startX = 500 + 43.5;
    double startY = 2 + 49.0;
    double stepX = 0;
    double stepY = 157;

    if (typeCube == TypeCube::ESPRIT) {
        startX = 485 + 43.5;
        startY = 4 + 49.0;
    }

    // cubesPlaces indique le nombre de cubes RETIRÉS de la carte.
    // Donc il reste (maxCubes - placesCubes) cubes sur la carte.
    int cubesRestants = maxCubes - placesCubes;

    for (int i = 0; i < cubesRestants; ++i) {
        // Le cube tout en haut (index 0) est le dernier retiré,
        // donc on le dessine toujours tant qu'il reste au moins 1 cube.
        int indexPos = i;
        
        // On utilise la nouvelle version de CubeItem qui permet de spécifier la largeur
        // La largeur 87 correspond au scale 0.13 de l'image de base (674 px)
        CubeItem* cubeItem = new CubeItem(typeCube, this, 87);
        
        double x = startX + indexPos * stepX;
        double y = startY + indexPos * stepY;
        
        cubeItem->setPos(x, y);
        cubesVisuals.push_back(cubeItem);
    }
}

}
}
