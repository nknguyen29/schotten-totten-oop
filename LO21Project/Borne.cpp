#include "Borne.h"
#include <iostream>

namespace SchottenTotten {
	bool Borne::isComplete() const {
		//vrifier si cette borne est revendique
		return combinaison_j1.getSize() == nbMaxiCartes && combinaison_j2.getSize() == nbMaxiCartes;
	}

	void Borne::printBorne() const {
		std::cout << "----------------INFO BORNE-------------------" << std::endl;
		if (isComplete()) {
			std::cout << "ATTENTION: BORNE REVENDIQUEE\nMODE CONSULTATION UNIQUEMENT";
			std::cout << "\nLE GAGNANT DE CETTE BORNE EST JOUEUR " << getNumGagnant() << "\n";
		}
		else std::cout << "Nombre de cartes que chaque joueur doit jouer sur cette borne: " << nbMaxiCartes << "\n";
		if (ColinMaillard) std::cout << "!COLIN MAILLARD ACTIVE SUR CETTE BORNE. COMBINAISON: SOMME UNIQUEMENT!\n";
		else std::cout << "Collin Maillard n'est pas actif sur cette borne\n";
		std::cout << "\nCartes Clan posees sur cette borne de Joueur 1: \n";
		combinaison_j1.print();
		std::cout << "Cartes Tactique sur cette borne de Joueur 1: \n";
		for (int i = 0; i < cartesTactique_j1.size(); i++) {
			std::cout << i + 1 << ". ";
			cartesTactique_j1[i]->print();
		}
		std::cout << "\n  ------   ------   ---------   -------   " << std::endl;

		std::cout << "\nCartes posees sur cette borne de Joueur 2: \n";
		combinaison_j2.print();
		std::cout << "Cartes Tactique sur cette borne de Joueur 2: \n";
		for (int i = 0; i < cartesTactique_j2.size(); i++) {
			std::cout << i + 1 << ". ";
			cartesTactique_j2[i]->print();
		}
		std::cout << "---------------------------------------------" << std::endl;
	}

