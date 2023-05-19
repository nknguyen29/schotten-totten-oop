#include "Frontiere.h"
#include <iostream>

namespace SchottenTotten {
    const CarteClan* Frontiere::getCarte(int indexJoueur, int indexBorne, int indexCarte) {
        if (indexBorne > bornes.size()) return nullptr;
        else return bornes[indexBorne].getCarte(indexJoueur, indexCarte);
    }
    void Frontiere::removeCarte(int indexJoueur, int indexBorne, int indexCarte) {
        bornes[indexBorne].removeCarte(indexJoueur, indexCarte);
    }
	bool Frontiere::cinqBornesDispersees() {
		int compteur{ 0 };
		for (int i = 0; i < 9; i++) {
			if (bornes[i].isComplete()) compteur++;
		}
		if (compteur >= 5) return true;
		else return false;
	}
	bool Frontiere::troisBornesAdjacentes() {
		for (int i = 0; i < 7; i++) {
			if (bornes[i].isComplete() && bornes[i+1].isComplete()\
				&& bornes[i + 2].isComplete())
			{ return true; }
		}
		return false;
	}
}