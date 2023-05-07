#pragma once
#include "ListeCartes.h"

namespace SchottenTotten {
	enum CombinaisonCarte {
		SOMME, SUITE, COULEUR, BRELAN, SUITECOULEUR
	};
	std::ostream& operator<< (std::ostream& strm, CombinaisonCarte combi);

	class Borne {
	public:
		ListeCartes cartes_joueur_1;
		ListeCartes cartes_joueur_2;
		std::string nomGagnant{ "Erreur" };
		int nb_cartes{ 3 };// nombre de cartes quil faut poser sur
						   //cette borne(3 par dfaut, ou 4 si Combat de Boue)
		bool isComplete() const;

		void printBorne() const;
		void setNomGagnant(std::string nom);
		int sommeSuite(ListeCartes& cartes) const;
		bool memeCouleur(ListeCartes& cartes) const;
		bool memePuissance(ListeCartes& cartes) const;
		bool isSuite(ListeCartes& cartes) const;
		void trierCartes(ListeCartes& cartes);
		int quiGagne();

	private:
		CombinaisonCarte evaluer(ListeCartes& cartes);
	};

}