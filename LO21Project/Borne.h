#pragma once
#include "Combinaison.h"
#include "Carte.h"
//factory?

namespace SchottenTotten {
	class Borne {
		Combinaison combinaison_j1;
		Combinaison combinaison_j2;
		std::vector<const CarteTactique*> cartesTactique_j1;
		std::vector<const CarteTactique*> cartesTactique_j2;
		int numGagnant{ 0 }; // "1" ou "2" pour joueur 1 ou 2.
		int nbMaxiCartes{ 3 };// nombre de cartes quil faut poser sur
						   //cette borne(3 par dfaut, ou 4 si Combat de Boue)
		bool ColinMaillard{ false }; //additionnez uniquement la valeur des cartes jouees sur cette borne,
							//sans tenir compte des eventuelles combinaisons
	public:
		bool isComplete() const;
		void printBorne() const;

		void setNumGagnant(int num) { numGagnant = num; } // "1" ou "2" pour joueur 1 ou 2.
		int getNumGagnant() const { return numGagnant; }
		int getNbMaxiCartes() const { return nbMaxiCartes; }
		size_t getNbCartesCombi1() const { return combinaison_j1.getNbCartes(); }
		size_t getNbCartesCombi2() const { return combinaison_j2.getNbCartes(); }

		int nbCartesAJouerJ1() const { return nbMaxiCartes - combinaison_j1.getNbCartes(); }
		int nbCartesAJouerJ2() const { return nbMaxiCartes - combinaison_j2.getNbCartes(); }
		const CarteClan* getCarte(int indexJoueur, int indexCarte);
		void removeCarte(int indexJoueur, int indexCarte);
		void addCarteClan(int indexJoueur, const CarteClan* carte);
		void addCarteTactique(int indexJoueur, const CarteTactique* carte);
		bool statusColinMaillard() const { return ColinMaillard; }
		void activerColinMaillard() { ColinMaillard = true; }
		void desactiverColinMaillard() { ColinMaillard = false; }
		void activerCombatDeBoue() { nbMaxiCartes = 4; }
		void desactiverCombatDeBoue() { nbMaxiCartes = 3; }

		int quiGagne();

	};

}