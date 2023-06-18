#ifndef JEU_H
#define JEU_H

#include "enums.h"
#include <QGraphicsView>
#include <QGraphicsScene>

using namespace SchottenTotten;

class Jeu : public QGraphicsView
{
    Q_OBJECT
private:
    QGraphicsScene* scene;
    JoueurEnum tourDeQui{JoueurEnum::inconnu};

public:
    // constructeur et destructeur
    Jeu(QWidget* parent=nullptr);
    ~Jeu() {}

    //methodes

    void afficherMenuPrincipal();
public slots:
    void demarrer();
};

#endif // JEU_H
