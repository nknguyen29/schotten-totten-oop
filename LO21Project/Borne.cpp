#include "Borne.h"
#include <iostream>

namespace SchottenTotten {
	bool Borne::isComplete() const {
		//vrifier si cette borne est revendique
		return combinaison_j1.cartes.size() == nb_cartes && combinaison_j2.cartes.size() == nb_cartes;
	}

	void Borne::printBorne() const {
		std::cout << "----------------INFO BORNE-------------------" << std::endl;
		if (isComplete()) {
			std::cout << "ATTENTION: BORNE REVENDIQUEE\nMODE CONSULTATION UNIQUEMENT";
			std::cout << "\nLE GAGNANT DE CETTE BORNE EST " << nom_gagnant << "\n";
		}
		else std::cout << "Nombre de cartes que chaque joueur doit jouer sur cette borne: " << nb_cartes;
		std::cout << "\nCartes posees sur cette borne de Joueur 1: \n";
		for (int i = 0; i < combinaison_j1.cartes.size(); i++) {
			const Carte& carte = *combinaison_j1.cartes[i];
			std::cout << i + 1 << ". ";
			carte.print();
		}
		std::cout << "\nCartes posees sur cette borne de Joueur 2: \n";
		for (int i = 0; i < combinaison_j2.cartes.size(); i++) {
			const Carte& carte = *combinaison_j2.cartes[i];
			std::cout << i + 1 << ". ";
			carte.print();
		}
		std::cout << "---------------------------------------------" << std::endl;
	}

	void Borne::setNomGagnant(std::string nom) {
		nom_gagnant = nom;
	}
	

	int Borne::quiGagne() {
		//en utilisant evaluer(), dterminer qui a gagn cette borne.
		std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
		TypeCombinaison combi1{ combinaison_j1.evaluer() };
		TypeCombinaison combi2{ combinaison_j2.evaluer() };
		std::cout << "Le type des cartes du joueur 1 sur cette borne est " << combi1 << "\n";
		std::cout << "Le type des cartes du joueur 2 sur cette borne est " << combi2 << "\n";
		int resultat = 0;
		if (combi1 == combi2) {
			// si cartes_joueur_1 et cartes_joueur_2 sont de meme type (suite, brelan, somme...)
			std::cout << "2 joueurs ont le meme type de combinaison.\n ";
			// alors on verifie leur sommes
			resultat = combinaison_j2.sommeSuite() > combinaison_j2.sommeSuite() ? 1 : 2;
			// si somme des puissances de cartes_joueur_1 > cartes_joueur_2 alors renvoie 1, sinon 2.
		}
		else
			resultat = combi1 > combi2 ? 1 : 2;
		return resultat;
	}
}