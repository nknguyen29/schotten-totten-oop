#pragma once
#include "Combinaison.h"
#include "CarteTactique.h"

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
		size_t getSizeCombi1() const { return combinaison_j1.getSize(); }
		size_t getSizeCombi2() const { return combinaison_j2.getSize(); }

		const CarteClan& getCarte(int indexJoueur, int indexCarte);
		void removeCarte(int indexCarte, int indexJoueur);
		int quiGagne();
		void addCartej1(const CarteClan& carte);
		void addCartej2(const CarteClan& carte);

		void addCarteTactiquej1(const CarteTactique& carte);
		void addCarteTactiquej2(const CarteTactique& carte);

		int choisirCouleur();
		int choisirPuissance();
		void actionJoker(int numJoueur);
		void actionEspion(int numJoueur);
		void actionPorteBouclier(int numJoueur);

		void gererCarteTactique(const CarteTactique& carte, int numJoueur);

	};

}