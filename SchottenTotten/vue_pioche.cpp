#include "vue_pioche.h"
#include <QPainter>

namespace SchottenTotten
{
VuePiocheClan::VuePiocheClan(QRectF dim, PiocheClan* p, QGraphicsItem* parent) : QGraphicsRectItem{ dimension, parent }, pioche{ p }, dimension{dim}
{
    setAcceptedMouseButtons(Qt::LeftButton);
}

QRectF VuePiocheClan::boundingRect() const
{
    return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
}
void VuePiocheClan::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setBrush(Qt::cyan);

    painter->drawRect(boundingRect());

    painter->drawText(boundingRect(), Qt::AlignCenter, QString("Clan\n%1").arg(pioche->getNbCartes()));
}

VuePiocheTactique::VuePiocheTactique(QRectF dim, PiocheTactique* p, QGraphicsItem* parent) : QGraphicsRectItem{ dimension, parent }, pioche{ p }, dimension{dim}
{
    setAcceptedMouseButtons(Qt::LeftButton);
}

QRectF VuePiocheTactique::boundingRect() const
{
    return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
}
void VuePiocheTactique::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->drawRect(boundingRect());

    painter->drawText(boundingRect(), Qt::AlignCenter, QString("Tactique\n%1").arg(pioche->getNbCartes()));
}

}
