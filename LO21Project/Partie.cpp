#include "Partie.h"
#include <iostream>
#include <iomanip>

namespace SchottenTotten {
	void Partie::dealCartesClan() {
		if (pioche.getSize() <= 0) {
			std::cout << "Il ne reste plus de cartes dans la pioche Clan.";
			return;
		}
		else {
			while (joueurActuel.getSize() < nombreDeCartesChaqueJoueur) {
				joueurActuel.addCarte(pioche.back());
				pioche.pop_back();
			}
			while (joueurAdverse.getSize() < nombreDeCartesChaqueJoueur) {
				joueurAdverse.addCarte(pioche.back());
				pioche.pop_back();
			}
		}
	}
	void Partie::retourCarte_a_Pioche(int carteIndex) {
		// algo naif : Les cartes tactiques sont tjrs en bas des cartes Clans
		// du coup si l'utilisateur veut acceder a un element qui a un index > que cartes.size() (taille de cartes clan)
		// ça veut dire qu'il veut utiliser des cartes tactiques.
		if (carteIndex >= joueurActuel.getSizeClan() && carteIndex <= joueurActuel.getSize()) {
			//carte Tactique
			const CarteTactique& carte = *joueurActuel.getCarteTactique(carteIndex - joueurActuel.getSizeClan());
			piocheTactique.addToPioche(carte);
			joueurActuel.removeCarteTactique(carteIndex - joueurActuel.getSizeClan());
			return;
		}
		// sinon carte Clan
		else if (carteIndex < joueurActuel.getSizeClan()) {
			const CarteClan& carte = *joueurActuel.getCarteClan(carteIndex);
			pioche.addToPioche(carte);
			joueurActuel.removeCarte(carteIndex);
		}
		else std::cout << "Erreur: acceder a un element out of range?" << std::endl;
		return;

	}

	int Partie::choisirCarteIndex() {
		int carteIndex{ 0 };
		joueurActuel.printCartes();
		do {
			std::cout << "Choisissez une carte:  ";
			std::cin >> carteIndex;
			carteIndex--; //car c'est un enum qui commence par 0 et pas par 1.
		} while (carteIndex < 0 || carteIndex >= joueurActuel.getSize());
		return carteIndex;
	}

	int Partie::choisirCarteDepuisBorne(int indexBorne) {
		int carteIndex{ 0 };
		plateau.getBorne(indexBorne).printBorne();
		do {
			std::cout << "Choisissez une carte:  ";
			std::cin >> carteIndex;
			carteIndex--; //car c'est un enum qui commence par 0 et pas par 1.
		} while (carteIndex < 0 || carteIndex >= plateau.getBorne(indexBorne).getNbMaxiCartes()+2); //changer plus tard
		return carteIndex;
	}

