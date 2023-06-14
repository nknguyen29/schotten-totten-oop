#include "carte.h"

namespace SchottenTotten
{
	std::ostream& operator<<(std::ostream& chaine, Couleur couleur)
	{
		std::string couleurAffichee;
		switch (couleur)
		{
		case Couleur::rouge:
		{
			couleurAffichee = "rouge";
			break;
		}
		case Couleur::jaune:
		{
			couleurAffichee = "jaune";
			break;
		}
		case Couleur::vert:
		{
			couleurAffichee = "verte";
			break;
		}
		case Couleur::bleu:
		{
			couleurAffichee = "bleue";
			break;
		}
		case Couleur::violet:
		{
			couleurAffichee = "violette";
			break;
		}
		case Couleur::brun:
		{
			couleurAffichee = "brune";
			break;
		}
		case Couleur::c_inconnue:
		{
			couleurAffichee = "inconnue";
			break;
		}
		}
		chaine << couleurAffichee;
		return chaine;
	}

	std::ostream& operator<<(std::ostream& chaine, Puissance puissance)
	{
		std::string puissanceAffichee;
		switch (puissance)
		{
		case Puissance::zero:
		{
			puissanceAffichee = "0";
			break;
		}
		case Puissance::un:
		{
			puissanceAffichee = "1";
			break;
		}
		case Puissance::deux:
		{
			puissanceAffichee = "2";
			break;
		}
		case Puissance::trois:
		{
			puissanceAffichee = "3";
			break;
		}
		case Puissance::quatre:
		{
			puissanceAffichee = "4";
			break;
		}
		case Puissance::cinq:
		{
			puissanceAffichee = "5";
			break;
		}
		case Puissance::six:
		{
			puissanceAffichee = "6";
			break;
		}
		case Puissance::sept:
		{
			puissanceAffichee = "7";
			break;
		}
		case Puissance::huit:
		{
			puissanceAffichee = "8";
			break;
		}
		case Puissance::neuf:
		{
			puissanceAffichee = "9";
			break;
		}
		case Puissance::dix:
		{
			puissanceAffichee = "10";
			break;
		}
		case Puissance::onze:
		{
			puissanceAffichee = "11";
			break;
		}
		case Puissance::p_inconnue:
		{
			puissanceAffichee = "inconnue";
			break;
		}
		}
		chaine << puissanceAffichee;
		return chaine;

	}

	std::ostream& operator<<(std::ostream& chaine, Capacite capacite)
	{
		std::string capaciteAffichee;
		switch (capacite)
		{
		case Capacite::joker:
		{
			capaciteAffichee = "Joker";
			break;
		}
		case Capacite::espion:
		{
			capaciteAffichee = "Espion";
			break;
		}
		case Capacite::porteBouclier:
		{
			capaciteAffichee = "Porte-Bouclier";
			break;
		}
		case Capacite::colinMaillard:
		{
			capaciteAffichee = "Colin-Maillard";
			break;
		}
		case Capacite::combatBoue:
		{
			capaciteAffichee = "Combat de boue";
			break;
		}
		case Capacite::stratege:
		{
			capaciteAffichee = "Stratege";
			break;
		}
		case Capacite::banshee:
		{
			capaciteAffichee = "Banshee";
			break;
		}
		case Capacite::chasseurTete:
		{
			capaciteAffichee = "Chasseur de tête";
			break;
		}
		case Capacite::traitre:
		{
			capaciteAffichee = "Traitre";
			break;
		}
		}
		chaine << capaciteAffichee;
		return chaine;
	}

	bool comparerPuissanceCarte(CarteClan* c1, CarteClan* c2)
	{
		return c1->getPuissance() < c2->getPuissance();
	}

}