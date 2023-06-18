#ifndef IMAGE_TUILE_H
#define IMAGE_TUILE_H

#include <QGraphicsItem>
#include <QPainter>

namespace SchottenTotten
{
    class ImageTuile : public QGraphicsRectItem
    {
    private:
        QRectF dimension;
        QString texte;
    public:
        ImageTuile(QRectF dim, QString t, QGraphicsItem* parent=nullptr)
            : QGraphicsRectItem(parent)
            , dimension{dim}
            , texte{t}
        {
            afficher();
        }

        void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget=nullptr) override
        {
            Q_UNUSED(option);
            Q_UNUSED(widget);

            painter->setPen(Qt::black);
            painter->setBrush(Qt::green);
            painter->drawRect(boundingRect());

            painter->drawText(QRectF(boundingRect().x()+5, boundingRect().y() + 10, boundingRect().width(), boundingRect().height()), texte);

        }

        void setTexte(QString t)
        {
            texte = t;
            afficher();
        }
        // afficher la tuile
        void afficher()
        {
            setBrush(Qt::green);
        }

        QRectF boundingRect() const override
        {
            return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
        }
    };
}

#endif // IMAGE_TUILE_H
