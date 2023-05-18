#include "Partie.h"
#include <iostream>
#include <iomanip>
#include <string>

namespace SchottenTotten {
	void Partie::printInfoPioche() {
		printAll();
		std::cout << "\nPioche de Cartes Clan : " << piocheClan.getNbCartes() << " cartes restantes.\n";
		std::cout << "C'EST LE TOUR DU JOUEUR " << joueurActuel.getNumJoueur() << std::endl;
	}
	void Partie::dealCartesClan() {
		if (piocheClan.getNbCartes() <= 0) {
			std::cout << "Il ne reste plus de cartes dans la pioche Clan.";
			return;
		}
		else {
			while (joueurActuel.getNbCartes() < nombreDeCartesChaqueJoueur) {
				joueurActuel.addCarte(piocheClan.piocher()); //checkpoint
			}
			while (joueurAdverse.getNbCartes() < nombreDeCartesChaqueJoueur) {
				joueurAdverse.addCarte(piocheClan.piocher()); //checkpoint
			}
		}
	}
	void Partie::retourCarte_a_Pioche(int indiceCarte) {
		if (indiceCarte < joueurActuel.getNbClan()) {
			const CarteClan* carte = dynamic_cast<const CarteClan*>(joueurActuel.getCarte(indiceCarte));
			piocheClan.addToPioche(carte); // checkpoint1
			joueurActuel.removeCarte(indiceCarte);
		}
		else std::cout << "Erreur: acceder a un element out of range?" << std::endl;
		return;

	}
	int Partie::choisirCarteDepuisBorne(int indiceBorne) {
		int indiceCarte{ 0 };
		frontiere.getBorne(indiceBorne)->printBorne();
		do {
			std::cout << "Choisissez une carte:  ";
			std::cin >> indiceCarte;
			indiceCarte--; //car c'est un enum qui commence par 0 et pas par 1.
		} while (indiceCarte < 0 || indiceCarte >= frontiere.getBorne(indiceBorne)->getNbMaxiCartes()+2); //changer plus tard
		return indiceCarte;
	}
	void Partie::playCarte(Borne* borne, int indiceCarte) {
		//D'abord on voit si un joueur peut jouer sur cette borne
		if (borne->isComplete() == true) {
			std::cout << "\n!!! CETTE BORNE A ETE REVENDIQUEE! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			suspendre();
			return;
		}
		if (   (joueurActuel.getNumJoueur() == 1 && borne->getNbCartesCombi1() == borne->getNbMaxiCartes()) \
			|| (joueurActuel.getNumJoueur() == 2 && borne->getNbCartesCombi2() == borne->getNbMaxiCartes()) ) {
			std::cout << "\n!!! VOUS AVEZ DEJA POSES LE NB MAXIMUM DE CARTES AUTORISES! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			suspendre();
			return;
		}
		const CarteClan* carte = dynamic_cast<const CarteClan*>(joueurActuel.getCarte(indiceCarte));
		borne->addCarteClan(joueurActuel.getNumJoueur(), carte); //checkpoint2
		joueurActuel.removeCarte(indiceCarte);
	}
	bool Partie::allBorneComplete() {
		for (int i = 0; i < 9; i++) {
			if (!frontiere.getBorne(i)->isComplete()) return false;
		}
		return true;
	}
	void Partie::lancer() {
		std::cout << "Vous avez choisi la variante par defaut\n";
		suspendre();
		piocheClan.shufflePioche();
		dealCartesClan();
		int indiceCurrentBorne{ 0 };
		int indiceCarte{ 0 };

		while (piocheClan.getNbCartes() > 0 || !allBorneComplete()) {
			clear_screen();
			printInfoPioche();
			indiceCurrentBorne = joueurActuel.choisirIndiceBorne();
			indiceCarte = joueurActuel.choisirIndiceCarte();
			playCarte(frontiere.getBorne(indiceCurrentBorne), indiceCarte);
			if (frontiere.getBorne(indiceCurrentBorne)->isComplete()) {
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
		if (frontiere.getBorne(indiceCurrentBorne)->quiGagne() == currentJoueur)  gagnantBorne = &joueurActuel;
		else gagnantBorne = &joueurAdverse;
		if (gagnantBorne != nullptr) {
			gagnantBorne->augScore();
			frontiere.getBorne(indiceCurrentBorne)->setNumGagnant(gagnantBorne->getNumJoueur());
			frontiere.getBorne(indiceCurrentBorne)->printBorne();
			std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
			std::cout << "Joueur " << frontiere.getBorne(indiceCurrentBorne)->getNumGagnant() << " a gagne cette borne!" << std::endl;
			std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
			suspendre();
		}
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
	template<typename T> void Partie::printLine(T t, const int& largeur)
	{
		char separator = ' ';
		std::cout << std::left << std::setw(largeur) << std::setfill(separator) << t;
	}
	void Partie::printAll() {
		char separator = ' ';
		int largeur = 10;
		// Print "BORNE 1..."
		printLine("       ", largeur);
		for (int i = 1; i <= 9; i++) {
			std::string str{ "BORNE " };
			str += std::to_string(i); // pour print "BORNE 1"
			printLine(str, largeur);
		}
		std::cout << std::endl;

		// Print chaque ligne de joueur 1
		for (int indiceCarte = 0; indiceCarte < 3; indiceCarte++) {
			std::string str{ "CARTE " };
			str += std::to_string(indiceCarte +1); // pour print "CARTE 1"
			printLine(str, largeur);
				for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++) {
					std::cout << std::setw(largeur) << std::left << std::setfill(separator) << *frontiere.getCarte(1, indiceBorne, indiceCarte);
				}
				std::cout << std::endl;
			}

		// print "=======" pour separer les 2 joueurs
		for (int i = 1; i <= 10; i++) { printLine("=======", largeur); }
		std::cout << std::endl;

		// Print chaque ligne de joueur 2
		for (int indiceCarte = 0; indiceCarte < 3; indiceCarte++) {
			std::string str{ "CARTE " };
			str += std::to_string(indiceCarte + 1); // pour print "CARTE 1"
			printLine(str, largeur);
			for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++) {
				std::cout << std::setw(largeur) << std::left << std::setfill(separator) << *frontiere.getCarte(2, indiceBorne, indiceCarte);
			}
			std::cout << std::endl;
		}
	}
}