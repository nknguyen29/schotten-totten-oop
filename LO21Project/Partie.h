#pragma once
#include "Joueur.h"
#include "Plateau.h"
#include "Pioche.h"
#include "PiocheTactique.h"

namespace SchottenTotten {
	class Partie {
		Joueur joueur1 = { 1 };
		Joueur joueur2 = { 2 };
		Plateau plateau;
		Pioche pioche;
		PiocheTactique piocheTactique;

	public:
		void dealCartesClan();
		void playCarte(Joueur& joueurActuel, Joueur& joueurAdverse, Borne& borne, int carteIndex);
		void playCarteTactique(Joueur& joueur, Joueur& joueurAdverse, Borne& borne, int carteIndex);
		void askCarteTactique(); //demander si le joueur veut tirer une carte tactique ou pas
		int chooseBorne();
		bool allBorneComplete();

		static void clear_screen();
		static void suspendre();
		void jouer();

		//Carte getCarte(int i, int j, int joueur) { return plateau.getCarte(i, j, joueur); }
		////get carte position borne i+1, numéro j de joueur "joueur".
		void printAll();
	};
}