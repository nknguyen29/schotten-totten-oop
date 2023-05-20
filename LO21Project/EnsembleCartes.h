#pragma once
#include "Carte.h"
#include <vector>
//factory?
namespace SchottenTotten {
	enum TypeCombinaison {
		SOMME, SUITE, COULEUR, BRELAN, SUITECOULEUR
	};
	std::ostream& operator<< (std::ostream& strm, TypeCombinaison combi);

	class EnsembleCartes { 
		std::vector<const CarteClan*> cartes;
		bool isComplete { false }; // TODO pour chaque méthode de cette classe, il faudrait d'abord faire la vérification s'il s'agit bien d'une combinaison complète
	public:
		int sommeSuite() const;
		bool memeCouleur() const;
		bool memePuissance() const;
		bool isSuite() const;
		void trierCartes();
		TypeCombinaison evaluer();

		void addCarte(const CarteClan& carte);
		const CarteClan* getCarte(int indexCarte);
		void removeCarte(int indexCarte) { cartes.erase(cartes.begin() + indexCarte); }

		size_t getNbCartes() const { return cartes.size(); }
		void print() const;
	};
}
