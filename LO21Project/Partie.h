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
		Joueur joueur1 = { 1 }; // le premier joueur qui joue
		Joueur joueur2 = { 2 };
		int nombreDeCartesChaqueJoueur{ 6 }; 
		Frontiere frontiere;
		PiocheClan piocheClan;
	public:
		void dealCartesClan();
		virtual void gererCarte(int& indiceCurrentBorne, int& indiceCarte, int indiceJoueur); //voir si carte jouable sur une borne et la deposer
		//int pass par reference parce qu'on permet joueur a rejouer
		void setStrategieJoueur(int indiceJoueur, StrategieJoueur* strat) {
			if (indiceJoueur == 1) joueur1.setStrategieJoueur(strat);
			else if (indiceJoueur == 2) joueur2.setStrategieJoueur(strat);
		}
		void quandBorneRemplie(int indiceCurrentBorne); //quand une borne est remplie et pret a etre reclamee
		virtual void printInfoPioche();
		void printWinner();
		virtual void lancer();
		virtual void printAllBornes();
		static void clear_screen();
		static void suspendre();
	};
}