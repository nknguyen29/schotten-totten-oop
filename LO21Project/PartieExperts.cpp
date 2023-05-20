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
		while (true) {
			if (frontiere.quiGagneTroisBornesAdjacentes() || frontiere.quiGagneCinqBornesDispersees() || piocheClan.getNbCartes() <= 0) {
				//condition sur piocheClan a enlever apres debuggage
				break;
			}
			clear_screen();
			printAllBornes();
			printInfoPioche();
			joueurActuel.printCartes();
			indiceCurrentBorne = joueurActuel.choisirIndiceBorne();
			indiceCarte = joueurActuel.choisirIndiceCarte();
			// on met quandBorneRemplie() avant gererCarte()
			if (frontiere.getBorne(indiceCurrentBorne)->isComplete()) {
				quandBorneRemplie(indiceCurrentBorne, joueurActuel.getNumJoueur());
			}
			gererCarte(indiceCurrentBorne, indiceCarte);
			// on a deplace quandBorneRemplie()
			askCarteTactique();
			dealCartesClan();
			/// changer le joueur
			std::swap(joueurActuel, joueurAdverse);
		}
		printWinner();
	}
}