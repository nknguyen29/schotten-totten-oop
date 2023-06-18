#ifndef ENSEMBLE_CARTES_H
#define ENSEMBLE_CARTES_H

#include "enums.h"
#include "carte.h"
#include <vector>

namespace SchottenTotten
{
class EnsembleCartes
{
private:
    std::vector<CarteClan*> cartes;
public:
    EnsembleCartes() : cartes{ std::vector<CarteClan*>{} } {}
    ~EnsembleCartes() = default;
    EnsembleCartes(const EnsembleCartes& e) = default;
    EnsembleCartes& operator=(const EnsembleCartes& e) = default;

    int getNbCartes() const
    {
        return static_cast<int>(cartes.size());
    }
    std::vector<CarteClan*> getCartes() const
    {
        return cartes;
    }
    CarteClan* getCarte(size_t i) const
    {
        return cartes.at(i);
    }

    void ajouterCarte(CarteClan* nouvelleCarte)
    {
        cartes.push_back(nouvelleCarte);
    }
    CarteClan* enleverCarte(size_t indexCarte)
    {
        CarteClan* carteARetourner = getCarte(indexCarte);
        cartes.erase(cartes.begin() + indexCarte);
        return carteARetourner;
    }

    int somme() const;

    bool estUneSuite() const;

    bool memeCouleur() const;

    bool memePuissance() const;

    bool estUneSuiteCouleur() const;

    bool combinaisonPossible(Combinaison combinaison) const;

    void trierCartes();

    Combinaison getMeilleureCombinaison();
};
}

#endif

