#ifndef VUE_CARTE_H
#define VUE_CARTE_H

#include "carte.h"
#include <QPushButton>
#include <QPen>
#include <QBrush>


namespace SchottenTotten
{
	class VueCarte : public QPushButton
	{
		Q_OBJECT
    public:
        VueCarte(const Carte& c, QWidget* parent = nullptr);
        explicit VueCarte(QWidget* parent = nullptr);
        // affecter une nouvelle carte à la vue
        void setCarte(const Carte& c) { setCheckable(true); setChecked(false); carte = &c; update(); }
        // vue sans carte
        void setNoCarte() { carte = nullptr; setCheckable(false); update(); }
        const Carte& getCarte() const { return *carte; }
        bool cartePresente() const { return carte != nullptr; }
    protected:
        virtual void paintEvent(QPaintEvent* event) = 0;
    private:
        const Carte* carte{ nullptr };
        QPen pen;
        QBrush brush;
    signals:
        // quand la vude de carte est cliquée, elle émet un signal en transmettant son adresse
        void carteClicked(VueCarte*);
    public slots:
    private slots:
        void clickedEvent()
        {
            emit carteClicked(this);
        }

	};
}

#endif
