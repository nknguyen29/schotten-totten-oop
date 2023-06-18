#include "controleur_partie.h"
#include <QComboBox>
#include <QDialog>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QWidget>

namespace SchottenTotten
{
ControleurPartie::ControleurPartie(Partie* p, std::vector<VueTuile*> vuesT, std::vector<VueCarte*> vuesJ1, std::vector<VueCarte*> vuesJ2, VuePiocheClan* vPioche, ImageScore* scoreJ1, ImageScore* scoreJ2)
    : partie{p}
    , vuesTuiles{vuesT}
    , vuesCartesJ1{vuesJ1}
    , vuesCartesJ2{vuesJ2}
    , vuePiocheClan{vPioche}
    , labelScoreJ1{scoreJ1}
    , labelScoreJ2{scoreJ2}
    {
    partie->getPiocheClan()->melanger();
    }

    int ControleurPartie::choisirIndiceCarte(JoueurEnum j, int nbCartes)
    {
        if (nbCartes == 0) return -1;
        QDialog dialog;
        dialog.setWindowTitle("Choisir un indice de carte");
        dialog.move(1300,300);
        dialog.setFixedSize(500,500);

        QComboBox* comboBox = new QComboBox;
        for (int i{0}; i < nbCartes; ++i)
        {
            comboBox->addItem(QString("Carte %1").arg(i));
        }
        comboBox->setCurrentIndex(0);

        QVBoxLayout* layout = new QVBoxLayout(&dialog);
        QLabel* label = new QLabel(QString("Joueur %1").arg(j+1), &dialog);
        layout->addWidget(label);
        layout->addWidget(comboBox);

        // Add "OK" and "Cancel" buttons to a button box
        QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok, &dialog);
        layout->addWidget(buttonBox);

