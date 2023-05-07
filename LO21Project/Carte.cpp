#include "Carte.h"
#include <iostream>

namespace SchottenTotten {
	void Carte::print() const {
		std::cout << puissance;
		std::cout << " ";
		std::cout << couleur;
		std::cout << "\n";
	}

	void Carte::swapCartes(Carte& carte) {
		//swap avec une autre carte
		Puissance tempPuiss{ this->puissance };
		Couleur tempCouleur{ this->couleur };
		this->puissance = carte.puissance;
		this->couleur = carte.couleur;
		carte.puissance = tempPuiss;
		carte.couleur = tempCouleur;
	}

	std::ostream& operator<< (std::ostream& strm, Puissance puiss) {
		const std::string namePuissance[] = { "UN", "DEUX", "TROIS", "QUATRE", "CINQ", "SIX", "SEPT", "HUIT", "NEUF" };
		return strm << namePuissance[puiss];
	}

	std::ostream& operator<< (std::ostream& strm, Couleur couleur)
	{
		const std::string nameCouleur[] = { "VERT", "BLEU", "ROUGE", "JAUNE", "VIOLET", "BRUN" };
		return strm << nameCouleur[couleur];
	}
}