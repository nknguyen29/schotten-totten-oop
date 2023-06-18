#ifndef VUE_TUILE_H
#define VUE_TUILE_H

#include "tuile.h"
#include "vue_carte.h"
#include "enums.h"
#include "image_tuile.h"
#include <vector>
#include <QWidget>
#include <QPushButton>

namespace SchottenTotten
{
class VueTuile : public QGraphicsItemGroup
{
private:
    int numero{ 0 };
    Tuile* tuile{ nullptr };
    std::vector<VueCarte*> vueCartesJ1;
    std::vector<VueCarte*> vueCartesJ2;
    ImageTuile* imageTuile;
    QRectF dimension;
public:
    explicit VueTuile(QRectF dim, Tuile* t, QGraphicsItem* parent=nullptr);
    ~VueTuile();

    QRectF boundingRect() const override
    {
        return QRectF(dimension.x(), dimension.y(), dimension.width(), dimension.height());
    }

    void setCarte(Carte* c, JoueurEnum j, size_t indice);

    void mettreAJourCarteTactique();
    void mettreAJourCartes();

    void enleverCarte(JoueurEnum j, size_t indice);
};
}

#endif

