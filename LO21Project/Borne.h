#pragma once
#include "Combinaison.h"

namespace SchottenTotten {
	class Borne {
		Combinaison combinaison_j1;
		Combinaison combinaison_j2;
		int numGagnant{ 0 };
		int nbMaxiCartes{ 3 };// nombre de cartes quil faut poser sur
						   //cette borne(3 par dfaut, ou 4 si Combat de Boue)
	public:
		bool isComplete() const;
		void printBorne() const;

		void setNumGagnant(int name) { numGagnant = name; } // 1 ou 2 pour joueur 1 ou 2.
		int quiGagne();

		int getNumGagnant() const { return numGagnant; }
		int getNbMaxiCartes() const { return nbMaxiCartes; }

		size_t getSizeCombi1() const { return combinaison_j1.getSize(); }
		size_t getSizeCombi2() const { return combinaison_j2.getSize(); }

		Combinaison& getCombi1() { return combinaison_j1; }
		Combinaison& getCombi2() { return combinaison_j2; }

	};

}