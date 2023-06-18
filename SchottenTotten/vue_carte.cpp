#include "vue_carte.h"
#include "carte.h"
#include "enums.h"
#include <QPainter>
#include <QDebug>

namespace SchottenTotten
{
    VueCarte::VueCarte(QRectF dim, Carte* c, QGraphicsItem* parent)
    : QGraphicsRectItem(dimension, parent), carte{c}, dimension{dim}

    {
        if (carte == nullptr)
        {
            cacher();
        }
        else
        {
            afficher();
        }
    }

    void VueCarte::setCarte(Carte* c)
    {
        if (c != nullptr)
        {
            carte = c;
            afficher();
        }
    }

    void VueCarte::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
    {
        Q_UNUSED(option);
        Q_UNUSED(widget);

        painter->drawRect(boundingRect());
        QFont font("Arial", 12);
        painter->setFont(font);

        qDebug() << "Bounding rect:" << this->boundingRect();

        if (carte == nullptr || affichageTexte == false)
        {
            cacher();
        }
        else
        {
            painter->setBrush(QBrush(Qt::white));
            switch (carte->getCouleur())
            {
            case Couleur::rouge:
            {
                painter->setPen(Qt::red);
                break;
            }
            case Couleur::jaune:
            {
                painter->setPen(QColor(245,245,0));
                break;
            }
            case Couleur::vert:
            {
                painter->setPen(Qt::green);
                break;
            }
            case Couleur::bleu:
            {
                painter->setPen(Qt::blue);
                break;
            }
            case Couleur::violet:
            {
                painter->setPen(Qt::magenta);
                break;
            }
            case Couleur::brun:
            {
                painter->setPen(Qt::darkRed);
                break;
            }
            default:
            {
                painter->setPen(Qt::black);
                break;
            }
            }

            switch (carte->getTypeCarte())
            {
            case TypeCarte::CarteClan:
            {
                painter->drawText(QRectF(boundingRect().x()+5, boundingRect().y() + 20, boundingRect().width(), 30), QString::number(carte->getPuissance()));
                break;
            }
            case TypeCarte::CarteTactique:
            {
                painter->drawText(QRectF(boundingRect().x()+5, boundingRect().y() + 10, boundingRect().width(), 40), QString::fromStdString(capaciteToString(carte->getCapacite())));
                if (carte->getCapacite() == Capacite::joker || carte->getCapacite() == Capacite::espion || carte->getCapacite() == Capacite::porteBouclier)
                {
                    if (carte->getPuissance() == Puissance::p_inconnue)
                    {
                        painter->drawText(QRectF(boundingRect().x()+5, boundingRect().y() + 50, boundingRect().width(), 30), "?");
                    }
                    else
                    {
                        painter->drawText(QRectF(boundingRect().x()+5, boundingRect().y() + 50, boundingRect().width(), 30), QString::number(carte->getPuissance()));
                    }
                }
            }
            }
        }
    }

    void VueCarte::afficher()
    {
        setBrush(Qt::white);
        affichageTexte=true;
    }

    void VueCarte::cacher()
    {
        setBrush(Qt::gray);
        affichageTexte = false;
    }

    QRectF VueCarte::boundingRect() const
    {
        return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
    }
}
