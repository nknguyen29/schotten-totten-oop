#include "Partie.h"
#include <iostream>
#include <algorithm>

namespace SchottenTotten {
	void Partie::dealCartes() {
		while (joueur1.cartes.size() < 6 && pioche.size() > 0) {
			joueur1.cartes.push_back(&pioche.back());
			pioche.pop_back();
		}
		while (joueur2.cartes.size() < 6 && pioche.size() > 0) {
			joueur2.cartes.push_back(&pioche.back());
			pioche.pop_back();
		}
	}

	void Partie::playCarte(Joueur& joueur, Borne& borne, int carteIndex) {
		if (borne.isComplete() == true) {
			std::cout << "\n!!! CETTE BORNE A ETE REVENDIQUEE! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
			//  changer plus tard.
			return;
		}
		const Carte& carte = *joueur.cartes[carteIndex];
		if (joueur.nom == "Joueur 1") borne.combinaison_j1.cartes.push_back(&carte);
		else borne.combinaison_j2.cartes.push_back(&carte);
		joueur.cartes.erase(joueur.cartes.begin() + carteIndex); // remove carte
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
			std::cout << "\n|          Borne choisie: " << currentBorne << std::endl;
			currentBorne -= 1; // car currentBorne est un array qui commence par 0 et pas par 1.
			plateau.bornes[currentBorne].printBorne();
			std::cout << "Si vous etes d'accord avec cette borne, veuillez tapez 99\n";
			std::cout << "sinon tapez la borne que vous voulez consulter : ";
			std::cin >> daccord;
		}
		return currentBorne;
	}

	void Partie::jouer() {
		pioche.shufflePioche();
		dealCartes();
		int currentJoueur{ 1 };
		int currentBorne{ 0 };
		auto isCompleteLambda = [](Borne& borne) { return borne.isComplete(); };

		while (pioche.size() > 0 || !std::all_of(std::begin(plateau.bornes),
			std::end(plateau.bornes), 
			isCompleteLambda)) {

			clear_screen();
			std::cout << "=================================================================\n";
			std::cout << "Bienvenue au Schotten-Totten!\n";
			std::cout << "C'est le tour du " << joueur1.nom << std::endl;

			currentBorne = chooseBorne();

			std::cout << "Nombre de cartes sur vos mains " << joueur1.cartes.size() << std::endl;
			std::cout << "Cartes: " << std::endl;
			joueur1.printCartes();

			int carteIndex = 0;
			do {
				std::cout << "Choisissez une carte pour jouer:  ";
				std::cin >> carteIndex;
				carteIndex--; //car c'est un array qui commence par 0 et pas par 1.
			} while (carteIndex < 0 || carteIndex >= joueur1.cartes.size());

			playCarte(joueur1, plateau.bornes[currentBorne], carteIndex);

			if (plateau.bornes[currentBorne].isComplete()) {
				Joueur* gagnantBorne = nullptr;
				if (plateau.bornes[currentBorne].quiGagne() == currentJoueur)  gagnantBorne = &joueur1;
				// car joueur 1 est le premier qui joue.
				else gagnantBorne = &joueur2;

				if (gagnantBorne != nullptr) {
					gagnantBorne->score++;
					plateau.bornes[currentBorne].setNomGagnant(gagnantBorne->nom);
					plateau.bornes[currentBorne].printBorne();
					std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
					std::cout << gagnantBorne->nom << " a gagne cette borne!" << std::endl;
					std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
					suspendre();
					/*for (Borne& borne : bornes) {
						borne.cartes.clear();
					}*/
				}
			}

			for (int i = 0; i < 2; i++) {
				dealCartes();
			}

			/// changer le joueur
			std::swap(joueur1, joueur2);
			currentJoueur = (currentJoueur == 1) ? 2 : 1;
		}

		std::cout << "----------------------------------------" << std::endl;
		std::cout << "Final Scores: " << std::endl;
		std::cout << joueur1.nom << ": " << joueur1.score << std::endl;
		std::cout << joueur2.nom << ": " << joueur2.score << std::endl;
		//pioche.shufflePioche();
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
}