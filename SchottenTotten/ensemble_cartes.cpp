#include "ensemble_cartes.h"
#include <algorithm>

namespace SchottenTotten
{
int EnsembleCartes::somme() const
{
    int somme{ 0 };
    for (auto& c : cartes)
    {
        somme += c->getPuissance();
    }
    return somme;
}

bool EnsembleCartes::estUneSuite() const
{
    if (cartes.empty())
    {
        return false;
    }
    for (size_t i{ 1 }; i < cartes.size(); i++)
    {
        if (cartes[i]->getPuissance() != cartes[i - 1]->getPuissance() + 1)
        {
            return false;
        }
    }
    return true;
}

bool EnsembleCartes::memeCouleur() const
{
    if (cartes.empty())
    {
        return false;
    }
    Couleur couleur = cartes[0]->getCouleur();
    for (size_t i{ 1 }; i < cartes.size(); i++)
    {
        if (cartes[i]->getCouleur() != couleur) return false;
    }
    return true;
}

bool EnsembleCartes::memePuissance() const
{
    if (cartes.empty())
    {
        return false;
    }
    int valeur = cartes[0]->getPuissance();
    for (size_t i{ 1 }; i < cartes.size(); i++)
    {
        if (cartes[i]->getPuissance() != valeur) return false;
    }
    return true;
}

bool EnsembleCartes::estUneSuiteCouleur() const
{
    return memeCouleur() && estUneSuite();
}

bool EnsembleCartes::combinaisonPossible(Combinaison combinaison) const
{
    switch (combinaison)
    {
    case suiteCouleur:
    {
        return estUneSuiteCouleur();
    }
    case brelan:
    {
        return memePuissance();
    }
    case couleur:
    {
        return memeCouleur();
    }
    case suite:
    {
        return estUneSuite();
    }
    case Combinaison::somme:
    {
        return true;
    }
    default:
    {
        return false;
    }
    }
}

void EnsembleCartes::trierCartes()
{
    std::sort(cartes.begin(), cartes.end(), comparerPuissanceCarte);
}

Combinaison EnsembleCartes::getMeilleureCombinaison()
{
    std::vector<CarteClan*> temp = cartes;
    trierCartes();
    Combinaison combinaisonRetour{ Combinaison::somme };

    if (estUneSuiteCouleur()) combinaisonRetour = Combinaison::suiteCouleur;
    else if (memeCouleur()) combinaisonRetour = Combinaison::brelan;
    else if (memeCouleur()) combinaisonRetour = Combinaison::couleur;
    else if (estUneSuite()) combinaisonRetour = Combinaison::suite;
    else combinaisonRetour = Combinaison::somme;
    cartes = temp;
    return combinaisonRetour;
}
}
