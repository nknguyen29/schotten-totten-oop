#ifndef VUE_JOUEUR_H
#define VUE_JOUEUR_H

#include "enums.h"
#include "joueur.h"
#include "vue_carte.h"
#include "image_nbtactiques.h"
#include "image_score.h"
#include <QWidget>
#include <QGraphicsItem>
#include <QGraphicsWidget>

namespace SchottenTotten
{
class VueJoueur : public QGraphicsRectItem
{
private:
    JoueurEnum numero;
    Joueur* joueur{ nullptr };
    std::vector<VueCarte*> vuesCartes;
    int nbVues{ 0 };
    ImageScore* labelScore;
    ImageNombreTactiques* labelNbTactiquesJouees;
    QRectF dimension;
public:
    explicit VueJoueur(QRectF dim, Joueur* j, QGraphicsItem* parent=nullptr);
    ~VueJoueur();

    QRectF boundingRect() const override
    {
        return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
    }

    void setCarte(Carte* c, size_t indice)
    {
        vuesCartes.at(indice)->setCarte(c);
    }
    // Methodes pour afficher le score, le nb de cartes tactiques jouees et les cartes
    void afficherScore();
    void afficherNbTactiquesJouees();
    void afficherCartes();

    // Methode pour cacher les cartes
    void cacherCartes()
    {
        for (auto& v : vuesCartes)
        {
            v->cacher();
        }
    }

    void enleverCarte(size_t indice)
    {
        if (indice >= 0 && indice < vuesCartes.size())
        {
            vuesCartes.at(indice)->enleverCarte();
        }
    }
};
}

#endif
