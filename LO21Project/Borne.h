#pragma once
#include "Combinaison.h"

namespace SchottenTotten {
	class Borne {
		Combinaison combinaison_j1;
		Combinaison combinaison_j2;
		std::string nom_gagnant{ "Erreur" };
		int nb_cartes{ 3 };// nombre de cartes quil faut poser sur
						   //cette borne(3 par dfaut, ou 4 si Combat de Boue)
	public:
		bool isComplete() const;
		void printBorne() const;

		void setNomGagnant(std::string nom);
		int quiGagne();

		std::string getNomGagnant() { return nom_gagnant; }
		int getNbCartes() const { return nb_cartes; }

		size_t getSizecombi1() const { return combinaison_j1.getSize(); }
		size_t getSizecombi2() const { return combinaison_j2.getSize(); }

		Combinaison& getCombi1() { return combinaison_j1; }
		Combinaison& getCombi2() { return combinaison_j2; }

	};

}