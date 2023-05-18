#include "PartieTactique.h"
#include <iostream>
#include <iomanip>

namespace SchottenTotten {
	void PartieTactique::retourCarte_a_Pioche(int indiceCarte) {
		const CarteTactique* carte = dynamic_cast<const CarteTactique*>(joueurActuel.getCarte(indiceCarte));
		if (carte != nullptr) {
			piocheTactique.addToPioche(carte);
		}
		// sinon carte Clan
		else {
			const CarteClan* carteC = dynamic_cast<const CarteClan*>(joueurActuel.getCarte(indiceCarte));
			piocheClan.addToPioche(carteC);
		}
		joueurActuel.removeCarte(indiceCarte);
		return;

	}
	void PartieTactique::actionChasseur() {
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
				joueurActuel.addCarte(piocheClan.piocher());
			}

			for (int i = 0; i < 2; i++) {
				int indice = joueurActuel.choisirIndiceCarte();
				retourCarte_a_Pioche(indice);
			}
			break;
		case 2:
			for (int i = 0; i < 2; i++) {
				joueurActuel.addCarte(piocheClan.piocher());
			}
			joueurActuel.addCarte(piocheTactique.piocher());

			for (int i = 0; i < 2; i++) {
				int indice = joueurActuel.choisirIndiceCarte();
				retourCarte_a_Pioche(indice);
			}
			break;
		case 3:
			joueurActuel.addCarte(piocheClan.piocher());
			for (int i = 0; i < 2; i++) {
				joueurActuel.addCarte(piocheTactique.piocher());
			}

			for (int i = 0; i < 2; i++) {
				int indice = joueurActuel.choisirIndiceCarte();
				retourCarte_a_Pioche(indice);
			}
			break;
		case 4:
			for (int i = 0; i < 3; i++) {
				joueurActuel.addCarte(piocheTactique.piocher());
			}

