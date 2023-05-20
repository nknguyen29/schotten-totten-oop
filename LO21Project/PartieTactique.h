#pragma once
#include "Partie.h"

namespace SchottenTotten {
	class PartieTactique : public Partie {
	protected:
		PiocheTactique piocheTactique;
		Defausse defausse;
	public:
		void askCarteTactique(); //demander si le joueur veut tirer une carte tactique ou pas
		void retourCarte_a_Pioche(int indiceCarte); //retourner une carte a la pioche correspondante
		void actionJoker();
		void actionEspion();
		void actionPorteBouclier();
		void actionChasseur();
		void actionStratege();
		void actionBanshee();
		void actionTraitre();
		void gererCarte(int& indiceCurrentBorne, int& indiceCarte) override; //voir si carte jouable sur une borne et la deposer
		//int pass par reference parce qu'on permet joueur a rejouer
		void gererCarteTactique(int& indiceCurrentBorne, int& indiceCarte); 
		//int pass par reference parce qu'on permet joueur a rejouer
		void printInfoPioche() override;
		void lancer() override;
		void printAllBornes() override;
	};
}