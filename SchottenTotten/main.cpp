#include "mainwindow.h"
#include "jeu.h"
#include <QApplication>

Jeu* jeu;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //MainWindow w;
    //w.show();
    jeu = new Jeu();
    jeu->show();
    jeu->afficherMenuPrincipal();
    //jeu->demarrer();

    return a.exec();
}
