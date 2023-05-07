#pragma once
#include "Combinaison.h"

namespace SchottenTotten {
	class Borne {
	public:
		Combinaison combinaison_j1;
		Combinaison combinaison_j2;
		std::string nom_gagnant{ "Erreur" };
		int nb_cartes{ 3 };// nombre de cartes quil faut poser sur
						   //cette borne(3 par dfaut, ou 4 si Combat de Boue)
		bool isComplete() const;

		void printBorne() const;
		void setNomGagnant(std::string nom);
		int quiGagne();
	};

}