			for (int i = 0; i < 2; i++) {
				int indice = joueurActuel.choisirIndiceCarte();
				retourCarte_a_Pioche(indice);
			}
			break;
		}


	}
	void PartieTactique::actionStratege() {
		std::cout << "Stratege: choisissez une carte Clan de votre cote. Vous pouvez la deplacer / la defausser\n";
		int indiceJoueur{ joueurActuel.getNumJoueur() };
		int indiceBorne{ frontiere.choisirBorne() };
		int indiceCarte{ choisirCarteDepuisBorne(indiceBorne) };
		std::cout << "\n=================================================\n";
		std::cout << "||        Prenez une carte de VOTRE COTE       ||";
		std::cout << "\n=================================================\n" << std::endl;
		const CarteClan* carte = frontiere.getCarte(indiceJoueur, indiceBorne, indiceCarte);
		std::cout << "Vous avez pris la carte " << carte->getPuissance() << " " << carte->getCouleur() << std::endl;
		std::cout << "Vous voulez la deplacer ou? \n";
		std::cout << "1. Dans une autre borne\n";
		std::cout << "2. Dans la poubelle\n";
		int choix{ 0 };
		std::cin >> choix;
		if (choix == 1) {
			int indiceBorne2{ frontiere.choisirBorne() };
			frontiere.getBorne(indiceBorne2)->addCarteClan(indiceJoueur, carte); //checkpoint
		}
		frontiere.removeCarte(indiceJoueur, indiceBorne, indiceCarte);
	}
	void PartieTactique::actionBanshee() {
		std::cout << "Banshee: choisissez une carte Clan du cote adverse. Vous pouvez la defausser\n";
		int indiceJoueur{ joueurActuel.getNumJoueur() };
		int indiceAdverse = (indiceJoueur == 1) ? 2 : 1;
		int indiceBorne{ frontiere.choisirBorne() };
		std::cout << "\n=================================================\n";
		std::cout << "|| Prenez une carte du cote de VOTRE ADVERSAIRE ||";
		std::cout << "\n=================================================\n" << std::endl;
		int indiceCarte{ choisirCarteDepuisBorne(indiceBorne) };
		const CarteClan* carte = frontiere.getCarte(indiceAdverse, indiceBorne, indiceCarte);
		std::cout << "Vous avez pris la carte " << carte->getPuissance() << " " << carte->getCouleur() << std::endl;
		frontiere.removeCarte(indiceAdverse, indiceBorne, indiceCarte);
	}
	void PartieTactique::actionTraitre() {
		std::cout << "Traitre: choisissez une carte Clan du cote adverse. Vous pouvez lutiliser\n";
		int indiceJoueur{ joueurActuel.getNumJoueur() };
		int indiceAdverse = (indiceJoueur == 1) ? 2 : 1;
		int indiceBorne{ frontiere.choisirBorne() };
		std::cout << "\n=================================================\n";
		std::cout << "|| Prenez une carte du cote de VOTRE ADVERSAIRE ||";
		std::cout << "\n=================================================\n" << std::endl;
		int indiceCarte{ choisirCarteDepuisBorne(indiceBorne) };
		const CarteClan* carte = frontiere.getCarte(indiceAdverse, indiceBorne, indiceCarte);
		std::cout << "Vous avez pris la carte " << carte->getPuissance() << " " << carte->getCouleur() << std::endl;
		std::cout << "Maintenant vous pouvez lutiliser. Veuillez choisir une borne pour la placer\n";
		int indiceBorne2{ frontiere.choisirBorne() };
		frontiere.getBorne(indiceBorne2)->addCarteClan(indiceJoueur, carte); //checkpoint
		frontiere.removeCarte(indiceAdverse, indiceBorne, indiceCarte);
	}
	void PartieTactique::playCarte(Borne* borne, int indiceCarte) {
		//D'abord on voit si un joueur peut jouer sur cette borne
		if (borne->isComplete() == true) {
			std::cout << "\n!!! CETTE BORNE A ETE REVENDIQUEE! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			suspendre();
			return;
		}
		if ((joueurActuel.getNumJoueur() == 1 && borne->getNbCartesCombi1() == borne->getNbMaxiCartes()) \
			|| (joueurActuel.getNumJoueur() == 2 && borne->getNbCartesCombi2() == borne->getNbMaxiCartes())) {
			std::cout << "\n!!! VOUS AVEZ DEJA POSES LE NB MAXIMUM DE CARTES AUTORISES! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			suspendre();
			return;
		}
		const CarteTactique* carte = dynamic_cast<const CarteTactique*>(joueurActuel.getCarte(indiceCarte));
		if (carte != nullptr) {
			playCarteTactique(borne, indiceCarte);
			return;
		}
		else {
			const CarteClan* carteC = dynamic_cast<const CarteClan*>(joueurActuel.getCarte(indiceCarte));
			borne->addCarteClan(joueurActuel.getNumJoueur(), carteC);
			joueurActuel.removeCarte(indiceCarte);
		}
	}
	void PartieTactique::playCarteTactique(Borne* borne, int indiceCarte) {
		std::cout << "\n~~~~~~~~~~~~~~~~~~~~~CARTE TACTIQUE~~~~~~~~~~~~~~~~~~~~\n";
		const CarteTactique* carte = dynamic_cast<const CarteTactique*>(joueurActuel.getCarte(indiceCarte));
		if (joueurActuel.getNbCartesTactiqueJouees() > joueurAdverse.getNbCartesTactiqueJouees()) {
			std::cout << "\nVOUS JOUEZ TROP DE CARTES TACTIQUE! \n";
			std::cout << "Vous ne pouvez jouer au maximum qu’une seule carte Tactique de plus que votre adversaire.\n";
			std::cout << "VOUS PERDEZ VOTRE TOUR\n"; // changer plus tard
			suspendre();
			return;
		}
		int numTactique = carte->getTypeCarteTactique();
		if (JOKER1 <= numTactique && numTactique <= COMBATDEBOUE)
			// si c'est des cartes Tactique Troupes et Modes de Combat, on les gere dans Borne
			borne->gererCarteTactique(*carte, joueurActuel.getNumJoueur()); //checkpoint
		else {
			//sinon on les gere ici
			switch (numTactique) {
			case CHASSEUR:
				actionChasseur();
				break;
			case STRATEGE:
				actionStratege();
				break;
			case BANSHEE:
				actionBanshee();
				break;
			case TRAITRE:
				actionTraitre();
				break;
			}
		}
		joueurActuel.augNbCartesTactiqueJouees();
		joueurActuel.removeCarte(indiceCarte);
		std::cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
		return;
	}
	void PartieTactique::askCarteTactique() {
		// Demander si user veut tirer une carte de la pioche Tactique
		if (piocheTactique.getNbCartes() <= 0) {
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
				joueurActuel.addCarte(piocheTactique.piocher());
			}
		}
	}
	void PartieTactique::lancer() {
		std::cout << "Vous avez choisi la variante Tactique. nombreDeCartesChaqueJoueur maintenant = 7 \n";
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
			indiceCurrentBorne = joueurActuel.choisirIndiceBorne();
			indiceCarte = joueurActuel.choisirIndiceCarte();
			playCarte(frontiere.getBorne(indiceCurrentBorne), indiceCarte);
			if (frontiere.getBorne(indiceCurrentBorne)->isComplete()) {
				quandBorneRemplie(indiceCurrentBorne, joueurActuel.getNumJoueur());
			}
			askCarteTactique();
			dealCartesClan();
			
			/// changer le joueur
			std::swap(joueurActuel, joueurAdverse);
		}
		printWinner();
	}
	void PartieTactique::printInfoPioche() {
		printAll();
		
		std::cout << "\nPioche de Cartes Clan : " << piocheClan.getNbCartes() << " cartes restantes.\n";
		std::cout << "Pioche de Cartes Tactique : " << piocheTactique.getNbCartes() << " cartes restantes.\n";
		std::cout << "Nombre de Cartes Tactique que vous avez jouees: " << joueurActuel.getNbCartesTactiqueJouees() << std::endl;
		std::cout << "Attention: Nombre de Cartes Tactique jouees par votre adversaire: " << joueurAdverse.getNbCartesTactiqueJouees() << std::endl;
		std::cout << "C'EST LE TOUR DU JOUEUR " << joueurActuel.getNumJoueur() << std::endl;
	}
	void PartieTactique::printAll() {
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
		for (int indiceCarte = 0; indiceCarte < 4; indiceCarte++) {
			std::string str{ "CARTE " };
			str += std::to_string(indiceCarte + 1); // pour print "CARTE 1"
			printLine(str, largeur);
			for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++) { 
				if (indiceCarte == 3 && frontiere.getBorne(indiceBorne)->getNbMaxiCartes() != 4) {
					// si c'est le 4eme carte dans la borne indiceCarte == 3
					// si Combat de Boue nest pas active, alors print rien. Sinon print la carte.
					std::cout << std::setw(largeur) << std::left << std::setfill(separator) << "     ";
				}
				else {
					const CarteClan& carte = *frontiere.getCarte(1, indiceBorne, indiceCarte);
					std::cout << std::setw(largeur) << std::left << std::setfill(separator) << carte;
				}
			}
					
			std::cout << std::endl;
		}

		// print "=======" pour separer les 2 joueurs
		printLine("=======", largeur);
		for (int i = 0; i < 9; i++) { 
			if (frontiere.getBorne(i)->statusColinMaillard()) printLine("\033[48;5;202m\033[38;5;231m=COLIN=\033[0m   ", largeur);
			//print un petit "COLIN"
			else printLine("=======", largeur); 
		}
		std::cout << std::endl;

		// Print chaque ligne de joueur 2
		for (int indiceCarte = 0; indiceCarte < 4; indiceCarte++) {
			std::string str{ "CARTE " };
			str += std::to_string(indiceCarte + 1); // pour print "CARTE 1"
			printLine(str, largeur);
			for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++) {
				if (indiceCarte == 3 && frontiere.getBorne(indiceBorne)->getNbMaxiCartes() != 4) {
					// si c'est le 4eme carte dans la borne indiceCarte == 3
					// si Combat de Boue nest pas active, alors print rien. Sinon print la carte.
					std::cout << std::setw(largeur) << std::left << std::setfill(separator) << "     ";
				}
				else {
					const CarteClan& carte = *frontiere.getCarte(2, indiceBorne, indiceCarte);
					std::cout << std::setw(largeur) << std::left << std::setfill(separator) << carte;
				}
			}
			std::cout << std::endl;
		}
	}
}