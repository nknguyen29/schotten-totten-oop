#include <iostream>
#include <iomanip>
#include "PartieExperts.h"
namespace SchottenTotten {
	void PartieExperts::lancer() {
		std::cout << "Vous avez choisi la variante Experts. Vous ne pouvez revendiquer une Borne qu'au debut de votre tour.\n";
		nombreDeCartesChaqueJoueur = 7;
		suspendre();
		piocheClan.shufflePioche();
		piocheTactique.shufflePioche();
		dealCartesClan();
		int indiceCurrentBorne{ 0 };
		int indiceCarte{ 0 };
		while (piocheClan.getNbCartes() > 0 || !allBorneComplete()) {
			clear_screen();
			printInfoPioche();
			indiceCurrentBorne = frontiere.choisirBorne();
			indiceCarte = joueurActuel.choisirIndiceCarte();
			// on met quandBorneRemplie() avant playCarte()
			if (frontiere.getBorne(indiceCurrentBorne)->isComplete()) {
				quandBorneRemplie(indiceCurrentBorne, joueurActuel.getNumJoueur());
			}
			playCarte(frontiere.getBorne(indiceCurrentBorne), indiceCarte);
			// on a deplace quandBorneRemplie()
			askCarteTactique();
			dealCartesClan();
			/// changer le joueur
			std::swap(joueurActuel, joueurAdverse);
		}
		printWinner();
	}
}