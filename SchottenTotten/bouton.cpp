#include "bouton.h"
#include <QBrush>

namespace SchottenTotten
{
Bouton::Bouton(QString nom, QGraphicsItem* parent) : QGraphicsRectItem{parent}
    {
        setRect(0,0,200,50);

        QBrush brush;
        brush.setStyle(Qt::SolidPattern);
        brush.setColor(Qt::darkCyan);
        setBrush(brush);

        texte = new QGraphicsTextItem(nom, this);
        int xPos = rect().width()/2 - texte->boundingRect().width()/2;
        int yPos = rect().height()/2 - texte->boundingRect().height()/2;
        texte->setPos(xPos, yPos);

        setAcceptHoverEvents(true);
    }

    void Bouton::mousePressEvent(QGraphicsSceneMouseEvent *event)
    {
        emit clicked();
    }

    void Bouton::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
    {
        QBrush brush;
        brush.setStyle(Qt::SolidPattern);
        brush.setColor(Qt::cyan);
        setBrush(brush);
    }

    void Bouton::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
    {
        QBrush brush;
        brush.setStyle(Qt::SolidPattern);
        brush.setColor(Qt::darkCyan);
        setBrush(brush);
    }


}
