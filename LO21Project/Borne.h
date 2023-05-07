#pragma once
#include "Cartes.h"

namespace SchottenTotten {
	enum CombinaisonCarte {
		SOMME, SUITE, COULEUR, BRELAN, SUITECOULEUR
	};
	std::ostream& operator<< (std::ostream& strm, CombinaisonCarte combi);

	class Borne {
	public:
		Cartes cartes_joueur_1;
		Cartes cartes_joueur_2;
		std::string nomGagnant{ "Erreur" };
		int nb_cartes{ 3 };// nombre de cartes quil faut poser sur
						   //cette borne(3 par dfaut, ou 4 si Combat de Boue)
		bool isComplete() const;

		void printBorne() const;
		void setnomGagnant(std::string nom);
		int sommeSuite(Cartes& cartes) const;
		bool memeCouleur(Cartes& cartes) const;
		bool memePuissance(Cartes& cartes) const;
		bool isSuite(Cartes& cartes) const;
		void trierCartes(Cartes& cartes);
		CombinaisonCarte evaluer(Cartes& cartes);
		int quiGagne();
	};

}