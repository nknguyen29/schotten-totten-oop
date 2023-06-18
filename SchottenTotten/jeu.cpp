#include "jeu.h"
#include "vue_carte.h"
#include "vue_defausse.h"
#include "vue_tuile.h"
#include "vue_pioche.h"
#include "vue_joueur.h"
#include "vue_partie.h"
#include "bouton.h"
#include "controleur_partie.h"
#include <QGraphicsItem>
#include <QPixmap>

Jeu::Jeu(QWidget* parent) : QGraphicsView(parent)
{
    // mettre en page l'ecran
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFixedSize(1920, 960);

    // initialiser la scene
    scene = new QGraphicsScene();
    scene->setSceneRect(0,0,1900, 960);
    QPixmap backgroundImage("./schotten-teaseur.jpg");
    QBrush backgroundBrush(backgroundImage);
    scene->setBackgroundBrush(backgroundBrush);
    setScene(scene);

}

void Jeu::demarrer()
{
    // effacer l'ecran
    scene->clear();
    QColor backgroundColor(Qt::white);
    QBrush backgroundBrush(backgroundColor);
    scene->setBackgroundBrush(backgroundBrush);

    Partie* partie = new Partie{6};

    int nbTuiles = partie->getNbTuiles();
    int largeurCarte = 60;
    int hauteurCarte = 90;
    int largeurZoneTuiles = largeurCarte*nbTuiles*1.5;
    int hauteurZoneTuiles = hauteurCarte*4+largeurCarte+10;
    //int largeurZoneJoueur = largeurCarte*3*1.1;
    int hauteurZoneJoueur = hauteurCarte*3;

    std::vector<VueTuile*> vuesTuiles;
    VuePiocheClan* vuePiocheClan;

    ImageScore* labelScoreJ1;
    ImageScore* labelScoreJ2;

    for (int i{ 0 }; i < nbTuiles; ++i)
    {
        VueTuile* vueTuile = new VueTuile( QRectF(i*largeurCarte*1.5, 5, largeurCarte*1.1, hauteurZoneTuiles), (partie->getTuiles().at(i)) );
        vuesTuiles.push_back(vueTuile);
    }

    std::vector<VueCarte*> vuesCartesJ1;
    int n = 6;
    for (size_t i{ 0 }; i < n; ++i)
    {
        VueCarte* vue = new VueCarte{ QRectF(largeurZoneTuiles+100+(i%3)*largeurCarte,  10+(i/3)*hauteurCarte, largeurCarte, hauteurCarte), partie->getJoueur1()->getCarte(i) };
        vuesCartesJ1.push_back(vue);
    }
    std::vector<VueCarte*> vuesCartesJ2;
    for (size_t i{ 0 }; i < n; ++i)
    {
        VueCarte* vue = new VueCarte{ QRectF(largeurZoneTuiles+100+(i%3)*largeurCarte, hauteurZoneJoueur+250+(i/3)*hauteurCarte, largeurCarte, hauteurCarte), partie->getJoueur2()->getCarte(i) };
        vuesCartesJ2.push_back(vue);
    }
    labelScoreJ1 = new ImageScore{ QRectF(largeurZoneTuiles+100, 0.9*hauteurZoneJoueur, 150, 70), QString("Score joueur 1: %1").arg(partie->getJoueur1()->getScore()) };

    labelScoreJ2 = new ImageScore{ QRectF(largeurZoneTuiles+100, 2*hauteurZoneJoueur+20+(n/3)*hauteurCarte, 150, 70), QString("Score joueur 2: %1").arg(partie->getJoueur2()->getScore()) };

    vuePiocheClan = new VuePiocheClan{QRectF(largeurZoneTuiles+100, hauteurZoneJoueur+100, largeurCarte, hauteurCarte), partie->getPiocheClan()};

    for (auto& t : vuesTuiles)
    {
        scene->addItem(t);
    }
    for (auto& c : vuesCartesJ1)
    {
        scene->addItem(c);
    }
    for (auto& c : vuesCartesJ2)
    {
        scene->addItem(c);
    }
    scene->addItem(vuePiocheClan);
    scene->addItem(labelScoreJ1);
    scene->addItem(labelScoreJ2);
    //CarteClan c1{rouge, huit};
    //vuesTuiles.at(0)->setCarte(&c1, joueur1, 0);
    ControleurPartie* controleur = new ControleurPartie(partie, vuesTuiles, vuesCartesJ1, vuesCartesJ2, vuePiocheClan, labelScoreJ1, labelScoreJ2);
    controleur->lancer();
}

void Jeu::afficherMenuPrincipal()
{
    // creer le Titre du Jeu
    QGraphicsTextItem* titre = new QGraphicsTextItem(QString("Schotten Totten"));
    QFont titleFont("comic sans", 50);
    titre->setFont(titleFont);

    int txPos = this->width()/2 - titre->boundingRect().width()/2;
    int tyPos = 150;
    titre->setPos(txPos, tyPos);
    scene->addItem(titre);

    Bouton* boutonJouer = new Bouton(QString("Jouer"));
    int bxPos1 = this->width()/2 - boutonJouer->boundingRect().width()/2;
    int byPos1 = 275;
    boutonJouer->setPos(bxPos1, byPos1);
    connect(boutonJouer, &Bouton::clicked, this, &Jeu::demarrer);
    scene->addItem(boutonJouer);

    Bouton* boutonQuit = new Bouton(QString("Quitter"));
    int bxPos2 = this->width()/2 - boutonQuit->boundingRect().width()/2;
    int byPos2 = 350;
    boutonQuit->setPos(bxPos2, byPos2);
    connect(boutonQuit, &Bouton::clicked, this, &Jeu::close);
    scene->addItem(boutonQuit);

    QColor backgroundColor(QColor(102,255,102));
    QBrush backgroundBrush(backgroundColor);
    scene->setBackgroundBrush(backgroundBrush);

}
