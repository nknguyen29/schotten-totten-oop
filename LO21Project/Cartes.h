#pragma once
#include "Carte.h"
#include <vector>

namespace SchottenTotten {
	class Cartes {
	public:
		std::vector<Carte> cartes;

		void addCarte(Carte carte);
		size_t getCarteCount() const;
		Carte getCarte(int index) const;
		Carte& setCarte(int index);
		void removeCarte(int index);
		void printCartes();

	};

}
