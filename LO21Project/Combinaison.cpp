#include "Combinaison.h"
#include <iostream>

namespace SchottenTotten {
	std::ostream& operator<< (std::ostream& strm, TypeCombinaison combi) {
		const std::string nameCombi[] = { "SOMME", "SUITE", "COULEUR", "BRELAN", "SUITECOULEUR" };
		return strm << nameCombi[combi];
	}

	int Combinaison::sommeSuite() const {
		//Calculer la somme de puissance d'une suite de 3 ou 4 cartes 
		int somme{ 0 };
		for (int i = 0; i < cartes.size(); i++) {
			somme += cartes[i+1]->puissance;
		}
		return somme;
	}

	bool Combinaison::memeCouleur() const {
		//vrifier si 3 ou 4 cartes sont de mme couleur
		for (int i = 0; i < cartes.size() - 1; i++) {
			if (cartes[i]->couleur != cartes[i+1]->couleur) return false;
		}
		return true;
	}

	bool Combinaison::memePuissance() const {
		//vrifier si 3 ou 4 cartes sont de mme puissance
		for (int i = 0; i < cartes.size() - 1; i++) {
			if (cartes[i+1]->puissance != cartes[i+1]->puissance) return false;
		}
		return true;
	}

	bool Combinaison::isSuite() const {
		//vrifier si 3 ou 4 cartes constituent une suite
		for (int i = 0; i < cartes.size() - 1; i++) {
			if (cartes[i]->puissance + 1 != cartes[i+1]->puissance) return false;
		}
		return true;
	}

	void Combinaison::trierCartes() {
		//Trier 3 ou 4 cartes et retourner le type (brelan, suite...)
		int puiss0{ cartes[0]->puissance };
		int puiss1{ cartes[1]->puissance };
		int puiss2{ cartes[2]->puissance };
		if (cartes.size() == 3) {
			if (puiss0 > puiss2) std::swap(cartes[0], cartes[2]);
			if (puiss0 > puiss1) std::swap(cartes[0], cartes[1]);
			if (puiss1 > puiss2) std::swap(cartes[1], cartes[2]);
		}
		else if (cartes.size() == 4) {
			int puiss3{ cartes[3]->puissance };
			if (puiss0 > puiss1) std::swap(cartes[0], cartes[1]);
			if (puiss2 > puiss3) std::swap(cartes[2], cartes[3]);
			if (puiss0 > puiss2) std::swap(cartes[0], cartes[2]);
			if (puiss1 > puiss3) std::swap(cartes[1], cartes[3]);
			if (puiss1 > puiss2) std::swap(cartes[1], cartes[2]);
		}
		else perror("Erreur fatale, nb_cartes pas == 3 ou 4");
	}

	TypeCombinaison Combinaison::evaluer() {
		//Trier 3 ou 4 cartes et retourner le type (brelan, suite...)
		if (cartes.size() != 3 && cartes.size() != 4) perror("Erreur Fatale. Pas une borne?");

		//Trier les cartes selon ses puissances
		this->trierCartes();

		if (this->memePuissance()) return BRELAN;
		else if (this->memeCouleur()) {
			if (this->isSuite()) return SUITECOULEUR;
			else return COULEUR;
		}
		else if (this->isSuite()) return SUITE;
		else return SOMME;
	}
}