	void Partie::actionChasseur() {
		std::cout << "Chasseur: piochez trois cartes. Renvoyez deux d'entre eux.\n";
		int choix{ 0 };
		while (choix < 1 || choix > 4) {
			std::cout << "Choisissez: \n";
			std::cout << "1. Piochez 3 cartes Clan.\n";
			std::cout << "2. Piochez 2 cartes Clan et 1 cartes Tactique.\n";
			std::cout << "3. Piochez 1 carte Clan et 2 cartes Tactique.\n";
			std::cout << "4. Piochez 3 cartes Tactiques\n";
			std::cout << "Votre choix: ";
			std::cin >> choix;
		}
		//Etape 1: piochez 3 cartes
		switch (choix) {
		case 1:
			for (int i = 0; i < 3; i++) {
				joueurActuel.addCarte(pioche.back());
				pioche.pop_back();
			}

			for (int i = 0; i < 2; i++) {
				int index = choisirCarteIndex();
				retourCarte_a_Pioche(index);
			}
			break;
		case 2:
			for (int i = 0; i < 2; i++) {
				joueurActuel.addCarte(pioche.back());
				pioche.pop_back();
			}
			joueurActuel.addCarte(piocheTactique.back());
			piocheTactique.pop_back();

			for (int i = 0; i < 2; i++) {
				int index = choisirCarteIndex();
				retourCarte_a_Pioche(index);
			}
			break;
		case 3:
			joueurActuel.addCarte(pioche.back());
			pioche.pop_back();
			for (int i = 0; i < 2; i++) {
				joueurActuel.addCarte(piocheTactique.back());
				piocheTactique.pop_back();
			}

			for (int i = 0; i < 2; i++) {
				int index = choisirCarteIndex();
				retourCarte_a_Pioche(index);
			}
			break;
		case 4:
			for (int i = 0; i < 3; i++) {
				joueurActuel.addCarte(piocheTactique.back());
				piocheTactique.pop_back();
			}

			for (int i = 0; i < 2; i++) {
				int index = choisirCarteIndex();
				retourCarte_a_Pioche(index);
			}
			break;
		}
		

	}
	void Partie::actionStratege() {
		std::cout << "Stratege: choisissez une carte Clan de votre cote. Vous pouvez la deplacer / la defausser\n";
		int indexJoueur{ joueurActuel.getNumJoueur() };
		int indexBorne{ plateau.choisirBorne()};
		int indexCarte{ choisirCarteDepuisBorne(indexBorne) };
		std::cout << "\n=================================================\n";
		std::cout << "||        Prenez une carte de VOTRE COTE       ||";
		std::cout << "\n=================================================\n" << std::endl;
		const CarteClan& carte = plateau.getCarte(indexJoueur, indexBorne, indexCarte);
		std::cout << "Vous avez pris la carte " << carte.getPuissance() << " " << carte.getCouleur() << std::endl;
		std::cout << "Vous voulez la deplacer ou? \n";
		std::cout << "1. Dans une autre borne\n";
		std::cout << "2. Dans la poubelle\n";
		int choix{ 0 };
		std::cin >> choix;
		if (choix == 1) {
			int indexBorne2{ plateau.choisirBorne() };
			if (indexJoueur == 1) plateau.getBorne(indexBorne2).addCartej1(carte);
			// changer plus tard: fonction addCartej1 -> addCarteClan(int indexJoueur).
			else plateau.getBorne(indexBorne2).addCartej1(carte);
		}
		plateau.removeCarte(indexJoueur, indexBorne, indexCarte);
	}
	void Partie::actionBanshee() {
		std::cout << "Banshee: choisissez une carte Clan du cote adverse. Vous pouvez la defausser\n";
		int indexJoueur{ joueurActuel.getNumJoueur() };
		int indexAdverse = (indexJoueur == 1) ? 2 : 1;
		int indexBorne{ plateau.choisirBorne() };
		std::cout << "\n=================================================\n";
		std::cout << "|| Prenez une carte du cote de VOTRE ADVERSAIRE ||";
		std::cout << "\n=================================================\n" << std::endl;
		int indexCarte{ choisirCarteDepuisBorne(indexBorne) };
		const CarteClan& carte = plateau.getCarte(indexAdverse, indexBorne, indexCarte);
		std::cout << "Vous avez pris la carte " << carte.getPuissance() << " " << carte.getCouleur() << std::endl;
		plateau.removeCarte(indexAdverse, indexBorne, indexCarte);
	}
	void Partie::actionTraitre() {
		std::cout << "Traitre: choisissez une carte Clan du cote adverse. Vous pouvez lutiliser\n";
		int indexJoueur{ joueurActuel.getNumJoueur() };
		int indexAdverse = (indexJoueur == 1) ? 2 : 1;
		int indexBorne{ plateau.choisirBorne() };
		std::cout << "\n=================================================\n";
		std::cout << "|| Prenez une carte du cote de VOTRE ADVERSAIRE ||";
		std::cout << "\n=================================================\n" << std::endl;
		int indexCarte{ choisirCarteDepuisBorne(indexBorne) };
		const CarteClan& carte = plateau.getCarte(indexAdverse, indexBorne, indexCarte);
		std::cout << "Vous avez pris la carte " << carte.getPuissance() << " " << carte.getCouleur() << std::endl;
		std::cout << "Maintenant vous pouvez lutiliser. Veuillez choisir une borne pour la placer\n";
		int indexBorne2{ plateau.choisirBorne() };
		if (indexJoueur == 1) plateau.getBorne(indexBorne2).addCartej1(carte);
		// changer plus tard: fonction addCartej1 -> addCarteClan(int indexJoueur).
		else plateau.getBorne(indexBorne2).addCartej2(carte);
		plateau.removeCarte(indexAdverse, indexBorne, indexCarte);
	}
	void Partie::playCarte(Borne& borne, int carteIndex) {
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

		// algo naif : Les cartes tactiques sont tjrs en bas des cartes Clans
		// du coup si l'utilisateur veut acceder a un element qui a un index > que cartes.size() (taille de cartes clan)
		// ça veut dire qu'il veut utiliser des cartes tactiques.
		if (carteIndex >= joueurActuel.getSizeClan() && carteIndex <= joueurActuel.getSize()) {
			playCarteTactique(borne, carteIndex - joueurActuel.getSizeClan());
			return;
		}

		const CarteClan& carte  = *joueurActuel.getCarteClan(carteIndex);
		if (joueurActuel.getNumJoueur() == 1) borne.addCartej1(carte);
		else borne.addCartej2(carte);
		joueurActuel.removeCarte(carteIndex);
	}
	void Partie::playCarteTactique(Borne& borne, int carteIndex) {
		std::cout << "\n~~~~~~~~~~~~~~~~~~~~~CARTE TACTIQUE~~~~~~~~~~~~~~~~~~~~\n";
		const CarteTactique& carte = *joueurActuel.getCarteTactique(carteIndex);
		if (joueurActuel.getNbCartesTactiqueJouees() > joueurAdverse.getNbCartesTactiqueJouees()) {
			std::cout << "\nVOUS JOUEZ TROP DE CARTES TACTIQUE! \n";
			std::cout << "Vous ne pouvez jouer au maximum qu’une seule carte Tactique de plus que votre adversaire.\n";
			std::cout << "VOUS PERDEZ VOTRE TOUR\n"; // changer plus tard
			suspendre();
			return;
		}
		int numTactique = carte.getNomTactique();
		if(0 <= numTactique && numTactique <6 ) 
			// si c'est des cartes Tactique Troupes et Modes de Combat, on les gere dans Borne
			borne.gererCarteTactique(carte, joueurActuel.getNumJoueur());
		else {
			//sinon on les gere ici
			switch (numTactique) {
			case 6:
				actionChasseur();
				break;
			case 7:
				actionStratege();
				break;
			case 8:
				actionBanshee();
				break;
			case 9:
				actionTraitre();
				break;
			}
		}
		joueurActuel.augNbCartesTactiqueJouees();
		joueurActuel.removeCarteTactique(carteIndex);
		std::cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
		return;
	}

