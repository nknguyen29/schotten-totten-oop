#ifndef VUE_PIOCHE_H
#define VUE_PIOCHE_H

#include "pioche.h"
#include <QPushButton>
#include <QLabel>
#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>

namespace SchottenTotten
{

class VuePiocheClan : public QGraphicsRectItem
{
private:
    PiocheClan* pioche{ nullptr };
    bool cliquable{false};
    QRectF dimension;
public:
    explicit VuePiocheClan(QRectF dim, PiocheClan* p, QGraphicsItem* parent = nullptr);
    ~VuePiocheClan() {}

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget=nullptr) override;

    void mettreAJour()
    {
        setBrush(Qt::cyan);
    }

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


class VuePiocheTactique : public QGraphicsRectItem
{
private:
    PiocheTactique* pioche{ nullptr };
    bool cliquable{false};
    QRectF dimension;
public:
    explicit VuePiocheTactique(QRectF dim, PiocheTactique* p, QGraphicsItem* parent = nullptr);
    ~VuePiocheTactique() {}

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget=nullptr) override;

    void mettreAJour()
    {
        setBrush(Qt::cyan);
    }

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
