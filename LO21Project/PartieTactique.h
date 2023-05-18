#pragma once
#include "Partie.h"

namespace SchottenTotten {
	class PartieTactique : public Partie {
	protected:
		PiocheTactique piocheTactique;
	public:
		void askCarteTactique(); //demander si le joueur veut tirer une carte tactique ou pas
		void retourCarte_a_Pioche(int indiceCarte); //retourner une carte a la pioche correspondante
		void actionChasseur();
		void actionStratege();
		void actionBanshee();
		void actionTraitre();
		void playCarte(Borne* borne, int indiceCarte) override;
		void playCarteTactique(Borne* borne, int indiceCarte);
		void printInfoPioche() override;
		void lancer() override;
		void printAll() override;
	};
}