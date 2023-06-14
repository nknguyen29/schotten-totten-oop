#pragma once

#include <QMainWindow>
#include "ui_SchottenTottenApp.h"

class SchottenTottenApp : public QMainWindow
{
    Q_OBJECT

public:
    SchottenTottenApp(QWidget *parent = nullptr);
    ~SchottenTottenApp();

private:
    Ui::SchottenTottenAppClass ui;
};
