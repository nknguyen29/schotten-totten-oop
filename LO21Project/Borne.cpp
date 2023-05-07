#include "Borne.h"
#include <iostream>

namespace SchottenTotten {
	std::ostream& operator<< (std::ostream& strm, CombinaisonCarte combi) {
		const std::string nameCombi[] = { "SOMME", "SUITE", "COULEUR", "BRELAN", "SUITECOULEUR" };
		return strm << nameCombi[combi];
	}

	bool Borne::isComplete() const {
		//vrifier si cette borne est revendique
		return cartes_joueur_1.getCarteCount() == nb_cartes && cartes_joueur_2.getCarteCount() == nb_cartes;
	}

	void Borne::printBorne() const {
		std::cout << "----------------INFO BORNE-------------------" << std::endl;
		if (isComplete()) {
			std::cout << "ATTENTION: BORNE REVENDIQUEE\nMODE CONSULTATION UNIQUEMENT";
			std::cout << "\nLE GAGNANT DE CETTE BORNE EST " << nomGagnant << "\n";
		}
		else std::cout << "Nombre de cartes que chaque joueur doit jouer sur cette borne: " << nb_cartes;
		std::cout << "\nCartes posees sur cette borne de Joueur 1: \n";
		for (int i = 0; i < cartes_joueur_1.getCarteCount(); i++) {
			Carte carte = cartes_joueur_1.getCarte(i);
			std::cout << i + 1 << ". ";
			carte.print();
		}
		std::cout << "\nCartes posees sur cette borne de Joueur 2: \n";
		for (int i = 0; i < cartes_joueur_2.getCarteCount(); i++) {
			Carte carte = cartes_joueur_2.getCarte(i);
			std::cout << i + 1 << ". ";
			carte.print();
		}
		std::cout << "---------------------------------------------" << std::endl;
	}

	void Borne::setNomGagnant(std::string nom) {
		nomGagnant = nom;
	}
	int Borne::sommeSuite(ListeCartes& cartes) const {
		//Calculer la somme de puissance d'une suite de 3 ou 4 cartes 
		int somme{ 0 };
		for (int i = 0; i < nb_cartes; i++) {
			somme += cartes.getCarte(i).puissance;
		}
		return somme;
	}

	bool Borne::memeCouleur(ListeCartes& cartes) const {
		//vrifier si 3 ou 4 cartes sont de mme couleur
		for (int i = 0; i < nb_cartes - 1; i++) {
			if (cartes.getCarte(i).couleur != cartes.getCarte(i + 1).couleur) return false;
		}
		return true;
	}

	bool Borne::memePuissance(ListeCartes& cartes) const {
		//vrifier si 3 ou 4 cartes sont de mme puissance
		for (int i = 0; i < nb_cartes - 1; i++) {
			if (cartes.getCarte(i).puissance != cartes.getCarte(i + 1).puissance) return false;
		}
		return true;
	}

	bool Borne::isSuite(ListeCartes& cartes) const {
		//vrifier si 3 ou 4 cartes constituent une suite
		for (int i = 0; i < nb_cartes - 1; i++) {
			if (cartes.getCarte(i).puissance + 1 != cartes.getCarte(i + 1).puissance) return false;
		}
		return true;
	}

	void Borne::trierCartes(ListeCartes& cartes) {
		//Trier 3 ou 4 cartes et retourner le type (brelan, suite...)
		int puiss0{ cartes.getCarte(0).puissance };
		int puiss1{ cartes.getCarte(1).puissance };
		int puiss2{ cartes.getCarte(2).puissance };
		if (cartes.getCarteCount() == 3) {
			if (puiss0 > puiss2) cartes.setCarte(0).swapCartes(cartes.setCarte(2));
			if (puiss0 > puiss1) cartes.setCarte(0).swapCartes(cartes.setCarte(1));
			if (puiss1 > puiss2) cartes.setCarte(1).swapCartes(cartes.setCarte(2));
		}
		else if (cartes.getCarteCount() == 4) {
			int puiss3{ cartes.getCarte(3).puissance };
			if (puiss0 > puiss1) cartes.setCarte(0).swapCartes(cartes.setCarte(1));
			if (puiss2 > puiss3) cartes.setCarte(2).swapCartes(cartes.setCarte(3));
			if (puiss0 > puiss2) cartes.setCarte(0).swapCartes(cartes.setCarte(2));
			if (puiss1 > puiss3) cartes.setCarte(1).swapCartes(cartes.setCarte(3));
			if (puiss1 > puiss2) cartes.setCarte(1).swapCartes(cartes.setCarte(2));
		}
		else perror("Erreur fatale, nb_cartes pas == 3 ou 4");
	}

	CombinaisonCarte Borne::evaluer(ListeCartes& cartes) {
		//Trier 3 ou 4 cartes et retourner le type (brelan, suite...)
		if (cartes.getCarteCount() != 3 && cartes.getCarteCount() != 4) perror("Erreur Fatale. Pas une borne?");

		//Trier les cartes selon ses puissances
		trierCartes(cartes);

		if (memePuissance(cartes)) return BRELAN;
		else if (memeCouleur(cartes)) {
			if (isSuite(cartes)) return SUITECOULEUR;
			else return COULEUR;
		}
		else if (isSuite(cartes)) return SUITE;
		else return SOMME;
	}

	int Borne::quiGagne() {
		//en utilisant evaluer(), dterminer qui a gagn cette borne.
		std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
		std::cout << "Le type des cartes du joueur 1 sur cette borne est " << evaluer(cartes_joueur_1) << "\n";
		std::cout << "Le type des cartes du joueur 2 sur cette borne est " << evaluer(cartes_joueur_2) << "\n";
		int resultat = 0;
		if (evaluer(cartes_joueur_1) == evaluer(cartes_joueur_2)) {
			// si cartes_joueur_1 et cartes_joueur_2 sont de meme type (suite, brelan, somme...)
			// alors on vrifie leur sommes
			resultat = sommeSuite(cartes_joueur_1) > sommeSuite(cartes_joueur_2) ? 1 : 2;
			// si somme des puissances de cartes_joueur_1 > cartes_joueur_2 alors renvoie 1, sinon 2.
		}
		else
			resultat = evaluer(cartes_joueur_1) > evaluer(cartes_joueur_2) ? 1 : 2;
		return resultat;
	}
}