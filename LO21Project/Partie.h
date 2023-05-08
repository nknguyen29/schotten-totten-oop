#pragma once
#include "Joueur.h"
#include "Plateau.h"
#include "Pioche.h"

namespace SchottenTotten {
	class Partie {
		Joueur joueur1 = { "Joueur 1" };
		Joueur joueur2 = { "Joueur 2" };
		Plateau plateau;
		Pioche pioche;
	public:
		void dealCartes();
		void playCarte(Joueur& joueur, Borne& borne, int carteIndex);
		int chooseBorne();
		bool allBorneComplete();

		static void clear_screen();
		static void suspendre();
		void jouer();

		//Carte getCarte(int i, int j, int joueur) { return plateau.getCarte(i, j, joueur); }
		//get carte position borne i+1, numéro j de joueur "joueur".
		void printAll();
	};
}