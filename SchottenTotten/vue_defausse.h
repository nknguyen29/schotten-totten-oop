#ifndef VUE_DEFAUSSE_H
#define VUE_DEFAUSSE_H

#include "defausse.h"
#include <QGraphicsItem>
#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>

namespace SchottenTotten
{
class VueDefausse : public QGraphicsRectItem
{
private:
    Defausse* defausse{ nullptr };
    bool cliquable{false};
    QRectF dimension;
public:
    explicit VueDefausse(QRectF dim, Defausse* d, QGraphicsItem* parent = nullptr);
    ~VueDefausse();

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget=nullptr) override;

    void setCliquable(bool valeur)
    {
        cliquable = valeur;
    }
private:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override
    {
        if (cliquable)
        {
            // Handle the mouse press event when clickability is enabled
            // ...
        }
        else
        {
            // Skip the mouse press event when clickability is disabled
            event->ignore();
        }
    }
};
}

#endif