	int Borne::quiGagne() {
		std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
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
				resultat = combinaison_j2.sommeSuite() > combinaison_j2.sommeSuite() ? 1 : 2;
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

	void Borne::addCartej1(const CarteClan& carte) {
		//check if reference is needed
		if (combinaison_j1.getSize() <= nbMaxiCartes) combinaison_j1.addCarte(carte);
		else perror("Erreur fatale.");
	}
	void Borne::addCartej2(const CarteClan& carte) {
		if (combinaison_j1.getSize() <= nbMaxiCartes) combinaison_j2.addCarte(carte);
		else perror("Erreur fatale: combinaison > 4.");
	}

	void Borne::addCarteTactiquej1(const CarteTactique& carte) {
		//check if reference is needed
		if (cartesTactique_j1.size() <= nbMaxiCartes) cartesTactique_j1.push_back(&carte);
		else perror("Erreur fatale: combinaison > 4.");
	}
	void Borne::addCarteTactiquej2(const CarteTactique& carte) {
		if (cartesTactique_j2.size() <= nbMaxiCartes) cartesTactique_j2.push_back(&carte);
		else perror("Erreur fatale: combinaison > 4.");
	}

	int Borne::choisirCouleur() {
		int couleur{ 0 };
		std::cout << "Choisissez la couleur:\n0. VERT\n1. BLEU\n";
		std::cout << "2. ROUGE\n3. JAUNE\n4. VIOLET\n5. BRUN\n";
		std::cout << "Votre choix: ";
		std::cin >> couleur;
		return couleur;
	}
	int Borne::choisirPuissance() {
		int puiss{ 0 };
		std::cout << "Choisissez la puissance: ";
		std::cin >> puiss;
		return puiss;
	}

	void Borne::actionJoker(int numJoueur) {
		int puiss{ choisirPuissance() };
		int color{ choisirCouleur() };
		puiss--; //car enum. Faut enlever si on fait plus enum.
		CarteClan* carte = new CarteClan(static_cast<Puissance>(puiss), static_cast<Couleur>(color));
		if (numJoueur == 1) addCartej1(*carte); 
		else addCartej2(*carte);
	}
	void Borne::actionEspion(int numJoueur) {
		int puiss{ 7 };
		int color{ choisirCouleur() };
		puiss--; //car enum. Faut enlever si on fait plus enum.
		CarteClan* carte = new CarteClan(static_cast<Puissance>(puiss), static_cast<Couleur>(color));
		if (numJoueur == 1) addCartej1(*carte);
		else addCartej2(*carte);
	}
	void Borne::actionPorteBouclier(int numJoueur) {
		int puiss{ 0 };
		while (puiss < 1 || puiss >3) {
			std::cout << "Choisissez la puissance entre 1, 2 ou 3: ";
			std::cin >> puiss;
		}
		int color{ choisirCouleur() };
		puiss--; //car enum. Faut enlever si on fait plus enum.
		CarteClan* carte = new CarteClan(static_cast<Puissance>(puiss), static_cast<Couleur>(color));
		if (numJoueur == 1) addCartej1(*carte);
		else addCartej2(*carte);
	}

	void Borne::gererCarteTactique(const CarteTactique& carte, int numJoueur) {
		std::cout << "\n~~~~~~~~~~~~~~~~~~~~~CARTE TACTIQUE~~~~~~~~~~~~~~~~~~~~\n";
		int nomTactique{ carte.getNomTactique() };
		switch (nomTactique) {
		case 0: //JOKER1
			std::cout << "Joker 1: carte Clan dont vous choisissez la couleur et la valeur\n";
			actionJoker(numJoueur);
			break;
		case 1: //JOKER2
			std::cout << "Joker 2: carte Clan dont vous choisissez la couleur et la valeur\n";
			actionJoker(numJoueur);
			break;
		case 2: 
			std::cout << "Espion: carte Clan de valeur 7 dont vous choisissez la couleur\n";
			actionEspion(numJoueur);
			break;
		case 3:
			std::cout << "Porte Bouclier: carte Clan de valeur 1, 2 ou 3 dont vous choisissez la couleur\n";
			actionPorteBouclier(numJoueur);
			break;
		case 4: 
			std::cout << "Colin Maillard: additionnez uniquement la valeur des cartes jouees sur cette borne,\n";
			std::cout << "sans tenir compte des combinaisons\n";
			ColinMaillard = true;
			break;
		case 5: 
			std::cout << "Combat De Boue: vous devez desormais poser quatre cartes\n";
			nbMaxiCartes = 4;
			break;
		case 6: 
			std::cout << "Chasseur: piochez trois cartes. Choisissez en deux\n";
			std::cout << "Malheuresement cette carte na pas encore ete implementee.\n";
			break;
		case 7: 
			std::cout << "Stratege: choisissez une carte Clan / Tactique de votre cote. Vous pouvez la deplacer / la defausser\n";
			std::cout << "Malheuresement cette carte na pas encore ete implementee.\n";
			break;
		case 8: 
			std::cout << "Banshee: choisissez une carte Clan / Tactique du cote adverse. Vous pouvez la defausser\n";
			std::cout << "Malheuresement cette carte na pas encore ete implementee.\n";
			break;
		case 9: 
			std::cout << "Traite: choisissez une carte Clan du cote adverse. Vous pouvez lutiliser\n";
			std::cout << "Malheuresement cette carte na pas encore ete implementee.\n";
			break;
		}

		if (nomTactique > 3) { // les cartes Modes de combat sont devenus des cartes Clan
			if (numJoueur == 1) addCarteTactiquej1(carte);
			else if (numJoueur == 2) addCarteTactiquej2(carte);
		}
			
		std::cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
	}

}