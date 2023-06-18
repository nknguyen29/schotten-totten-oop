#include "tuile.h"

namespace SchottenTotten
{
Borne::Borne(int numero, int nbMax)
    : Tuile{ numero, nbMax }
    , joueurQuiRevendique{ JoueurEnum::inconnu }
{
    combinaisonsPossibles.push_back(suiteCouleur);
    combinaisonsPossibles.push_back(brelan);
    combinaisonsPossibles.push_back(couleur);
    combinaisonsPossibles.push_back(suite);
    combinaisonsPossibles.push_back(somme);
}

CarteClan* Borne::getCarte(JoueurEnum joueur, size_t indexCarte)
{
    CarteClan* carte{ nullptr };
    if (joueur == joueur1) carte = cartesJoueur1.getCarte(indexCarte);
    else if (joueur == joueur2) carte = cartesJoueur2.getCarte(indexCarte);
    return carte;
}
CarteClan* Borne::enleverCarte(JoueurEnum joueur, size_t indexCarte)
{

    CarteClan* carteARetourner{ nullptr };
    if (joueur == joueur1)
    {
        carteARetourner = cartesJoueur1.enleverCarte(indexCarte);
    }
    else if (joueur == joueur2)
    {
        carteARetourner = cartesJoueur2.enleverCarte(indexCarte);
    }
    return carteARetourner;
}
void Borne::ajouterCarteClan(JoueurEnum joueur, CarteClan* carte)
{
    if (joueur == joueur1)
    {
        if (!completeParJoueur1())
        {
            cartesJoueur1.ajouterCarte(carte);
            if (completeParJoueur1() && !completeParJoueur2()) completeAvant = JoueurEnum::joueur1;
        }
    }
    else if (joueur == joueur2)
    {
        if (!completeParJoueur2())
        {
            cartesJoueur2.ajouterCarte(carte);
            if (completeParJoueur2() && !completeParJoueur1()) completeAvant = JoueurEnum::joueur2;
        }
    }
}

void Borne::appliquerColinMaillard()
{
    combinaisonsPossibles.erase(std::remove(combinaisonsPossibles.begin(), combinaisonsPossibles.end(), suiteCouleur), combinaisonsPossibles.end());
    combinaisonsPossibles.erase(std::remove(combinaisonsPossibles.begin(), combinaisonsPossibles.end(), brelan), combinaisonsPossibles.end());
    combinaisonsPossibles.erase(std::remove(combinaisonsPossibles.begin(), combinaisonsPossibles.end(), couleur), combinaisonsPossibles.end());
    combinaisonsPossibles.erase(std::remove(combinaisonsPossibles.begin(), combinaisonsPossibles.end(), suite), combinaisonsPossibles.end());
}
void Borne::appliquerCombatBoue()
{
    setNbMax(4);
}
void Borne::ajouterCarteTactique(const CarteTactique* carte)
{
    if (cartesTactiques.size() == 2)
    {
        std::cout << "Erreur, nombre max atteint.\n";
        return;
    }

    if (carte->getCapacite() == Capacite::colinMaillard) appliquerColinMaillard();
    else if (carte->getCapacite() == Capacite::combatBoue) appliquerCombatBoue();
    else std::cout << "Carte non appropriee\n";
    cartesTactiques.push_back(carte);
}

JoueurEnum Borne::evaluer()
{
    if (!estComplete()) return JoueurEnum::inconnu;

    if (ColinMaillardActif())
    {
        return comparerParSomme();
    }
    else
    {
        for (auto& c : combinaisonsPossibles)
        {
            if (cartesJoueur1.combinaisonPossible(c) && cartesJoueur2.combinaisonPossible(c))
            {
                return comparerParSomme();
            }
            else if (cartesJoueur1.combinaisonPossible(c) && !cartesJoueur2.combinaisonPossible(c))
            {
                return joueur1;
            }
            else if (!cartesJoueur1.combinaisonPossible(c) && cartesJoueur2.combinaisonPossible(c))
            {
                return joueur2;
            }
        }
    }
    return comparerParSomme();
}

}
