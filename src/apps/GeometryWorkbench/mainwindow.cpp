#include "mainwindow.h"
#include "globuswidget.h"
#include <QMenuBar>
#include <QMenu>
#include <QAction>

MainWindow::MainWindow() {
    auto* globus = new GlobusWidget(this);
    setCentralWidget(globus);

    auto* viewMenu = menuBar()->addMenu(tr("&View"));

    auto* actTex = viewMenu->addAction(tr("Texture"));
    actTex->setCheckable(true);
    actTex->setChecked(true);
    connect(actTex, &QAction::toggled, globus, &GlobusWidget::setUseTexture);

    auto* actLit = viewMenu->addAction(tr("Lighting"));
    actLit->setCheckable(true);
    actLit->setChecked(true);
    connect(actLit, &QAction::toggled, globus, &GlobusWidget::setUseLighting);

    setWindowTitle(tr("OpenGL Globus"));
    resize(1024, 768);
}
