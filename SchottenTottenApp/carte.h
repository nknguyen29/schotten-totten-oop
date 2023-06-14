#ifndef CARTE_H
#define CARTE_H

#include <iostream>
#include <vector>

namespace SchottenTotten
{
	enum class TypeCarte
	{
		CarteClan,
		CarteTactique
	};

	enum Couleur
	{
		rouge,
		jaune,
		vert,
		bleu,
		violet,
		brun,
		c_inconnue
	};

	enum Puissance
	{
		zero,		// 0
		un,			// 1
		deux,		// 2
		trois,		// 3
		quatre,		// 4
		cinq,		// 5
		six,		// 6
		sept,		// 7
		huit,		// 8
		neuf,		// 9
		dix,		// 10
		onze,		// 11
		p_inconnue	// 12
	};

	enum Capacite
	{
		joker,			// 0
		espion,			// 1
		porteBouclier,	// 2
		colinMaillard,	// 3
		combatBoue,		// 4
		chasseurTete,	// 5
		stratege,		// 6
		banshee,		// 7
		traitre			// 8
	};

	std::ostream& operator<<(std::ostream& chaine, Couleur couleur);
	std::ostream& operator<<(std::ostream& chaine, Puissance puissance);
	std::ostream& operator<<(std::ostream& chaine, Capacite capacite);

	class Carte
	{
		virtual TypeCarte getTypeCarte() const = 0;
	};

	class CarteClan : public Carte
	{
	protected:
		Couleur couleur;
		Puissance puissance;
	public:
		CarteClan(Couleur c, Puissance p) : couleur{ c }, puissance{ p }
		{}
		~CarteClan() = default;
		CarteClan(const CarteClan& c) = default;
		CarteClan& operator=(const CarteClan& c) = default;

		Couleur getCouleur() const
		{
			return couleur;
		}
		void setCouleur(Couleur c)
		{
			couleur = c;
		}

		Puissance getPuissance() const
		{
			return puissance;
		}
		void setPuissance(Puissance p)
		{
			puissance = p;
		}

		TypeCarte getTypeCarte() const override
		{
			return TypeCarte::CarteClan;
		}
	};

	class CarteTactique : public Carte
	{
	protected:
		Capacite capacite;
	public:
		CarteTactique(Capacite c) : capacite{ c } {}
		~CarteTactique() = default;
		CarteTactique(const CarteTactique& c) = default;
		CarteTactique& operator=(const CarteTactique& c) = default;

		Capacite getCapacite() const
		{
			return capacite;
		}

		void setCapacite(Capacite c)
		{
			capacite = c;
		}

		TypeCarte getTypeCarte() const override
		{
			return TypeCarte::CarteTactique;
		}

	};

	class TroupeElite : public CarteTactique, public CarteClan
	{
	public:
		TroupeElite(Capacite c, Couleur couleurInit, Puissance puissanceInit) : CarteTactique(c), CarteClan(couleurInit, puissanceInit)
		{
			if (c != Capacite::joker && c != Capacite::espion && c != Capacite::porteBouclier)
			{
				std::cerr << "Capacite non valide.\n";
				return;
			}

		}

		Couleur getCouleur() const
		{
			return couleur;
		}
		void setCouleur(Couleur c)
		{
			couleur = c;
		}

		Puissance getPuissance() const
		{
			return puissance;
		}
		void setPuissance(Puissance p)
		{
			puissance = p;
		}

		void transformer(Couleur c, Puissance p)
		{
			setCouleur(c);
			setPuissance(p);
		}
	};

	class ModeCombat : public CarteTactique
	{
	public:
		ModeCombat(Capacite c) : CarteTactique(c)
		{
			if (c != Capacite::colinMaillard && c != Capacite::combatBoue)
			{
				std::cerr << "Valeur incorrecte pour mode de combat.\n";
			}
		}
	};

	class Ruse : public CarteTactique
	{
	public:
		Ruse(Capacite c) : CarteTactique(c)
		{
			switch (c)
			{
			case Capacite::joker:
			case Capacite::espion:
			case Capacite::porteBouclier:
			case Capacite::colinMaillard:
			case Capacite::combatBoue: std::cerr << "Valeur invalide pour ruse.\n";
			}
		}

	};

	bool comparerPuissanceCarte(CarteClan* c1, CarteClan* c2);
}


#endif

