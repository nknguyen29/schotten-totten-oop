#ifndef BOUTON_H
#define BOUTON_H

#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QObject>

namespace SchottenTotten
{
class Bouton : public QObject, public QGraphicsRectItem
{
    Q_OBJECT
    private:
        QGraphicsTextItem* texte;
    public:
        Bouton(QString nom, QGraphicsItem* parent=nullptr);
        ~Bouton() {delete texte;}

        void mousePressEvent(QGraphicsSceneMouseEvent *event);
        void hoverEnterEvent(QGraphicsSceneHoverEvent *event);
        void hoverLeaveEvent(QGraphicsSceneHoverEvent* event);
    signals:
        void clicked();
    };
}

#endif // BOUTON_H
