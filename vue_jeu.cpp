#include "vue_jeu.h"
#include <QObject>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

namespace SchottenTotten
{
    VueJeu::VueJeu(QWidget* parent)
        : QMainWindow(parent)
    {
        ui.setupUi(this);
        setWindowTitle("Schotten Totten");
        resize(1600, 1000);

        miseEnPageJeu();

        show();

    }

    VueJeu::~VueJeu() {}

    void VueJeu::miseEnPageJeu()
    {
        QWidget* fenetre = new QWidget(this);

        QPushButton* boutonQuitter = new QPushButton("Quitter", this);
        boutonQuitter->resize(100, 50);
        QObject::connect(boutonQuitter, &QPushButton::clicked, &QApplication::quit);

        VuePartieTactique* partie = new VuePartieTactique(this);

        QVBoxLayout* arrangement = new QVBoxLayout(fenetre);
        arrangement->addWidget(boutonQuitter);
        arrangement->addWidget(partie);

        fenetre->setLayout(arrangement);
        setCentralWidget(fenetre);
    }

}