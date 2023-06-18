#ifndef VUE_CARTE_H
#define VUE_CARTE_H

#include "carte.h"
#include <QWidget>
#include <QGraphicsItem>
#include <QPainter>
#include <QStyleOptionGraphicsItem>

namespace SchottenTotten
{
    class VueCarte : public QGraphicsRectItem
    {
    private:
        Carte* carte{nullptr};
        bool affichageTexte{false};
        QRectF dimension;
    public:
        VueCarte(QRectF dim, Carte* c=nullptr, QGraphicsItem* parent=nullptr);
        ~VueCarte() {}

        // changer la carte
        void setCarte(Carte* c);

        void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget=nullptr) override;

        // afficher la carte
        void afficher();

        void cacher();

        void enleverCarte()
        {
            carte = nullptr;
        }

        QRectF boundingRect() const override;
    };
}

#endif

