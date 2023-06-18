#include "joueur.h"
#include <algorithm>

namespace SchottenTotten
{
Joueur::Joueur(JoueurEnum num, int nbMax)
    : numeroJoueur{ num }
    , nbCartesMax{ nbMax }
    , nbCartesClan{ 0 }
    , nbCartesTactiques{ 0 }
    , nbCartesTactiquesJouees{ 0 }
    , score{ 0 }
{}

void Joueur::ajouterCarte(Carte* carte)
{
    if (carte != nullptr && cartesEnMain.size() < nbCartesMax)
    {
        cartesEnMain.push_back(carte);
        switch (carte->getTypeCarte())
        {
        case TypeCarte::CarteClan:
        {
            nbCartesClan++;
        }
        case TypeCarte::CarteTactique:
        {
            nbCartesTactiques++;
        }
        }
    }
}

Carte* Joueur::enleverCarte(Carte* carte)
{
    if (carte != nullptr && cartesEnMain.size() > 0)
    {
        cartesEnMain.erase(std::remove(cartesEnMain.begin(), cartesEnMain.end(), carte), cartesEnMain.end());
        switch (carte->getTypeCarte())
        {
        case TypeCarte::CarteClan:
        {
            nbCartesClan--;
        }
        case TypeCarte::CarteTactique:
        {
            nbCartesTactiques--;
        }
        }
        return carte;

    }
    else return nullptr;
}

Carte* Joueur::enleverCarte(size_t index)
{
    if (index >= 0 && index < cartesEnMain.size() && cartesEnMain.size() > 0)
    {
        Carte* carteARetourner = cartesEnMain.at(index);
        cartesEnMain.erase(cartesEnMain.begin() + index);
        switch (carteARetourner->getTypeCarte())
        {
        case TypeCarte::CarteClan:
        {
            nbCartesClan--;
        }
        case TypeCarte::CarteTactique:
        {
            nbCartesTactiques--;
        }
        }
        return carteARetourner;
    }
    else return nullptr;
}

Carte* Joueur::getCarte(size_t index)
{
    if (index >= 0 && index < cartesEnMain.size() && cartesEnMain.size() > 0)
    {
        return cartesEnMain.at(index);
    }
    else return nullptr;
}
}
