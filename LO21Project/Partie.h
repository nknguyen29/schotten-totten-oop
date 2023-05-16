#pragma once
#include "Joueur.h"
#include "Frontiere.h"
#include "PiocheClan.h"
#include "PiocheTactique.h"

namespace SchottenTotten {
	class Partie {
	protected:
		Joueur joueurActuel = { 1 }; // le premier joueur qui joue
		Joueur joueurAdverse = { 2 };
		int nombreDeCartesChaqueJoueur{ 6 }; 
		Frontiere frontiere;
		PiocheClan piocheClan;
	public:
		void dealCartesClan();
		bool allBorneComplete();
		virtual void retourCarte_a_Pioche(int indiceCarte); //retourner une carte a la pioche correspondante
		int choisirIndiceCarte();
		int choisirCarteDepuisBorne(int indiceBorne);

		virtual void playCarte(Borne& borne, int indiceCarte);
		static void clear_screen();
		static void suspendre();
		void quandBorneRemplie(int indiceCurrentBorne, int currentJoueur);
		virtual void printInfoPioche();
		void printWinner();
		virtual void jouer();


		//Partie() = default;
		//Partie(int choixVari) : variante(choixVari) {} //prend "1" ou "2" comme normale ou Tactique.
		//Carte getCarte(int i, int j, int joueur) { return frontiere.getCarte(i, j, joueur); }
		////get carte position borne i+1, numéro j de joueur "joueur".
		//void printAll();
	};
}