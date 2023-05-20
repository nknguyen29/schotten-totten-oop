#include "PartieTactique.h"
#include <iostream>
#include <iomanip>

namespace SchottenTotten {
	void PartieTactique::askCarteTactique() {
		// Demander si user veut tirer une carte de la pioche Tactique
		if (piocheTactique.getNbCartes() <= 0) {
			std::cout << "Il ne reste plus de cartes Tactique dans la pioche\n";
			return;
		}
		else {
			// Demander si user veut tirer une carte de la pioche Tactique
			int tactiqueOui{ joueurActuel.choisirSiTirerCarteTactique() };
			if (tactiqueOui == 1) {
				joueurActuel.addCarte(piocheTactique.piocher());
			}
		}
	}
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
	void PartieTactique::actionJoker() {
		int puiss{ joueurActuel.choisirPuissance()};
		int color{ joueurActuel.choisirCouleur()};
		int indiceBorne{ joueurActuel.choisirIndiceBorne() };
		puiss
			
			; //car enum. Faut enlever si on fait plus enum.
		const CarteClan* carte = new CarteClan(static_cast<Puissance>(puiss), static_cast<Couleur>(color));
		frontiere.addCarteClan(joueurActuel.getNumJoueur(), indiceBorne, carte) ;
	}
	void PartieTactique::actionEspion() {
		std::cout << "Espion: carte Clan de valeur 7 dont vous choisissez la couleur\n";
		int puiss{ 7 };
		int color{ joueurActuel.choisirCouleur() };
		puiss--; //car enum. Faut enlever si on fait plus enum.
		int indiceBorne{ joueurActuel.choisirIndiceBorne() };
		const CarteClan* carte = new CarteClan(static_cast<Puissance>(puiss), static_cast<Couleur>(color));
		frontiere.addCarteClan(joueurActuel.getNumJoueur(), indiceBorne, carte);
	}
	void PartieTactique::actionPorteBouclier() {
		std::cout << "Porte Bouclier: carte Clan de valeur 1, 2 ou 3 dont vous choisissez la couleur\n";
		int puiss{ joueurActuel.choisir(1, 3, "Choisissez la puissance entre 1 et 3: ") };
		int color{ joueurActuel.choisirCouleur() };
		puiss--; //car enum. Faut enlever si on fait plus enum.
		int indiceBorne{ joueurActuel.choisirIndiceBorne() };
		const CarteClan* carte = new CarteClan(static_cast<Puissance>(puiss), static_cast<Couleur>(color));
		frontiere.addCarteClan(joueurActuel.getNumJoueur(), indiceBorne, carte);
	}
	void PartieTactique::actionChasseur() {
		std::cout << "Chasseur: piochez trois cartes. Renvoyez deux d'entre eux.\n";
		std::cout << "Choisissez: \n";
		std::cout << "1. Piochez 3 cartes Clan.\n";
		std::cout << "2. Piochez 2 cartes Clan et 1 cartes Tactique.\n";
		std::cout << "3. Piochez 1 carte Clan et 2 cartes Tactique.\n";
		std::cout << "4. Piochez 3 cartes Tactiques\n";
		int choix{ joueurActuel.choisir(1, 4, "Votre choix: ")};
		//Etape 1: piochez 3 cartes
		switch (choix) {
		case 1:
			for (int i = 0; i < 3; i++) {
				joueurActuel.addCarte(piocheClan.piocher());
			}
			joueurActuel.printCartes();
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
			joueurActuel.printCartes();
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
			joueurActuel.printCartes();
			for (int i = 0; i < 2; i++) {
				int indice = joueurActuel.choisirIndiceCarte();
				retourCarte_a_Pioche(indice);
			}
			break;
		case 4:
			for (int i = 0; i < 3; i++) {
				joueurActuel.addCarte(piocheTactique.piocher());
			}
			joueurActuel.printCartes();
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
		int indiceBorne{};
		std::vector<int> bornesJoueesParMoi;
		frontiere.getIndicesBornesJoueesUnCote(joueurActuel.getNumJoueur(), bornesJoueesParMoi);
		indiceBorne = joueurActuel.choisirConstrained(bornesJoueesParMoi);
		std::cout << "\n=================================================\n";
		std::cout << "||        Prenez une carte de VOTRE COTE       ||";
		std::cout << "\n=================================================\n" << std::endl;
		int indiceCarte{ joueurActuel.choisir(1, frontiere.getBorne(indiceBorne)->getNbCartesCombi(indiceJoueur), "Choisissez une carte: ")};
		//--indiceBorne; //car borne commence par 0
		--indiceCarte; //car carte commence par 0
		const CarteClan* carte = frontiere.getCarte(indiceJoueur, indiceBorne, indiceCarte);
		std::cout << "Vous avez pris la carte " << carte->getPuissance() << " " << carte->getCouleur() << std::endl;
		std::cout << "Vous voulez la deplacer ou? \n";
		std::cout << "1. Dans une autre borne\n";
		std::cout << "2. Dans la poubelle\n";
		int choix{ joueurActuel.choisir(1,2,"Votre choix: ")};
		if (choix == 1) {
			int indiceBorne2{ joueurActuel.choisirIndiceBorne() };
			frontiere.addCarteClan(indiceJoueur, indiceBorne2, carte);
		}
		defausse.ajouterCarte(carte);
		frontiere.removeCarte(indiceJoueur, indiceBorne, indiceCarte);
	}
	void PartieTactique::actionBanshee() {
		std::cout << "Banshee: choisissez une carte Clan du cote adverse. Vous pouvez la defausser\n";
		int indiceJoueur{ joueurActuel.getNumJoueur() };
		int indiceAdverse = (indiceJoueur == 1) ? 2 : 1;
		int indiceBorne{};
		std::vector<int> bornesJoueesParAdverse;
		frontiere.getIndicesBornesJoueesUnCote(indiceAdverse, bornesJoueesParAdverse);
		indiceBorne = joueurActuel.choisirConstrained(bornesJoueesParAdverse);
		std::cout << "\n=================================================\n";
		std::cout << "|| Prenez une carte du cote de VOTRE ADVERSAIRE ||";
		std::cout << "\n=================================================\n" << std::endl;
		int indiceCarte{ joueurActuel.choisir(1, frontiere.getBorne(indiceBorne)->getNbCartesCombi(indiceAdverse), "Choisissez une carte: ") };
		//--indiceBorne; //car borne commence par 0
		--indiceCarte; //car carte commence par 0
		const CarteClan* carte = frontiere.getCarte(indiceAdverse, indiceBorne, indiceCarte);
		std::cout << "Vous avez pris la carte " << carte->getPuissance() << " " << carte->getCouleur() << std::endl;
		defausse.ajouterCarte(carte);
		frontiere.removeCarte(indiceAdverse, indiceBorne, indiceCarte);
	}
	void PartieTactique::actionTraitre() {
		std::cout << "Traitre: choisissez une carte Clan du cote adverse. Vous pouvez lutiliser\n";
		int indiceJoueur{ joueurActuel.getNumJoueur() };
		int indiceAdverse = (indiceJoueur == 1) ? 2 : 1;
		int indiceBorne{};
		std::vector<int> bornesJoueesParAdverse;
		frontiere.getIndicesBornesJoueesUnCote(indiceAdverse, bornesJoueesParAdverse);
		indiceBorne = joueurActuel.choisirConstrained(bornesJoueesParAdverse);
		std::cout << "\n=================================================\n";
		std::cout << "|| Prenez une carte du cote de VOTRE ADVERSAIRE ||";
		std::cout << "\n=================================================\n" << std::endl;
		int indiceCarte{ joueurActuel.choisir(1, frontiere.getBorne(indiceBorne)->getNbCartesCombi(indiceAdverse), "Choisissez une carte: ") };
		//--indiceBorne; //car borne commence par 0
		--indiceCarte; //car carte commence par 0
		const CarteClan* carte = frontiere.getCarte(indiceAdverse, indiceBorne, indiceCarte);
		std::cout << "Vous avez pris la carte " << carte->getPuissance() << " " << carte->getCouleur() << std::endl;
		std::cout << "Maintenant vous pouvez lutiliser. Veuillez choisir une borne pour la placer\n";
		int indiceBorne2{ joueurActuel.choisirIndiceBorne() };
		frontiere.addCarteClan(indiceJoueur, indiceBorne2, carte); //checkpoint
		frontiere.removeCarte(indiceAdverse, indiceBorne, indiceCarte);
	}
	void PartieTactique::gererCarte(int& indiceCurrentBorne, int& indiceCarte) {
		//D'abord on voit si un joueur peut jouer sur cette borne
		while (frontiere.estBorneRemplie(indiceCurrentBorne) == true) {
			std::cout << "\n!!! CETTE BORNE A ETE REVENDIQUEE! CHOISISSEZ UNE AUTRE !!!\n" << std::endl;
			std::vector<int> bornesPasRevendiquees;
			frontiere.getIndicesBornesPasRevendiquees(bornesPasRevendiquees);
			indiceCurrentBorne = joueurActuel.choisirConstrained(bornesPasRevendiquees);
		}
		while ((joueurActuel.getNumJoueur() == 1 && frontiere.nbCartesAJouerJ1(indiceCurrentBorne) <= 0) \
			|| (joueurActuel.getNumJoueur() == 2 && frontiere.nbCartesAJouerJ2(indiceCurrentBorne) <= 0)) {
			std::cout << "\n!!! VOUS AVEZ DEJA POSES LE NB MAXIMUM DE CARTES AUTORISES! CHOISISSEZ UNE AUTRE !!!\n" << std::endl;
			std::vector<int> bornesPasRemplieUnCote;
			frontiere.getIndicesBornesPasRemplieUnCote(joueurActuel.getNumJoueur(), bornesPasRemplieUnCote);
			indiceCurrentBorne = joueurActuel.choisirConstrained(bornesPasRemplieUnCote);
		}
		const CarteTactique* carte = dynamic_cast<const CarteTactique*>(joueurActuel.getCarte(indiceCarte));
		if (carte != nullptr) {
			gererCarteTactique(indiceCurrentBorne, indiceCarte);
			return;
		}
		else {
			const CarteClan* carte = dynamic_cast<const CarteClan*>(joueurActuel.getCarte(indiceCarte));
			frontiere.addCarteClan(joueurActuel.getNumJoueur(), indiceCurrentBorne, carte); //checkpoint2
			joueurActuel.removeCarte(indiceCarte);
		}
	}
	void PartieTactique::gererCarteTactique(int& indiceCurrentBorne, int& indiceCarte) {
		std::cout << "\n~~~~~~~~~~~~~~~~~~~~~CARTE TACTIQUE~~~~~~~~~~~~~~~~~~~~\n";
		const CarteTactique* carte = dynamic_cast<const CarteTactique*>(joueurActuel.getCarte(indiceCarte));
		if (joueurActuel.getNbCartesTactiqueJouees() > joueurAdverse.getNbCartesTactiqueJouees()) {
			std::cout << "\nVOUS JOUEZ TROP DE CARTES TACTIQUE! \n";
			std::cout << "Vous ne pouvez jouer au maximum qu'une seule carte Tactique de plus que votre adversaire.\n";
			std::cout << "CHOISISSEZ UNE AUTRE CARTE\n"; 
			std::vector<int> getIndicesCartesClanEnMain;
			joueurActuel.getIndicesCartesClanEnMain(getIndicesCartesClanEnMain);
			indiceCarte = joueurActuel.choisirConstrained(getIndicesCartesClanEnMain);
			indiceCurrentBorne = joueurActuel.choisirIndiceBorne();
			gererCarte(indiceCurrentBorne, indiceCarte);
			// a suivre si comportement anormal
			return;
		}
		int numTactique = carte->getTypeCarteTactique();
		switch (numTactique) {
		case JOKER1:
			std::cout << "Joker 1: carte Clan dont vous choisissez la couleur et la valeur\n";
			actionJoker();
			break;
		case JOKER2:
			std::cout << "Joker 2: carte Clan dont vous choisissez la couleur et la valeur\n";
			actionJoker();
			break;
		case ESPION:
			actionEspion();
			break;
		case PORTEBOUCLIER:
			actionPorteBouclier();
			break;
		case COLINMAILLLARD:
			std::cout << "Colin Maillard: C'est la valeur des cartes jouees sur cette borne qui compte,\n";
			std::cout << "pas des combinaisons\n";
			frontiere.activerColinMaillard(indiceCurrentBorne);
			break;
		case COMBATDEBOUE:
			std::cout << "Combat De Boue: vous devez desormais poser quatre cartes\n";
			frontiere.activerCombatDeBoue(indiceCurrentBorne);
			break;
		case CHASSEUR:
			actionChasseur();
			defausse.ajouterCarte(carte);
			break;
		case STRATEGE:
			actionStratege();
			defausse.ajouterCarte(carte);
			break;
		case BANSHEE:
			actionBanshee();
			defausse.ajouterCarte(carte);
			break;
		case TRAITRE:
			actionTraitre();
			defausse.ajouterCarte(carte);
			break;
		}
		// Ajoute la gestion de deplacement Colin Maillard & combat de boue.
		joueurActuel.augNbCartesTactiqueJouees();
		joueurActuel.removeCarte(indiceCarte);
		std::cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
		return;
	}
	void PartieTactique::lancer() {
		std::cout << "Vous avez choisi la variante Tactique. Attention: nombreDeCartesChaqueJoueur maintenant = 7 \n";
		nombreDeCartesChaqueJoueur = 7;
		suspendre();

		piocheClan.shufflePioche();
		piocheTactique.shufflePioche();

		dealCartesClan();
		int indiceCurrentBorne{ 0 };
		int indiceCarte{ 0 };
		while (true) {
			if (frontiere.quiGagneTroisBornesAdjacentes() || frontiere.quiGagneCinqBornesDispersees() || piocheClan.getNbCartes() <= 0 ) {
				//condition sur piocheClan a enlever apres debuggage
				break;
			}
			clear_screen();
			printAllBornes();
			printInfoPioche();
			joueurActuel.printCartes();
			indiceCurrentBorne = joueurActuel.choisirIndiceBorne();
			indiceCarte = joueurActuel.choisirIndiceCarte();
			gererCarte(indiceCurrentBorne, indiceCarte);
			if (frontiere.estBorneRemplie(indiceCurrentBorne)) {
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
		std::cout << "\nPioche de Cartes Clan : " << piocheClan.getNbCartes() << " cartes restantes.\n";
		std::cout << "Pioche de Cartes Tactique : " << piocheTactique.getNbCartes() << " cartes restantes.\n";
		std::cout << "Nombre de Cartes Tactique que vous avez jouees: " << joueurActuel.getNbCartesTactiqueJouees() << std::endl;
		std::cout << "Attention: Nombre de Cartes Tactique jouees par votre adversaire: " << joueurAdverse.getNbCartesTactiqueJouees() << std::endl;
		defausse.printCartes();
		std::cout << "\nC'EST LE TOUR DU JOUEUR " << joueurActuel.getNumJoueur() << std::endl;
	}
	void PartieTactique::printAllBornes() {
		char separator = ' ';
		int largeur = 10;
		// Print "BORNE 1..."
		printLine("       ", largeur);
		for (int i = 0; i < 9; i++) {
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

		
		printLine("=======", largeur);
		// print "=======" pour separer les 2 joueurs, ou print le nom de joueur gagnant
		for (int i = 0; i < 9; i++) { 
			if (frontiere.estBorneRemplie(i)) {
				if (frontiere.getNumGagnant(i) == 1)
					printLine("\033[48;5;14m\033[38;5;16mJOUER 1\033[0m   ", largeur);
				else if (frontiere.getNumGagnant(i) == 2)
					printLine("\033[48;5;14m\033[38;5;16mJOUER 2\033[0m   ", largeur);
			}
			else if (frontiere.getBorne(i)->statusColinMaillard()) printLine("\033[48;5;202m\033[38;5;231m=COLIN=\033[0m   ", largeur);
			//print "=COLIN="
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