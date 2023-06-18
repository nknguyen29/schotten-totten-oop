QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    bouton.cpp \
    carte.cpp \
    controleur_partie.cpp \
    ensemble_cartes.cpp \
    jeu.cpp \
    joueur.cpp \
    main.cpp \
    mainwindow.cpp \
    partie.cpp \
    pioche.cpp \
    tuile.cpp \
    vue_carte.cpp \
    vue_defausse.cpp \
    vue_joueur.cpp \
    vue_partie.cpp \
    vue_pioche.cpp \
    vue_tuile.cpp

HEADERS += \
    bouton.h \
    carte.h \
    controleur_partie.h \
    defausse.h \
    ensemble_cartes.h \
    enums.h \
    image_nbtactiques.h \
    image_score.h \
    image_tuile.h \
    jeu.h \
    joueur.h \
    mainwindow.h \
    partie.h \
    pioche.h \
    tuile.h \
    vue_carte.h \
    vue_defausse.h \
    vue_joueur.h \
    vue_partie.h \
    vue_pioche.h \
    vue_tuile.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
