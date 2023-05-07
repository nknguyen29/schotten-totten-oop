#include "Cartes.h"
#include <iostream>

namespace SchottenTotten {
	void Cartes::addCarte(Carte carte) {
		cartes.push_back(carte);
	}

	size_t Cartes::getCarteCount() const {
		return cartes.size();
	}

	Carte Cartes::getCarte(int index) const {
		return cartes[index];
	}

	Carte& Cartes::setCarte(int index) {
		return cartes[index];
	}

	void Cartes::removeCarte(int index) {
		cartes.erase(cartes.begin() + index);
	}

	void Cartes::printCartes() {
		for (int i = 0; i < cartes.size(); i++) {
			std::cout << i + 1 << ". ";
			cartes[i].print();
		}
	}
}