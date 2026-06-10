#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>

namespace Harmonies {
namespace UI {

class VueTableDeJeu : public QGraphicsView {
    Q_OBJECT
public:
    VueTableDeJeu(QWidget* parent = nullptr);
    
    QGraphicsScene* getScene() { return scene; }

protected:
    void showEvent(QShowEvent *event) override;
    bool viewportEvent(QEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QGraphicsScene* scene;
    
    // Variables pour le drag avec clic droit
    bool isPanning = false;
    int panStartX = 0;
    int panStartY = 0;
};

}
}
