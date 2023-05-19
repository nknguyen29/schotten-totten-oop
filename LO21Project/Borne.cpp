#include "Borne.h"
#include <iostream>
#include "CarteFactory.h"

namespace SchottenTotten {
	bool Borne::isComplete() {
		//vrifier si cette borne est revendique
		if (combinaison_j1.getNbCartes() == nbMaxiCartes && combinaison_j2.getNbCartes() == nbMaxiCartes)
			estRevendiquee = true;
		return estRevendiquee;
	}
	void Borne::printBorne() const {
		std::cout << "\n------------------INFO BORNE---------------------" << std::endl;
		if (combinaison_j1.getNbCartes() == nbMaxiCartes && combinaison_j2.getNbCartes() == nbMaxiCartes) {
			std::cout << "ATTENTION: BORNE REVENDIQUEE\nMODE CONSULTATION UNIQUEMENT";
			std::cout << "\nLE GAGNANT DE CETTE BORNE EST JOUEUR " << getNumGagnant() << "\n";
		}
		else std::cout << "Nb de cartes chaque joueur doit jouer: " << nbMaxiCartes << "\n";
		if (ColinMaillard) std::cout << "!COLIN MAILLARD ACTIVE SUR CETTE BORNE. COMBINAISON: SOMME UNIQUEMENT!\n";
		else std::cout << "Colin Maillard n'est pas actif sur cette borne\n";
		std::cout << "\nCartes Clan posees sur cette borne de Joueur 1: \n";
		combinaison_j1.print();
		std::cout << "\nCartes Tactique sur cette borne de Joueur 1: \n";
		for (int i = 0; i < cartesTactique_j1.size(); i++) {
			std::cout << i + 1 << ". ";
			cartesTactique_j1[i]->print();
		}
		std::cout << "\n  ------   ------   ---------   -------   " << std::endl;

		std::cout << "\nCartes posees sur cette borne de Joueur 2: \n";
		combinaison_j2.print();
		std::cout << "\nCartes Tactique sur cette borne de Joueur 2: \n";
		for (int i = 0; i < cartesTactique_j2.size(); i++) {
			std::cout << i + 1 << ". ";
			cartesTactique_j2[i]->print();
		}

		std::cout << "-------------------------------------------------\n" << std::endl;
	}

	int Borne::quiGagne() {
		std::cout << "\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
		int resultat = 0;
		if (ColinMaillard == false) {
			//en utilisant evaluer(), dterminer qui a gagn cette borne.
			TypeCombinaison combi1{ combinaison_j1.evaluer() };
			TypeCombinaison combi2{ combinaison_j2.evaluer() };
			std::cout << "Le type des cartes du joueur 1 sur cette borne est " << combi1 << "\n";
			std::cout << "Le type des cartes du joueur 2 sur cette borne est " << combi2 << "\n";
			if (combi1 == combi2) {
				// si cartes_joueur_1 et cartes_joueur_2 sont de meme type (suite, brelan, somme...)
				std::cout << "2 joueurs ont le meme type de combinaison.\n ";
				// alors on verifie leur sommes
				resultat = combinaison_j1.sommeSuite() > combinaison_j2.sommeSuite() ? 1 : 2;
				// si somme des puissances de cartes_joueur_1 > cartes_joueur_2 alors renvoie 1, sinon 2.
			}
			else
				resultat = combi1 > combi2 ? 1 : 2;
			return resultat;
		}
		else if (ColinMaillard == true) {
			std::cout << "\nCOLIN MAILLARD ACTIVE\n";
			resultat = combinaison_j2.sommeSuite() > combinaison_j2.sommeSuite() ? 1 : 2;
			// si somme des puissances de cartes_joueur_1 > cartes_joueur_2 alors renvoie 1, sinon 2.
			return resultat;
		}
		
	}

	const CarteClan* Borne::getCarte(int indexJoueur, int indexCarte) {
		if (indexJoueur == 1) return combinaison_j1.getCarte(indexCarte);
		else if (indexJoueur == 2) combinaison_j2.getCarte(indexCarte);
	}
	void Borne::removeCarte(int indexJoueur, int indexCarte){
		if (indexJoueur == 1) combinaison_j1.removeCarte(indexCarte);
		else if (indexJoueur == 2) combinaison_j2.removeCarte(indexCarte);
	}
	void Borne::addCarteClan(int indexJoueur, const CarteClan* carte) {
		//check if reference is needed
		if (indexJoueur == 1) combinaison_j1.addCarte(*carte);
		else if (indexJoueur == 2) combinaison_j2.addCarte(*carte);
	}
	void Borne::addCarteTactique(int indexJoueur, const CarteTactique* carte) {
		//check if reference is needed
		if (indexJoueur == 1) cartesTactique_j1.push_back(carte);
		else if (indexJoueur == 2) cartesTactique_j2.push_back(carte);
	}
}