        QObject::connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);

        if (dialog.exec() == QDialog::Accepted) {
            // Return the selected value as an integer
            return comboBox->currentIndex();
        } else {
            // Return the default value if the dialog was cancelled
            return 0;
        }
    }

    int ControleurPartie::choisirContraint(JoueurEnum j, const std::vector<int>& options)
    {
        QDialog dialog;
        dialog.setWindowTitle("Choisir un indice de tuile");
        dialog.move(1300,300);
        dialog.setFixedSize(500,500);

        QComboBox* comboBox = new QComboBox;
        for (auto& o : options)
        {
            comboBox->addItem(QString("Tuile %1").arg(o));
        }
        comboBox->setCurrentIndex(0);

        QVBoxLayout* layout = new QVBoxLayout(&dialog);
        QLabel* label = new QLabel(QString("Joueur %1").arg(j+1), &dialog);
        layout->addWidget(label);
        layout->addWidget(comboBox);

        // Add "OK" and "Cancel" buttons to a button box
        QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok, &dialog);
        layout->addWidget(buttonBox);

        QObject::connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);

        if (dialog.exec() == QDialog::Accepted) {
            // Return the selected value as an integer
            return options.at(comboBox->currentIndex());
        } else {
            // Return -1 value if the dialog was cancelled
            return -1;
        }
    }

    void ControleurPartie::gererCarte(int& indiceCurrentBorne, int& indiceCarte, JoueurEnum indiceJoueur)
    {
        Joueur* joueurActuel{nullptr};
        if (indiceJoueur == JoueurEnum::joueur1)
            joueurActuel = partie->getJoueur1();
        else
        {
            joueurActuel = partie->getJoueur2();
        }
        indiceCarte = choisirIndiceCarte(indiceJoueur, joueurActuel->getNombreCartesTotal());
        if (indiceCarte == -1) return;

        CarteClan* carte = dynamic_cast<CarteClan*>(joueurActuel->getCarte(indiceCarte));

        //std::cout << "\nVeuillez choisir une borne: ";
        std::vector<int> bornesPasRemplieUnCote;
        partie->getIndicesBornesPasRemplieUnCote(indiceJoueur, bornesPasRemplieUnCote);
        if (bornesPasRemplieUnCote.empty()) return;
        indiceCurrentBorne = choisirContraint(indiceJoueur, bornesPasRemplieUnCote);
        if (indiceCurrentBorne != -1)
        {
            partie->getTuiles()[indiceCurrentBorne]->ajouterCarteClan(joueurActuel->getNumeroJoueur(), carte); //checkpoint2
            if (indiceJoueur == JoueurEnum::joueur1)
                vuesTuiles.at(indiceCurrentBorne)->setCarte(carte, indiceJoueur, partie->getTuiles().at(indiceCurrentBorne)->getNbCartesJoueur1()-1);
            else
                vuesTuiles.at(indiceCurrentBorne)->setCarte(carte, indiceJoueur, partie->getTuiles().at(indiceCurrentBorne)->getNbCartesJoueur2()-1);
            joueurActuel->enleverCarte(indiceCarte);
        }

    }

    void ControleurPartie::afficherGagnant()
    {
        JoueurEnum troisBornesAdjacentes{ partie->quiGagneTroisBornesAdjacentes()};
        JoueurEnum cinqBornesDispersees{ partie->quiGagneCinqBornesDispersees() };
        JoueurEnum gagnantFinal = (troisBornesAdjacentes > cinqBornesDispersees) ? troisBornesAdjacentes : cinqBornesDispersees;
        if (gagnantFinal == JoueurEnum::inconnu) gagnantFinal = (partie->getJoueur1()->getScore() > partie->getJoueur2()->getScore()) ? JoueurEnum::joueur1 : JoueurEnum::joueur2;

        QWidget window;
        QLabel labelJoueur(QString("Gagnant: joueur %1").arg(gagnantFinal+1), &window);
        labelJoueur.setAlignment(Qt::AlignCenter);
        window.setWindowTitle("Fenetre fin de jeu");
        window.resize(300, 200);
        window.show();
    }

    void ControleurPartie::lancer()
    {
        partie->distribuerCartesClan();
        for (size_t i{0}; i < partie->getJoueur1()->getNombreCartesTotal(); ++i)
        {
            vuesCartesJ1.at(i)->setCarte(partie->getJoueur1()->getCarte(i));
        }
        for (size_t i{0}; i < partie->getJoueur2()->getNombreCartesTotal(); ++i)
        {
            vuesCartesJ2.at(i)->setCarte(partie->getJoueur2()->getCarte(i));
        }
        for (auto& v : vuesCartesJ1) v->afficher();
        for (auto&v : vuesCartesJ2) v->afficher();
        Joueur* joueurActuel = partie->getJoueur1();
        JoueurEnum indiceJoueurActuel{JoueurEnum::joueur1};
        int indiceCurrentBorne{ 0 };
        int indiceCarte{ 0 };

        while (true)
        {
            if (partie->quiGagneCinqBornesDispersees() != JoueurEnum::inconnu || partie->quiGagneTroisBornesAdjacentes() != JoueurEnum::inconnu)
            {
                break;
            }
            for (auto& v : vuesTuiles)
            {
                v->mettreAJourCartes();
                v->mettreAJourCarteTactique();
            }
            vuePiocheClan->mettreAJour();
            QGraphicsTextItem* affichageJoueur = new QGraphicsTextItem{QString("Tour joueur %1").arg(indiceJoueurActuel+1)};
            affichageJoueur->setPos(50, 5);
            if (joueurActuel == partie->getJoueur1())
            {
                for (auto& v : vuesCartesJ1)    v->afficher();
                labelScoreJ1->setTexte(QString("Score joueur 1: %1").arg(partie->getJoueur1()->getScore()));
                for (auto& v : vuesCartesJ2)    v->cacher();
            }
            else
            {
                for (auto& v : vuesCartesJ2)    v->afficher();
                labelScoreJ2->setTexte(QString("Score joueur 2: %1").arg(partie->getJoueur2()->getScore()));
                for (auto& v : vuesCartesJ1)    v->cacher();
            }
            gererCarte(indiceCurrentBorne, indiceCarte, indiceJoueurActuel);
            if (partie->getTuiles()[indiceCurrentBorne]->estComplete() && partie->getTuiles()[indiceCurrentBorne]->evaluer() == JoueurEnum::inconnu) {
                // si borne complete, et qu'on a pas traite cette borne
                partie->quandBorneRemplie(indiceCurrentBorne);
            }
            partie->distribuerCartesClan();
            for (size_t i{0}; i < partie->getJoueur1()->getNombreCartesTotal(); ++i)
            {
                vuesCartesJ1.at(i)->setCarte(partie->getJoueur1()->getCarte(i));
            }
            for (size_t i{0}; i < partie->getJoueur2()->getNombreCartesTotal(); ++i)
            {
                vuesCartesJ2.at(i)->setCarte(partie->getJoueur2()->getCarte(i));
            }

            // changer le joueur
            if (indiceJoueurActuel == JoueurEnum::joueur1) joueurActuel = partie->getJoueur2();
            else if (indiceJoueurActuel == JoueurEnum::joueur2) joueurActuel = partie->getJoueur1();
            indiceJoueurActuel = (indiceJoueurActuel == JoueurEnum::joueur1) ? JoueurEnum::joueur2 : JoueurEnum::joueur1;

        }
        afficherGagnant();
    }
}
