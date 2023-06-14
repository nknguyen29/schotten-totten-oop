#ifndef VUE_JEU_H
#define VUE_JEU_H

#include "ui_SchottenTottenApp.h"
#include "vue_partie.h"
#include <QMainWindow>

namespace SchottenTotten
{
    class VueJeu : public QMainWindow
    {
        Q_OBJECT

    public:
        VueJeu(QWidget* parent = nullptr);
        ~VueJeu();

        void miseEnPageJeu();

    private:
        Ui::SchottenTottenAppClass ui;
    };
}

#endif
