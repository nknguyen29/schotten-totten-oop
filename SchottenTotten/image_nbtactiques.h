#ifndef IMAGE_NBTACTIQUES_H
#define IMAGE_NBTACTIQUES_H

#include <QGraphicsRectItem>

namespace SchottenTotten
{
class ImageNombreTactiques : public QGraphicsRectItem
{
private:
    QRectF dimension;
    QString texte;
public:
    ImageNombreTactiques(QRectF dim, QString t, QGraphicsItem* parent=nullptr)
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
        painter->drawRect(boundingRect());

        painter->drawText(QRectF(boundingRect().x()+5, boundingRect().y() + 10, boundingRect().width(), boundingRect().height()), texte);

    }

    void setTexte(QString t)
    {
        texte = t;
        afficher();
    }
    // afficher le score
    void afficher()
    {
        setBrush(Qt::yellow);
    }

    QRectF boundingRect() const override
    {
        return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
    }
};
}

#endif // IMAGE_NBTACTIQUES_H
