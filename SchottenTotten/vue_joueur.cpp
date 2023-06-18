#include "vue_joueur.h"
#include <QGraphicsGridLayout>
#include <QDebug>

namespace SchottenTotten
{
VueJoueur::VueJoueur(QRectF dim, Joueur* j, QGraphicsItem* parent)
    : QGraphicsRectItem{dim, parent}
    , numero{ j->getNumeroJoueur() }
    , joueur{ j }
    , nbVues{ j->getNombreCartesMax() }
    , dimension{dim}
{
    qDebug() << "vue joueur: "<< dimension;

    int largeurCarte = 60;
    int hauteurCarte = 90;

    int n = joueur->getNombreCartesMax();
    for (size_t i{ 0 }; i < n; ++i)
    {
        VueCarte* vue = new VueCarte{ QRectF(dimension.x()+5+(i%3)*largeurCarte, dimension.y()+5+(i/3)*hauteurCarte, largeurCarte, hauteurCarte), j->getCarte(i) };
        vuesCartes.push_back(vue);
    }

    labelScore = new ImageScore{ QRectF(dimension.x(), dimension.y()+5+(n/3)*hauteurCarte, dimension.width(), 40), QString("Score joueur %1: %2").arg(joueur->getNumeroJoueur()+1).arg(joueur->getScore()) };
    labelNbTactiquesJouees = new ImageNombreTactiques{ QRectF(dimension.x(), dimension.y()+5+(n/3)*hauteurCarte+50, dimension.width(), 40), QString("Nb tactiques jouees: %1").arg(joueur->getNombreCartesTactiquesJouees()) };

}

VueJoueur::~VueJoueur()
{
    for (auto& v : vuesCartes)
    {
        delete v;
    }
    vuesCartes.clear();
    delete labelNbTactiquesJouees;
    delete labelScore;
}

void VueJoueur::afficherScore()
{
    labelScore->setTexte(QString("Score joueur %1: %2").arg(joueur->getNumeroJoueur()+1).arg(joueur->getScore()));
}

void VueJoueur::afficherNbTactiquesJouees()
{
    labelNbTactiquesJouees->setTexte(QString("Nb tactiques jouees: %1").arg(joueur->getNombreCartesTactiquesJouees()));
}

void VueJoueur::afficherCartes()
{
    for (auto& v : vuesCartes)
    {
        v->afficher();
    }
}
}
