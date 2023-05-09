#include "Partie.h"
#include <iostream>
#include <iomanip>

namespace SchottenTotten {
	void Partie::dealCartesClan() {
		while (joueur1.getSize() < 6 && pioche.getSize() > 0) {
			joueur1.addCarte(pioche.back());
			pioche.pop_back();
		}
		while (joueur2.getSize() < 6 && pioche.getSize() > 0) {
			joueur2.addCarte(pioche.back());
			pioche.pop_back();
		}
	}

	void Partie::playCarte(Joueur& joueurActuel, Joueur& joueurAdverse, Borne& borne, int carteIndex) {
		//D'abord on voit si un joueur peut jouer sur cette borne
		if (borne.isComplete() == true) {
			std::cout << "\n!!! CETTE BORNE A ETE REVENDIQUEE! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			return;
		}
		if (   (joueurActuel.getNumJoueur() == 1 && borne.getSizeCombi1() == borne.getNbMaxiCartes()) \
			|| (joueurActuel.getNumJoueur() == 2 && borne.getSizeCombi2() == borne.getNbMaxiCartes()) ) {
			std::cout << "\n!!! VOUS AVEZ DEJA POSES LE NB MAXIMUM DE CARTES AUTORISES! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			suspendre();
			return;
		}
		
		// algo naif : Les cartes tactiques sont tjrs en bas des cartes Clans
		// du coup si l'utilisateur veut acceder a un element qui a un index > que cartes.size() (taille de cartes clan)
		// ça veut dire qu'il veut utiliser des cartes tactiques.
		if (carteIndex >= joueurActuel.getSizeClan() && carteIndex <= joueurActuel.getSize()) {
			playCarteTactique(joueurActuel, joueurAdverse, borne, carteIndex - joueurActuel.getSizeClan());
			return;
		}

		const CarteClan& carte  = *joueurActuel.getCarteClan(carteIndex);
		if (joueurActuel.getNumJoueur() == 1) borne.addCartej1(carte);
		else borne.addCartej2(carte);
		joueurActuel.removeCarte(carteIndex);
	}

	void Partie::playCarteTactique(Joueur& joueurActuel, Joueur& joueurAdverse, Borne& borne, int carteIndex) {
		const CarteTactique& carte = *joueurActuel.getCarteTactique(carteIndex);
		if (joueurActuel.getNbCartesTactiqueJouees() > joueurAdverse.getNbCartesTactiqueJouees()) {
			std::cout << "\n VOUS JOUEZ TROP DE CARTES TACTIQUE! \n";
			std::cout << "Vous ne pouvez jouer au maximum qu’une seule carte Tactique de plus que votre adversaire.\n";
			std::cout << "VOUS PERDEZ VOTRE TOUR\n"; // changer plus tard
			return;
		}
		borne.gererCarteTactique(carte, joueurActuel.getNumJoueur());
		joueurActuel.augNbCartesTactiqueJouees();
		joueurActuel.removeCarteTactique(carteIndex);
		return;
	}