	void Partie::askCarteTactique() {
		if (piocheTactique.getSize() <= 0) {
			std::cout << "Il ne reste plus de cartes Tactique dans la pioche\n";
			return;
		}
		else {

			// Demander si user veut tirer une carte de la pioche Tactique
			int tactiqueOui{ 2 }; //default: attends input de l'utilisateur qui sera 0 ou 1.
			while (tactiqueOui < 0 || tactiqueOui >1) {
				std::cout << "Est-ce que vous voulez tirer une carte de la pioche Tactique?\n";
				std::cout << "Tapez 1 si oui, 0 sinon: ";
				std::cin >> tactiqueOui;
			}
			if (tactiqueOui == 1) {
				// on ajoute a joueur1 tout le temps, car on fait std::swap joueur1 et 2 a chaque tour.
				joueurActuel.addCarte(piocheTactique.back());
				piocheTactique.pop_back();
			}
		}
	}
	bool Partie::allBorneComplete() {
		for (int i = 0; i < 9; i++) {
			if (!plateau.getBorne(i).isComplete()) return false;
		}
		return true;
	}
	void Partie::jouer() {
		if (variante == 1) std::cout << "Vous avez choisi la variante par defaut\n";
		else if (variante == 2) {
			std::cout << "Vous avez choisi la variante Tactique\n";
			nombreDeCartesChaqueJoueur = 7;
		}
		suspendre();
		pioche.shufflePioche();
		if (variante == 2) piocheTactique.shufflePioche();
		
		dealCartesClan();
		int currentJoueur{ 1 };
		int currentBorne{ 0 };

		while (pioche.getSize() > 0 || !allBorneComplete()) {
			clear_screen();
			std::cout << "=================================================================\n";
			//
			//printAll();
			//
			std::cout << "Pioche de Cartes Clan : " << pioche.getSize() << " cartes restantes.\n";
			if (variante == 2) std::cout << "Pioche de Cartes Tactique : " << piocheTactique.getSize() << " cartes restantes.\n";
			if (variante == 2) std::cout << "Nombre de Cartes Tactique que vous avez jouees: " << joueurActuel.getNbCartesTactiqueJouees() << std::endl;
			if (variante == 2) std::cout << "Attention: Nombre de Cartes Tactique jouees par votre adversaire: " << joueurAdverse.getNbCartesTactiqueJouees() << std::endl;
			std::cout << "C'EST LE TOUR DU JOUEUR " << joueurActuel.getNumJoueur() << std::endl;

			currentBorne = plateau.choisirBorne();

			std::cout << "Nombre de cartes sur vos mains " << joueurActuel.getSize() << std::endl;
			
			int carteIndex = 0;
			carteIndex = choisirCarteIndex();

			playCarte(plateau.getBorne(currentBorne), carteIndex);

			if (plateau.getBorne(currentBorne).isComplete()) {
				Joueur* gagnantBorne = nullptr;
				if (plateau.getBorne(currentBorne).quiGagne() == currentJoueur)  gagnantBorne = &joueurActuel;
				// car joueur 1 est le premier qui joue.
				else gagnantBorne = &joueurAdverse;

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

			if (variante == 2) askCarteTactique();
			dealCartesClan();

			/// changer le joueur
			std::swap(joueurActuel, joueurAdverse);
			currentJoueur = (currentJoueur == 1) ? 2 : 1;
		}

		std::cout << "----------------------------------------" << std::endl;
		std::cout << "Final Scores: " << std::endl;
		std::cout << "Joueur " << joueurActuel.getNumJoueur() << ": " << joueurActuel.getScore() << std::endl;
		std::cout << "Joueur " << joueurAdverse.getNumJoueur() << ": " << joueurAdverse.getScore() << std::endl;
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