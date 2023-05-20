#include "Frontiere.h"
#include <iostream>

namespace SchottenTotten {
	void Frontiere::getIndicesBornesJoueesUnCote(int indiceJoueur, std::vector<int>& bornesJoueesUnCote) {
		for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++) {
			if (!(this->estBorneVide(indiceJoueur, indiceBorne))) {
				bornesJoueesUnCote.push_back(indiceBorne);
			}
		}
	}
	void Frontiere::getIndicesBornesPasRevendiquees(std::vector<int>& bornesNonRevendiquees) {
		for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++) {
			if (!(this->estBorneRemplie(indiceBorne))) {
				bornesNonRevendiquees.push_back(indiceBorne);
			}
		}
	}
	void Frontiere::getIndicesBornesPasRemplieUnCote(int indiceJoueur, std::vector<int>& getBornesPasRemplieUnCote) {
		for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++) {
			if (!(this->estBorneRemplieUnCote(indiceJoueur, indiceBorne))) {
				getBornesPasRemplieUnCote.push_back(indiceBorne);
			}
		}
	}

    const CarteClan* Frontiere::getCarte(int indexJoueur, int indexBorne, int indexCarte) {
        if (indexBorne > bornes.size()) return nullptr;
        else return bornes[indexBorne].getCarte(indexJoueur, indexCarte);
    }
    void Frontiere::removeCarte(int indexJoueur, int indexBorne, int indexCarte) {
        bornes[indexBorne].removeCarte(indexJoueur, indexCarte);
    }
	int Frontiere::quiGagneCinqBornesDispersees() {
		// retourne 1 si joueur 1 a gagne, 2 si joueur 2 a gagne, et 0 si aucun joueur a gagne
		int compteurNbBornesGagneesJoueur1{ 0 };
		int compteurNbBornesGagneesJoueur2{ 0 };
		for (int i = 0; i < bornes.size(); i++) {
			if (bornes[i].getNumGagnant()==1) compteurNbBornesGagneesJoueur1++;
			else if (bornes[i].getNumGagnant() == 2) compteurNbBornesGagneesJoueur2++;
		}
		if (compteurNbBornesGagneesJoueur1 >= 5) return 1; // joueur 1 a gagne
		else if (compteurNbBornesGagneesJoueur2 >= 5) return 2; // joueur 2 a gagne
		else return 0;
	}
	int Frontiere::quiGagneTroisBornesAdjacentes() {
		// retourne 1 si joueur 1 a gagne, 2 si joueur 2 a gagne, et 0 si aucun joueur a gagne
		for (int i = 0; i < bornes.size()-2; i++) {
			if (bornes[i].getNumGagnant() == bornes[i + 1].getNumGagnant()\
				&& bornes[i + 1].getNumGagnant() == bornes[i + 2].getNumGagnant()) {
				if (bornes[i].getNumGagnant() == 1) return 1;
				else if (bornes[i].getNumGagnant() == 2) return 2;
			}
		}
		return 0;
	}
}