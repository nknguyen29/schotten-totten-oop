#include "vue_partie.h"

namespace SchottenTotten
{
VuePartie::VuePartie(QRectF dim, Partie* p, QGraphicsItem* parent)
    : QGraphicsRectItem(dim, parent)
    , partie(p)
    , dimension{dim}
{
    setRect(dim);

    int nbTuiles = p->getNbTuiles();
    //int nbCartesParJoueur = p->getNbCartesParJoueur();
    int largeurCarte = 60;
    int hauteurCarte = 90;
    int largeurZoneTuiles = largeurCarte*nbTuiles*1.1;
    int hauteurZoneTuiles = hauteurCarte*4+largeurCarte+10;
    int largeurZoneJoueur = largeurCarte*3*1.1;
    int hauteurZoneJoueur = hauteurCarte*3;

    for (int i{ 0 }; i < nbTuiles; ++i)
    {
        VueTuile* vueTuile = new VueTuile{ QRectF(dimension.x()+5+i*largeurCarte, dimension.y()+5, largeurCarte*1.1, hauteurZoneTuiles), (p->getTuiles().at(i)), this };
        vuesTuiles.push_back(vueTuile);
    }

    vueJ1 = new VueJoueur{ QRectF(dimension.x()+largeurZoneTuiles+10, dimension.y()+5, largeurZoneJoueur, hauteurZoneJoueur), p->getJoueur1(), this };
    vuePiocheClan = new VuePiocheClan{QRectF(dimension.x()+largeurZoneTuiles+10, dimension.y()+hauteurZoneJoueur+10, largeurCarte, hauteurCarte), p->getPiocheClan(), this};
    vueJ2 = new VueJoueur{ QRectF(dimension.x()+largeurZoneTuiles+10, dimension.y()+15+hauteurCarte+hauteurZoneJoueur, largeurZoneJoueur, hauteurZoneJoueur), p->getJoueur2(), this };

    //connect(this, SIGNAL(borneCliquee()), this, SLOT(evenementRevendiquer()));
}

VuePartie::~VuePartie()
{
    for (auto& v : vuesTuiles)
    {
        delete v;
    }
    vuesTuiles.clear();
    delete vueJ1;
    delete vueJ2;
    delete vuePiocheClan;
}
}
