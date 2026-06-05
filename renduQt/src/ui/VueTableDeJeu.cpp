#include "Harmonies/ui/VueTableDeJeu.h"
#include <QWheelEvent>
#include <QScrollBar>
#include <QNativeGestureEvent>

namespace Harmonies {
namespace UI {

VueTableDeJeu::VueTableDeJeu(QWidget* parent)
    : QGraphicsView(parent), scene(new QGraphicsScene(this))
{
    setScene(scene);
    
    // Paramètres d'affichage pour une vue de haute qualite
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    
    // On désactive le ScrollHandDrag natif (qui utilise le clic gauche)
    // car on va l'implémenter nous-même sur le clic droit.
    setDragMode(QGraphicsView::NoDrag); 
    
    // Pour que le zoom se fasse vers la souris
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    
    // La table de jeu est virtuellement infinie
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    // Fond de table avec texture
    QPixmap textureTable(":/assets/images/background.jpg");
    setBackgroundBrush(QBrush(textureTable));
}

void VueTableDeJeu::showEvent(QShowEvent *event) {
    QGraphicsView::showEvent(event);
    if (scene) {
        // On calcule la taille des éléments de la scène
        QRectF itemsRect = scene->itemsBoundingRect();
        
        // On ajoute une grande marge (4000 pixels) pour permettre au joueur
        // de glisser (pan) la caméra librement autour de la table de jeu
        double margin = 2000.0;
        scene->setSceneRect(itemsRect.adjusted(-margin, -margin, margin, margin));
        
        // On recentre la vue initialement
        if (!itemsRect.isNull()) {
            fitInView(itemsRect.adjusted(0,0,0,0), Qt::KeepAspectRatio);
        }
    }
}

bool VueTableDeJeu::viewportEvent(QEvent *event) {
    if (event->type() == QEvent::NativeGesture) {
        QNativeGestureEvent *gestureEvent = static_cast<QNativeGestureEvent *>(event);
        if (gestureEvent->gestureType() == Qt::ZoomNativeGesture) {
            double scaleFactor = 1.0 + gestureEvent->value();
            double currentScale = transform().m11();
            
            double newScale = currentScale * scaleFactor;
            if (newScale >= 0.15 && newScale <= 2.0) {
                scale(scaleFactor, scaleFactor);
            } else if (newScale < 0.15) {
                scale(0.15 / currentScale, 0.15 / currentScale);
            } else if (newScale > 2.0) {
                scale(2.0 / currentScale, 2.0 / currentScale);
            }
            return true;
        }
    }
    return QGraphicsView::viewportEvent(event);
}

void VueTableDeJeu::wheelEvent(QWheelEvent *event) {
    if (event->modifiers() & Qt::ControlModifier) {
        // Zoom avec Ctrl + molette (ou touchpad simulant Ctrl sur macOS)
        const double scaleFactor = 1.15; // +15% / -15%
        double currentScale = transform().m11();
        
        if (event->angleDelta().y() > 0) {
            if (currentScale < 2.0) {
                scale(scaleFactor, scaleFactor);
            }
        } else {
            if (currentScale > 0.15) {
                scale(1.0 / scaleFactor, 1.0 / scaleFactor);
            }
        }
        event->accept();
    } else {
        // Défilement libre (pan) avec la molette ou 2 doigts sur le touchpad
        QGraphicsView::wheelEvent(event);
    }
}

void VueTableDeJeu::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::RightButton || event->button() == Qt::MiddleButton) {
        isPanning = true;
        panStartX = event->position().x();
        panStartY = event->position().y();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

void VueTableDeJeu::mouseMoveEvent(QMouseEvent *event) {
    if (isPanning) {
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - (event->position().x() - panStartX));
        verticalScrollBar()->setValue(verticalScrollBar()->value() - (event->position().y() - panStartY));
        panStartX = event->position().x();
        panStartY = event->position().y();
        event->accept();
        return;
    }
    QGraphicsView::mouseMoveEvent(event);
}

void VueTableDeJeu::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::RightButton || event->button() == Qt::MiddleButton) {
        isPanning = false;
        setCursor(Qt::ArrowCursor);
        event->accept();
        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}

}
}
