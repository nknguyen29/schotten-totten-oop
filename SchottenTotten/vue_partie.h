#ifndef VUE_PARTIE_H
#define VUE_PARTIE_H

#include "partie.h"
#include "vue_tuile.h"
#include "vue_joueur.h"
#include "vue_pioche.h"
#include <QGraphicsItem>

namespace SchottenTotten
{
class VuePartie : public QGraphicsRectItem
{
private:
    Partie* partie{ nullptr };
    std::vector<VueTuile*> vuesTuiles;
    VueJoueur* vueJ1;
    VueJoueur* vueJ2;
    VuePiocheClan* vuePiocheClan;
    QRectF dimension;
public:
    VuePartie(QRectF dim, Partie* p, QGraphicsItem* parent = nullptr);
    ~VuePartie();

    QRectF boundingRect() const override
    {
        return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
    }

    void setCarteSurTuile(Carte* c, JoueurEnum j, size_t indice, size_t indiceTuile)
    {
        if (c != nullptr)
        {
            vuesTuiles.at(indiceTuile)->setCarte(c, j, indice);
        }
    }

    void setCarteTactiqueSurTuile(ModeCombat* c, size_t indice)
    {
        if (c != nullptr)
        {
            vuesTuiles.at(indice)->mettreAJourCarteTactique();
        }
    }

    void setCarteJoueur(Carte* c, JoueurEnum j, size_t indice)
    {
        if (c != nullptr)
        {
            if (j == JoueurEnum::joueur1)
            {
                vueJ1->setCarte(c, indice);
            }
            else
            {
                vueJ2->setCarte(c, indice);
            }
        }
    }

    void afficherTuiles()
    {
        for (auto& v : vuesTuiles)
        {
            v->mettreAJourCartes();
            v->mettreAJourCarteTactique();
        }
    }

    void afficherJoueur1()
    {
        vueJ1->afficherCartes();
        vueJ1->afficherNbTactiquesJouees();
        vueJ1->afficherScore();
    }

    void afficherJoueur2()
    {
        vueJ2->afficherCartes();
        vueJ2->afficherNbTactiquesJouees();
        vueJ2->afficherScore();
    }

    void enleverCarteJoueur(JoueurEnum j, size_t indice)
    {
        if (indice > 0 && indice < partie->getNbCartesParJoueur())
        {
            if (j == JoueurEnum::joueur1)
            {
                vueJ1->enleverCarte(indice);
            }
            else
            {
                vueJ2->enleverCarte(indice);
            }
        }
    }

    void enleverCarteTuile(JoueurEnum j, size_t indice, size_t indiceTuile)
    {
        vuesTuiles.at(indiceTuile)->enleverCarte(j, indice);
    }
};
}

#endif
