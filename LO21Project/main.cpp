#include "vue_jeu.h"
#include "carte.h"
#include "ensemble_cartes.h"
#include <QtWidgets/QApplication>
#include <iostream>

using namespace SchottenTotten;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    VueJeu j;
    return a.exec();
}
