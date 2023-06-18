#include "vue_tuile.h"
#include <QPainter>
#include <QDebug>

namespace SchottenTotten
{
VueTuile::VueTuile(QRectF dim, Tuile* t, QGraphicsItem* parent)
    : QGraphicsItemGroup{parent}
    , tuile{ t }
    , numero{ t->getNumero() }
    , dimension{dim}
{
    int largeurCarte = 60;
    int hauteurCarte = 90;

    for (int i{ 0 }; i < 4; ++i)
    {
        VueCarte* carteJ1 = new VueCarte{ QRectF(dimension.x()+5, dimension.y()+i*hauteurCarte+10, largeurCarte, hauteurCarte) };
        VueCarte* carteJ2 = new VueCarte{ QRectF(dimension.x()+5, dimension.y()+(i+5)*hauteurCarte+10, largeurCarte, hauteurCarte) };
        vueCartesJ1.push_back(carteJ1);
        vueCartesJ2.push_back(carteJ2);
    }

    imageTuile = new ImageTuile(QRectF(dimension.x()+5, dimension.y()+ 4*hauteurCarte+10, hauteurCarte, largeurCarte), QString("Borne %1").arg(numero), this);

    qDebug() << "Bouton tuile: " << imageTuile->boundingRect();

    for (size_t i{ 0 }; i < vueCartesJ1.size(); ++i)
    {
        addToGroup(vueCartesJ1.at(vueCartesJ1.size() - i - 1));
    }
    addToGroup(imageTuile);
    for (auto& v : vueCartesJ2)
    {
        addToGroup(v);
    }

    //setFixedSize(120, 200);
    //connect(this, SIGNAL(borneCliquee()), this, SLOT(evenementRevendiquer()));
}

VueTuile::~VueTuile()
{
    delete imageTuile;
    for (auto& vc : vueCartesJ1)
    {
        delete vc;
    }
    vueCartesJ1.clear();
    for (auto& vc : vueCartesJ2)
    {
        delete vc;
    }
    vueCartesJ2.clear();
}

void VueTuile::setCarte(Carte* c, JoueurEnum j, size_t indice)
{
    if (j == joueur1)
    {
        vueCartesJ1.at(3-indice)->setCarte(c);
    }
    else
    {
        vueCartesJ2.at(indice)->setCarte(c);
    }
}

void VueTuile::mettreAJourCarteTactique()
{
    if (tuile->CombatBoueActif() && tuile->ColinMaillardActif())
    {
        imageTuile->setTexte(QString("Borne %1\nCombat de boue\nColin-Maillard").arg(numero));
    }
    else if (tuile->CombatBoueActif())
    {
        imageTuile->setTexte(QString("Borne %1\nCombat de boue").arg(numero));
    }
    else if (tuile->ColinMaillardActif())
    {
        imageTuile->setTexte(QString("Borne %1\nColin-Maillard").arg(numero));
    }
    else
    {
        imageTuile->setTexte(QString("Borne %1").arg(numero));
    }
}

void VueTuile::mettreAJourCartes()
{
    for (auto& vc : vueCartesJ1)
    {
        vc->afficher();
    }
    for (auto& vc : vueCartesJ2)
    {
        vc->afficher();
    }
}

void VueTuile::enleverCarte(JoueurEnum j, size_t indice)
{
    if (j == joueur1)
    {
        vueCartesJ1.at(indice)->enleverCarte();
    }
    else
    {
        vueCartesJ2.at(indice)->enleverCarte();
    }
}
}
