#include "CarteTactique.h"
#include <iostream>

namespace SchottenTotten {
	std::ostream& operator<< (std::ostream& strm, NomTactique tac)
	{
		const std::string nomTactique[] = { "JOKER1", "JOKER2", "ESPION", "PORTEBOUCLIER", "COLINMAILLLARD", "COMBATDEBOUE", "CHASSEUR", "STRATEGE", "BANSHEE", "TRAITRE" };
		return strm << nomTactique[tac];
	}
}

