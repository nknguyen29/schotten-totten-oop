#pragma once
#include "Carte.h"
#include <vector>

namespace SchottenTotten {
	enum TypeCombinaison {
		SOMME, SUITE, COULEUR, BRELAN, SUITECOULEUR
	};
	std::ostream& operator<< (std::ostream& strm, TypeCombinaison combi);

	class Combinaison {
	public:
		std::vector<const Carte*> cartes;

		int sommeSuite() const;
		bool memeCouleur() const;
		bool memePuissance() const;
		bool isSuite() const;
		void trierCartes();

		TypeCombinaison evaluer();
	private:
		bool isComplete(); // TODO pour chaque méthode de cette classe, il faudrait d'abord faire la vérification s'il s'agit bien d'une combinaison complète
	};
}
