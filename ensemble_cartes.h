#ifndef ENSEMBLE_CARTES_H
#define ENSEMBLE_CARTES_H

#include "carte.h"
#include <vector>

namespace SchottenTotten
{
	enum Combinaison
	{
		somme,			// 0
		suite,			// 1
		couleur,		// 2
		brelan,			// 3
		suiteCouleur,	// 4
		nbCombinaisons	// 5
	};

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
			return cartes.size();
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

		bool combinaisonPossible(Combinaison combinaison) const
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

		void trierCartes();

		Combinaison getMeilleureCombinaison();
	};
}

#endif

