#ifndef PARTIE_H
#define PARTIE_H

#include <QWidget>

namespace SchottenTotten
{
    class VuePartie : public QWidget
    {
        Q_OBJECT

    public:
        VuePartie(QWidget* parent = nullptr) : QWidget(parent) {}
        virtual ~VuePartie() {}

        virtual void miseEnPagePartie() = 0;
    };

    class VuePartieNormale : public VuePartie
    {
    public:
        VuePartieNormale(QWidget* parent = nullptr);

        void miseEnPagePartie() override;
    };

    class VuePartieTactique : public VuePartie
    {
    public:
        VuePartieTactique(QWidget* parent = nullptr);

        void miseEnPagePartie() override;
    };
}

#endif
