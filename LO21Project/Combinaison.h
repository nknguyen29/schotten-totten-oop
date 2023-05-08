#pragma once
#include "Carte.h"
#include <vector>

namespace SchottenTotten {
	enum TypeCombinaison {
		SOMME, SUITE, COULEUR, BRELAN, SUITECOULEUR
	};
	std::ostream& operator<< (std::ostream& strm, TypeCombinaison combi);

	class Combinaison { 
		std::vector<const Carte*> cartes;
		bool isComplete { false }; // TODO pour chaque méthode de cette classe, il faudrait d'abord faire la vérification s'il s'agit bien d'une combinaison complète
	public:
		int sommeSuite() const;
		bool memeCouleur() const;
		bool memePuissance() const;
		bool isSuite() const;
		void trierCartes();
		TypeCombinaison evaluer();

		void addCarte(const Carte& carte) { 
			if (cartes.size() <= 4) cartes.push_back(&carte);
			else perror("Erreur fatale: combinaison > 4.");
		}

		size_t getSize() const { return cartes.size(); }
		void print() const;
	};
}
