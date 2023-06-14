#ifndef TUILE_H
#define TUILE_H

#include "ensemble_cartes.h"
#include <algorithm>

namespace SchottenTotten
{
	enum JoueurEnum
	{
		joueur1,	// 0
		joueur2,	// 1
		nbJoueurs,	// 2
		inconnu		// 3
	};

	class Tuile
	{
	protected:
		int numero{ 0 };
		int nbCartesMax{ 0 };
		EnsembleCartes cartesJoueur1;
		EnsembleCartes cartesJoueur2;
		std::vector<Combinaison> combinaisonsPossibles;
		JoueurEnum completeAvant;
	public:
		Tuile(int numero, int nbMax)
			: numero{ numero }
			, nbCartesMax{ nbMax }
			, cartesJoueur1{}
			, cartesJoueur2{}
			, completeAvant{JoueurEnum::inconnu} {}
		virtual ~Tuile() = default;
		Tuile(const Tuile& t) = delete;
		Tuile& operator=(const Tuile& t) = delete;

		int getNbMax() const
		{
			return nbCartesMax;
		}

		void setNbMax(int n)
		{
			nbCartesMax = n;
		}

		bool estVide(JoueurEnum j) const
		{
			if (j == joueur1) return cartesJoueur1.getNbCartes() == 0;
			else if (j == joueur2) return cartesJoueur2.getNbCartes() == 0;
		}

		bool completeParJoueur1() const
		{
			return cartesJoueur1.getNbCartes() == nbCartesMax;
		}

		bool completeParJoueur2() const
		{
			return cartesJoueur2.getNbCartes() == nbCartesMax;
		}

		bool estComplete() const
		{
			return completeParJoueur1() && completeParJoueur2();
		}

		int getNbCartesJoueur1() const
		{
			return cartesJoueur1.getNbCartes();
		}
		int getNbCartesJoueur2() const
		{
			return cartesJoueur2.getNbCartes();
		}

		int nbCartesAJouerCote1() const
		{
			return nbCartesMax - getNbCartesJoueur1();
		}
		int nbCartesAJouerCote2() const
		{
			return nbCartesMax - getNbCartesJoueur2();
		}

		std::vector<Combinaison> getCombinaisons() const
		{
			return combinaisonsPossibles;
		}

		JoueurEnum comparerParRapidite() const
		{
			return completeAvant;
		}

		JoueurEnum comparerParSomme() const
		{
			if (cartesJoueur1.somme() > cartesJoueur2.somme()) return joueur1;
			else if (cartesJoueur1.somme() < cartesJoueur2.somme()) return joueur2;
			else return comparerParRapidite();
		}

		virtual JoueurEnum evaluer() = 0;
	};

	class Borne : public Tuile
	{
	private:
		JoueurEnum joueurQuiRevendique;
		std::vector<const CarteTactique*> cartesTactiques;
	public:
		Borne(int numero, int nbMax);
		~Borne() = default;
		Borne(const Borne& b) = delete;
		Borne& operator=(const Borne& b) = delete;

		bool estRevendiquee() const
		{
			return joueurQuiRevendique != JoueurEnum::inconnu;
		}

		void setRevendiquer(JoueurEnum j)
		{
			joueurQuiRevendique = j;
		}

		JoueurEnum quiARevendique() const
		{
			return joueurQuiRevendique;
		}

		CarteClan* getCarte(JoueurEnum joueur, size_t indexCarte);
		CarteClan* enleverCarte(JoueurEnum joueur, size_t indexCarte);
		void ajouterCarteClan(JoueurEnum joueur, CarteClan* carte);

		void appliquerColinMaillard();
		void appliquerCombatBoue();
		void ajouterCarteTactique(const CarteTactique* carte);
		bool ColinMaillardActif() const
		{
			return combinaisonsPossibles.size() <= 1;
		}
		bool CombatBoueActif() const
		{
			return nbCartesMax == 4;
		}

		JoueurEnum evaluer() override;
	};
}

#endif

