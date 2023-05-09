#pragma once
#include "Joueur.h"
#include "Plateau.h"
#include "Pioche.h"
#include "PiocheTactique.h"

namespace SchottenTotten {
	class Partie {
		Joueur joueurActuel = { 1 }; //le premier joueur qui joue
		Joueur joueurAdverse = { 2 };
		Plateau plateau;
		Pioche pioche;
		PiocheTactique piocheTactique;

	public:
		void dealCartesClan();
		void askCarteTactique(); //demander si le joueur veut tirer une carte tactique ou pas
		bool allBorneComplete();

		void retourCarte_a_Pioche(int carteIndex); //retourner une carte a la pioche correspondante
		int choisirCarteIndex();
		int choisirCarteDepuisBorne(int indexBorne);
		void actionChasseur();
		void actionStratege();
		void actionBanshee();
		void actionTraitre();
		void playCarte(Borne& borne, int carteIndex);
		void playCarteTactique(Borne& borne, int carteIndex);
		
		static void clear_screen();
		static void suspendre();
		void jouer();

		//Carte getCarte(int i, int j, int joueur) { return plateau.getCarte(i, j, joueur); }
		////get carte position borne i+1, numéro j de joueur "joueur".
		void printAll();
	};
}