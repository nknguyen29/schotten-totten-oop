#include "CarteClan.h"
#include <iostream>

namespace SchottenTotten {
	void CarteClan::print() const {
		std::cout << puissance << " " << couleur << "\n";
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