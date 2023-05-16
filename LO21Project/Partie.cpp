#include "Partie.h"
#include <iostream>
#include <iomanip>

namespace SchottenTotten {
	void Partie::dealCartesClan() {
		if (piocheClan.getSize() <= 0) {
			std::cout << "Il ne reste plus de cartes dans la pioche Clan.";
			return;
		}
		else {
			while (joueurActuel.getSize() < nombreDeCartesChaqueJoueur) {
				joueurActuel.addCarte(piocheClan.piocher());
			}
			while (joueurAdverse.getSize() < nombreDeCartesChaqueJoueur) {
				joueurAdverse.addCarte(piocheClan.piocher());
			}
		}
	}
	void Partie::retourCarte_a_Pioche(int indiceCarte) {
		if (indiceCarte < joueurActuel.getSizeClan()) {
			const CarteClan& carte = *joueurActuel.getCarteClan(indiceCarte);
			piocheClan.addToPioche(carte);
			joueurActuel.removeCarte(indiceCarte);
		}
		else std::cout << "Erreur: acceder a un element out of range?" << std::endl;
		return;

	}
	int Partie::choisirIndiceCarte() {
		int indiceCarte{ 0 };
		joueurActuel.printCartes();
		do {
			std::cout << "Choisissez une carte:  ";
			std::cin >> indiceCarte;
			indiceCarte--; //car c'est un enum qui commence par 0 et pas par 1.
		} while (indiceCarte < 0 || indiceCarte >= joueurActuel.getSize());
		return indiceCarte;
	}
	int Partie::choisirCarteDepuisBorne(int indiceBorne) {
		int indiceCarte{ 0 };
		frontiere.getBorne(indiceBorne).printBorne();
		do {
			std::cout << "Choisissez une carte:  ";
			std::cin >> indiceCarte;
			indiceCarte--; //car c'est un enum qui commence par 0 et pas par 1.
		} while (indiceCarte < 0 || indiceCarte >= frontiere.getBorne(indiceBorne).getNbMaxiCartes()+2); //changer plus tard
		return indiceCarte;
	}
	void Partie::playCarte(Borne& borne, int indiceCarte) {
		//D'abord on voit si un joueur peut jouer sur cette borne
		if (borne.isComplete() == true) {
			std::cout << "\n!!! CETTE BORNE A ETE REVENDIQUEE! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			suspendre();
			return;
		}
		if (   (joueurActuel.getNumJoueur() == 1 && borne.getSizeCombi1() == borne.getNbMaxiCartes()) \
			|| (joueurActuel.getNumJoueur() == 2 && borne.getSizeCombi2() == borne.getNbMaxiCartes()) ) {
			std::cout << "\n!!! VOUS AVEZ DEJA POSES LE NB MAXIMUM DE CARTES AUTORISES! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			suspendre();
			return;
		}
		const CarteClan& carte  = *joueurActuel.getCarteClan(indiceCarte);
		borne.addCarteClan(joueurActuel.getNumJoueur(), carte);
		joueurActuel.removeCarte(indiceCarte);
	}
	bool Partie::allBorneComplete() {
		for (int i = 0; i < 9; i++) {
			if (!frontiere.getBorne(i).isComplete()) return false;
		}
		return true;
	}
	void Partie::jouer() {
		std::cout << "Vous avez choisi la variante par defaut\n";
		suspendre();
		piocheClan.shufflePioche();
		dealCartesClan();
		int indiceCurrentBorne{ 0 };
		int indiceCarte{ 0 };
		while (piocheClan.getSize() > 0 || !allBorneComplete()) {
			clear_screen();
			printInfoPioche();
			indiceCurrentBorne = frontiere.choisirBorne();
			indiceCarte = choisirIndiceCarte();
			playCarte(frontiere.getBorne(indiceCurrentBorne), indiceCarte);
			if (frontiere.getBorne(indiceCurrentBorne).isComplete()) {
				quandBorneRemplie(indiceCurrentBorne, joueurActuel.getNumJoueur() );
			}
			dealCartesClan();

			/// changer le joueur
			std::swap(joueurActuel, joueurAdverse);
		}
		printWinner();
	}

	void Partie::quandBorneRemplie(int indiceCurrentBorne, int currentJoueur) {
		Joueur* gagnantBorne = nullptr;
		if (frontiere.getBorne(indiceCurrentBorne).quiGagne() == currentJoueur)  gagnantBorne = &joueurActuel;
		else gagnantBorne = &joueurAdverse;
		if (gagnantBorne != nullptr) {
			gagnantBorne->augScore();
			frontiere.getBorne(indiceCurrentBorne).setNumGagnant(gagnantBorne->getNumJoueur());
			frontiere.getBorne(indiceCurrentBorne).printBorne();
			std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
			std::cout << "Joueur " << frontiere.getBorne(indiceCurrentBorne).getNumGagnant() << " a gagne cette borne!" << std::endl;
			std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
			suspendre();
		}
	}
	void Partie::printInfoPioche() {
		std::cout << "=================================================================\n";
		//
		//printAll();
		//
		std::cout << "Pioche de Cartes Clan : " << piocheClan.getSize() << " cartes restantes.\n";
		std::cout << "C'EST LE TOUR DU JOUEUR " << joueurActuel.getNumJoueur() << std::endl;
	}
	void Partie::printWinner() {
		std::cout << "----------------------------------------" << std::endl;
		std::cout << "Final Scores: " << std::endl;
		std::cout << "Joueur " << joueurActuel.getNumJoueur() << ": " << joueurActuel.getScore() << std::endl;
		std::cout << "Joueur " << joueurAdverse.getNumJoueur() << ": " << joueurAdverse.getScore() << std::endl;
		piocheClan.shufflePioche();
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
	//template<typename T> void printLine(T t, const int& largeur)
	//{
	//	char separator = ' ';
	//	std::cout << std::left << std::setw(largeur) << std::setfill(separator) << t;
	//}
	//void Partie::printAll() {
	//	int largeur = 10;
	//	printLine("       ", largeur);
	//	printLine("BORNE 1", largeur);
	//	printLine("BORNE 2", largeur);
	//	printLine("BORNE 3", largeur);
	//	printLine("BORNE 4", largeur);
	//	printLine("BORNE 5", largeur);
	//	printLine("BORNE 6", largeur);
	//	printLine("BORNE 7", largeur);
	//	printLine("BORNE 8", largeur);
	//	printLine("BORNE 9", largeur);
	//	std::cout << std::endl;
	//}
}