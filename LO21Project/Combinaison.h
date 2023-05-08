#pragma once
#include "Carte.h"
#include <vector>

namespace SchottenTotten {
	enum TypeCombinaison {
		SOMME, SUITE, COULEUR, BRELAN, SUITECOULEUR
	};
	std::ostream& operator<< (std::ostream& strm, TypeCombinaison combi);

	class Combinaison { // Héritage: class Combinaison est un héritage de class Cartes.
		std::vector<Carte> cartes;
		bool isComplete { false }; // TODO pour chaque méthode de cette classe, il faudrait d'abord faire la vérification s'il s'agit bien d'une combinaison complète
	public:
		int sommeSuite() const;
		bool memeCouleur() const;
		bool memePuissance() const;
		bool isSuite() const;
		void trierCartes();
		TypeCombinaison evaluer();

		void addCarte(Carte carte) { cartes.push_back(carte); }

		size_t getSize() const { return cartes.size(); }
		void print() const;
	};
}
