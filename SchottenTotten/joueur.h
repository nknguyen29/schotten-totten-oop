#ifndef JOUEUR_H
#define JOUEUR_H

#include "enums.h"
#include "carte.h"
#include "tuile.h"

namespace SchottenTotten
{
class Joueur
{
private:
    JoueurEnum numeroJoueur;
    std::vector<Carte*> cartesEnMain;
    int nbCartesMax{ 0 };
    int nbCartesClan{ 0 };
    int nbCartesTactiques{ 0 };
    int nbCartesTactiquesJouees{ 0 };
    int score{ 0 };
public:
    Joueur(JoueurEnum num, int nbMax);
    ~Joueur() = default;
    Joueur(const Joueur& j) = delete;
    Joueur& operator=(const Joueur& j) = delete;

    JoueurEnum getNumeroJoueur() const
    {
        return numeroJoueur;
    }
    int getNombreCartesClan() const
    {
        return nbCartesClan;
    }
    int getNombreCartesTactiques() const
    {
        return nbCartesTactiques;
    }
    int getNombreCartesTactiquesJouees() const
    {
        return nbCartesTactiquesJouees;
    }
    void augmenterNombreCartesTactiquesJouees()
    {
        nbCartesTactiquesJouees++;
    }
    int getNombreCartesTotal() const
    {
        return static_cast<int>(cartesEnMain.size());
    }
    int getNombreCartesMax() const
    {
        return nbCartesMax;
    }
    int getScore() const
    {
        return score;
    }
    void augmenterScore()
    {
        score++;
    }
    std::vector<Carte*> getCartes() const
    {
        return cartesEnMain;
    }

    void ajouterCarte(Carte* carte);
    Carte* enleverCarte(Carte* carte);
    Carte* enleverCarte(size_t index);
    Carte* getCarte(size_t index);

};
}

#endif
