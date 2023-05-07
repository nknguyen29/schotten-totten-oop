#include "ListeCartes.h"
#include <iostream>

namespace SchottenTotten {
	void ListeCartes::addCarte(Carte carte) {
		cartes.push_back(carte);
	}

	size_t ListeCartes::getCarteCount() const {
		return cartes.size();
	}

	Carte ListeCartes::getCarte(int index) const {
		return cartes[index];
	}

	Carte& ListeCartes::setCarte(int index) {
		return cartes[index];
	}

	void ListeCartes::removeCarte(int index) {
		cartes.erase(cartes.begin() + index);
	}

	void ListeCartes::printCartes() {
		for (int i = 0; i < cartes.size(); i++) {
			std::cout << i + 1 << ". ";
			cartes[i].print();
		}
	}
}