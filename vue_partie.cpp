#include "vue_partie.h"
#include <QLabel>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

namespace SchottenTotten
{
	VuePartieNormale::VuePartieNormale(QWidget* parent) : VuePartie(parent)
	{
        miseEnPagePartie();
        show();
	}

	void VuePartieNormale::miseEnPagePartie()
	{
        QLabel* joueur2 = new QLabel("Joueur 2", this);
        joueur2->resize(100, 100);

        QLabel* joueur1 = new QLabel("Joueur 1", this);
        joueur1->resize(100, 100);

        QWidget* fenetreBornes = new QWidget(this);
        QLabel* piocheClan = new QLabel("Pioche Clan", this);
        piocheClan->resize(50, 100);
        QLabel* bornes = new QLabel("Bornes", this);
        bornes->resize(500, 100);

        QHBoxLayout* arrangementPiocheBornes = new QHBoxLayout(fenetreBornes);
        arrangementPiocheBornes->addWidget(piocheClan);
        arrangementPiocheBornes->addWidget(bornes);
        fenetreBornes->setLayout(arrangementPiocheBornes);


        QVBoxLayout* arrangementPartie = new QVBoxLayout(this);
        arrangementPartie->addWidget(joueur2);
        arrangementPartie->addWidget(fenetreBornes);
        arrangementPartie->addWidget(joueur1);

        setLayout(arrangementPartie);
	}

    VuePartieTactique::VuePartieTactique(QWidget* parent) : VuePartie(parent)
    {
        miseEnPagePartie();
        show();
    }

    void VuePartieTactique::miseEnPagePartie()
    {
        QLabel* joueur2 = new QLabel("Joueur 2", this);
        joueur2->resize(100, 100);

        QLabel* joueur1 = new QLabel("Joueur 1", this);
        joueur1->resize(100, 100);

        QWidget* fenetreBornes = new QWidget(this);
        QLabel* piocheClan = new QLabel("Pioche Clan", this);
        piocheClan->resize(50, 100);
        QLabel* bornes = new QLabel("Bornes", this);
        bornes->resize(500, 100);
        QLabel* piocheTactique = new QLabel("Pioche Tactique", this);
        piocheTactique->resize(50, 100);

        QHBoxLayout* arrangementPiocheBornes = new QHBoxLayout(fenetreBornes);
        arrangementPiocheBornes->addWidget(piocheClan);
        arrangementPiocheBornes->addWidget(bornes);
        arrangementPiocheBornes->addWidget(piocheTactique);
        fenetreBornes->setLayout(arrangementPiocheBornes);


        QVBoxLayout* arrangementPartie = new QVBoxLayout(this);
        arrangementPartie->addWidget(joueur2);
        arrangementPartie->addWidget(fenetreBornes);
        arrangementPartie->addWidget(joueur1);

        setLayout(arrangementPartie);
    }
}