#pragma once
#include "outils.h"
#include "Joueur.h"
#include "Frontiere.h"
#include "PiocheClan.h"
#include "PiocheTactique.h"
#include "StrategieJoueur.h"
#include "Defausse.h"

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
		virtual void retourCarte_a_Pioche(int indiceCarte); //retourner une carte a la pioche correspondante
		virtual void gererCarte(int& indiceCurrentBorne, int& indiceCarte); //voir si carte jouable sur une borne et la deposer
		//int pass par reference parce qu'on permet joueur a rejouer
		void setStrategieJoueur(int indiceJoueur, StrategieJoueur* strat) {
			if (indiceJoueur == 1) joueurActuel.setStrategieJoueur(strat);
			else if (indiceJoueur == 2) joueurAdverse.setStrategieJoueur(strat);
		}
		void quandBorneRemplie(int indiceCurrentBorne, int currentJoueur); //quand une borne est remplie et pret a etre reclamee
		virtual void printInfoPioche();
		void printWinner();
		virtual void lancer();
		template<typename T> void printLine(T t, const int& largeur);
		virtual void printAllBornes();
		static void clear_screen();
		static void suspendre();
	};
}