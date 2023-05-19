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
	void Partie::gererCarte(int indiceCurrentBorne, int indiceCarte) {
		//D'abord on voit si un joueur peut jouer sur cette borne
		while (frontiere.givenBorneComplete(indiceCurrentBorne) == true) {
			std::cout << "\n!!! CETTE BORNE A ETE REVENDIQUEE! CHOISISSEZ UNE AUTRE !!!\n" << std::endl;
			indiceCurrentBorne = joueurActuel.choisirIndiceBorne();
		}
		while ((joueurActuel.getNumJoueur() == 1 && frontiere.nbCartesAJouerJ1(indiceCurrentBorne) <= 0) \
			|| (joueurActuel.getNumJoueur() == 2 && frontiere.nbCartesAJouerJ2(indiceCurrentBorne) <= 0)) {
			std::cout << "\n!!! VOUS AVEZ DEJA POSES LE NB MAXIMUM DE CARTES AUTORISES! CHOISISSEZ UNE AUTRE !!!\n" << std::endl;
			indiceCurrentBorne = joueurActuel.choisirIndiceBorne();
		}
		const CarteClan* carte = dynamic_cast<const CarteClan*>(joueurActuel.getCarte(indiceCarte));
		frontiere.addCarteClan(indiceCurrentBorne, joueurActuel.getNumJoueur(), carte); //checkpoint2
		joueurActuel.removeCarte(indiceCarte);
	}
	void Partie::lancer() {
		std::cout << "Vous avez choisi la variante par defaut\n";
		suspendre();
		piocheClan.shufflePioche();
		dealCartesClan();
		int indiceCurrentBorne{ 0 };
		int indiceCarte{ 0 };

		while (!frontiere.troisBornesAdjacentes() && !frontiere.cinqBornesDispersees() && piocheClan.getNbCartes()>0) {
			clear_screen();
			printInfoPioche();
			joueurActuel.printCartes();
			indiceCurrentBorne = joueurActuel.choisirIndiceBorne();
			indiceCarte = joueurActuel.choisirIndiceCarte();
			gererCarte(indiceCurrentBorne, indiceCarte);
			if (frontiere.givenBorneComplete(indiceCurrentBorne)) {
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
			std::cout << "\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
			std::cout << "Joueur " << frontiere.getBorne(indiceCurrentBorne)->getNumGagnant() << " a gagne cette borne!" << std::endl;
			std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
			//
			suspendre();
			//
		}
	}
	
	void Partie::printWinner() {
		std::cout << "\n----------------------------------------" << std::endl;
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

		printLine("=======", largeur);
		// print "=======" pour separer les 2 joueurs
		for (int i = 0; i < 9; i++) { 
			if (frontiere.givenBorneComplete(i)) {
				if(frontiere.getNumGagnant(i)==1)
					printLine("\033[48;5;14m\033[38;5;16mJOUER1 \033[0m   ", largeur);
				else if (frontiere.getNumGagnant(i)==2) 
					printLine("\033[48;5;14m\033[38;5;16mJOUER2 \033[0m   ", largeur);
			}
			else printLine("=======", largeur); 
		}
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