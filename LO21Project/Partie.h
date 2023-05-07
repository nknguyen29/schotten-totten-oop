#pragma once
#include "Joueur.h"
#include "Plateau.h"
#include "Pioche.h"

namespace SchottenTotten {
	class Partie {
	public:
		Joueur joueur1 = { "Joueur 1" };
		Joueur joueur2 = { "Joueur 2" };
		Plateau plateau;
		Pioche pioche;

		void dealCartes();
		void playCarte(Joueur& joueur, Borne& borne, int carteIndex);
		int chooseBorne();
		void Jouer();

	private:
		static void clear_screen();
		static void suspendre();
	};
}