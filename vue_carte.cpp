#include "vue_carte.h"
#include <QPalette>

namespace SchottenTotten
{
    VueCarte::VueCarte(const Carte& c, QWidget* parent) : QPushButton(parent), carte(&c)
    {
        setBackgroundRole(QPalette::Base);
        setAutoFillBackground(true);
        setFixedSize(120, 200);
        connect(this, SIGNAL(clicked()), this, SLOT(clickedEvent()));
        setCheckable(true);
    }

    VueCarte::VueCarte(QWidget* parent) : QPushButton(parent)
    {
        setBackgroundRole(QPalette::Base);
        setAutoFillBackground(true);
        setFixedSize(120, 200);
        connect(this, SIGNAL(clicked()), this, SLOT(clickedEvent()));
        setCheckable(false);
    }
}