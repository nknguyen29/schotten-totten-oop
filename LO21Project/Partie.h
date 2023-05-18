#pragma once
#include "Joueur.h"
#include "Frontiere.h"
#include "PiocheClan.h"
#include "PiocheTactique.h"

namespace SchottenTotten {
	class Partie {
	protected: //debug
		Joueur joueurActuel = { 1 }; // le premier joueur qui joue
		Joueur joueurAdverse = { 2 };
		int nombreDeCartesChaqueJoueur{ 6 }; 
		Frontiere frontiere;
		PiocheClan piocheClan;
	public:
		void dealCartesClan();
		bool allBorneComplete();
		virtual void retourCarte_a_Pioche(int indiceCarte); //retourner une carte a la pioche correspondante
		int choisirCarteDepuisBorne(int indiceBorne);

		virtual void playCarte(Borne* borne, int indiceCarte);
		static void clear_screen();
		static void suspendre();
		void quandBorneRemplie(int indiceCurrentBorne, int currentJoueur);
		virtual void printInfoPioche();
		void printWinner();
		virtual void lancer();
		template<typename T> void printLine(T t, const int& largeur);
		virtual void printAll();
	};
}