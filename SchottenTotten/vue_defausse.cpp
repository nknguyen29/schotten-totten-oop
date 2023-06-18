#include "vue_defausse.h"
#include <QPainter>

namespace SchottenTotten
{
VueDefausse::VueDefausse(QRectF dim, Defausse* d, QGraphicsItem* parent) : QGraphicsRectItem{ dimension, parent }, defausse{ d }, dimension{dim}
{
    setAcceptedMouseButtons(Qt::LeftButton);
}

VueDefausse::~VueDefausse() {}

QRectF VueDefausse::boundingRect() const
{
    return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
}
void VueDefausse::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->drawRect(boundingRect());

    painter->drawText(boundingRect(), Qt::AlignCenter, "Defausse");
}

}