	int Partie::chooseBorne() {
		int daccord{ 1 };
		int currentBorne{ 0 };
		while (daccord != 99) {
			while (daccord < 1 || daccord > 9) {
				std::cout << "Invalide. Retaper a nouveau: ";
				std::cin >> daccord;
			}
			currentBorne = daccord;
			std::cout << "\n|             Borne choisie: " << currentBorne << std::endl;
			currentBorne -= 1; // car currentBorne est un array qui commence par 0 et pas par 1.
			plateau.getBorne(currentBorne).printBorne();
			std::cout << "Si vous etes d'accord avec cette borne, veuillez tapez 99\n";
			std::cout << "sinon tapez la borne que vous voulez consulter : ";
			std::cin >> daccord;
		}
		return currentBorne;
	}
	void Partie::askCarteTactique() {
		int tactiqueOui{ 2 }; //default: attends input de l'utilisateur qui sera 0 ou 1.
		while (tactiqueOui < 0 || tactiqueOui >1) {
			std::cout << "Est-ce que vous voulez tirer une carte de la pioche Tactique?\n";
			std::cout << "Tapez 1 si oui, 0 sinon: ";
			std::cin >> tactiqueOui;
		}
		if (tactiqueOui == 1) {
			// on ajoute a joueur1 tout le temps, car on fait std::swap joueur1 et 2 a chaque tour.
			joueur1.addCarte(piocheTactique.back());
			piocheTactique.pop_back();
		}
		
	}
	bool Partie::allBorneComplete() {
		for (int i = 0; i < 9; i++) {
			if (!plateau.getBorne(i).isComplete()) return false;
		}
		return true;
	}
	void Partie::jouer() {
		pioche.shufflePioche();
		piocheTactique.shufflePioche();
		
		dealCartesClan();
		int currentJoueur{ 1 };
		int currentBorne{ 0 };

		while (pioche.getSize() > 0 || !allBorneComplete()) {

			clear_screen();
			std::cout << "=================================================================\n";
			std::cout << "Bienvenue au Schotten-Totten!\n";
			//
			//printAll();
			//
			std::cout << "Pioche : " << pioche.getSize() << " cartes restantes." << std::endl;
			std::cout << "Pioche de Cartes Tactique : " << piocheTactique.getSize() << " cartes restantes." << std::endl;
			std::cout << "C'est le tour du joueur " << joueur1.getNumJoueur() << std::endl;

			currentBorne = chooseBorne();

			std::cout << "Nombre de cartes sur vos mains " << joueur1.getSize() << std::endl;
			std::cout << "Cartes: " << std::endl;
			joueur1.printCartes();

			int carteIndex = 0;
			do {
				std::cout << "Choisissez une carte pour jouer:  ";
				std::cin >> carteIndex;
				carteIndex--; //car c'est un array qui commence par 0 et pas par 1.
			} while (carteIndex < 0 || carteIndex >= joueur1.getSize());

			playCarte(joueur1, joueur2, plateau.getBorne(currentBorne), carteIndex);

			if (plateau.getBorne(currentBorne).isComplete()) {
				Joueur* gagnantBorne = nullptr;
				if (plateau.getBorne(currentBorne).quiGagne() == currentJoueur)  gagnantBorne = &joueur1;
				// car joueur 1 est le premier qui joue.
				else gagnantBorne = &joueur2;

				if (gagnantBorne != nullptr) {
					gagnantBorne->augScore();
					plateau.getBorne(currentBorne).setNumGagnant(gagnantBorne->getNumJoueur());
					plateau.getBorne(currentBorne).printBorne();
					std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
					std::cout << "Joueur " << plateau.getBorne(currentBorne).getNumGagnant() << " a gagne cette borne!" << std::endl;
					std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
					suspendre();

				}
			}

			askCarteTactique();
			dealCartesClan();

			/// changer le joueur
			std::swap(joueur1, joueur2);
			currentJoueur = (currentJoueur == 1) ? 2 : 1;
		}

		std::cout << "----------------------------------------" << std::endl;
		std::cout << "Final Scores: " << std::endl;
		std::cout << "Joueur " << joueur1.getNumJoueur() << ": " << joueur1.getScore() << std::endl;
		std::cout << "Joueur " << joueur2.getNumJoueur() << ": " << joueur2.getScore() << std::endl;
		pioche.shufflePioche();
	}

	void Partie::clear_screen() {
		//pour nettoyer la console
#ifdef _WIN32
		std::system("cls");
#else //POSIX
		std::system("clear");
#endif
	}

	void Partie::suspendre() {
		//pour "appuyer sur n'importe quel bouton pour continuer"
#ifdef _WIN32
		std::system("pause");
#else //POSIX
		std::system("read");
#endif
	}

	template<typename T> void printLine(T t, const int& largeur)
	{
		char separator = ' ';
		std::cout << std::left << std::setw(largeur) << std::setfill(separator) << t;
	}
	void Partie::printAll() {
		int largeur = 10;
		printLine("       ", largeur);
		printLine("BORNE 1", largeur);
		printLine("BORNE 2", largeur);
		printLine("BORNE 3", largeur);
		printLine("BORNE 4", largeur);
		printLine("BORNE 5", largeur);
		printLine("BORNE 6", largeur);
		printLine("BORNE 7", largeur);
		printLine("BORNE 8", largeur);
		printLine("BORNE 9", largeur);
		std::cout << std::endl;
	}
}