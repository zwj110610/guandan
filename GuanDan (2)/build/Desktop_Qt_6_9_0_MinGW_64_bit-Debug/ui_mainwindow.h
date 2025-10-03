/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionNewGame;
    QAction *actionRules;
    QAction *actionExit;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *topLayout;
    QLabel *labelHint;
    QLabel *labelMultiplier;
    QPushButton *btnSettings;
    QPushButton *btnSound;
    QHBoxLayout *mainLayout;
    QVBoxLayout *leftLayout;
    QLabel *labelRemaining;
    QListWidget *listWidgetRemaining;
    QLabel *labelRank;
    QListWidget *listWidgetRank;
    QVBoxLayout *centerLayout;
    QHBoxLayout *aiPlayersLayout;
    QLabel *labelAI1;
    QLabel *labelAI2;
    QLabel *labelAI3;
    QListWidget *listWidgetCurrentPlay;
    QListWidget *listWidgetHand;
    QVBoxLayout *rightControlLayout;
    QPushButton *btnPlay;
    QPushButton *btnPass;
    QPushButton *btnHint;
    QMenuBar *menubar;
    QMenu *menuGame;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1200, 800);
        actionNewGame = new QAction(MainWindow);
        actionNewGame->setObjectName("actionNewGame");
        actionRules = new QAction(MainWindow);
        actionRules->setObjectName("actionRules");
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        topLayout = new QHBoxLayout();
        topLayout->setObjectName("topLayout");
        labelHint = new QLabel(centralwidget);
        labelHint->setObjectName("labelHint");

        topLayout->addWidget(labelHint);

        labelMultiplier = new QLabel(centralwidget);
        labelMultiplier->setObjectName("labelMultiplier");

        topLayout->addWidget(labelMultiplier);

        btnSettings = new QPushButton(centralwidget);
        btnSettings->setObjectName("btnSettings");

        topLayout->addWidget(btnSettings);

        btnSound = new QPushButton(centralwidget);
        btnSound->setObjectName("btnSound");

        topLayout->addWidget(btnSound);


        verticalLayout->addLayout(topLayout);

        mainLayout = new QHBoxLayout();
        mainLayout->setObjectName("mainLayout");
        leftLayout = new QVBoxLayout();
        leftLayout->setObjectName("leftLayout");
        labelRemaining = new QLabel(centralwidget);
        labelRemaining->setObjectName("labelRemaining");

        leftLayout->addWidget(labelRemaining);

        listWidgetRemaining = new QListWidget(centralwidget);
        listWidgetRemaining->setObjectName("listWidgetRemaining");
        listWidgetRemaining->setMinimumSize(QSize(200, 300));

        leftLayout->addWidget(listWidgetRemaining);

        labelRank = new QLabel(centralwidget);
        labelRank->setObjectName("labelRank");

        leftLayout->addWidget(labelRank);

        listWidgetRank = new QListWidget(centralwidget);
        listWidgetRank->setObjectName("listWidgetRank");
        listWidgetRank->setMinimumSize(QSize(200, 200));

        leftLayout->addWidget(listWidgetRank);


        mainLayout->addLayout(leftLayout);

        centerLayout = new QVBoxLayout();
        centerLayout->setObjectName("centerLayout");
        aiPlayersLayout = new QHBoxLayout();
        aiPlayersLayout->setObjectName("aiPlayersLayout");
        labelAI1 = new QLabel(centralwidget);
        labelAI1->setObjectName("labelAI1");

        aiPlayersLayout->addWidget(labelAI1);

        labelAI2 = new QLabel(centralwidget);
        labelAI2->setObjectName("labelAI2");

        aiPlayersLayout->addWidget(labelAI2);

        labelAI3 = new QLabel(centralwidget);
        labelAI3->setObjectName("labelAI3");

        aiPlayersLayout->addWidget(labelAI3);


        centerLayout->addLayout(aiPlayersLayout);

        listWidgetCurrentPlay = new QListWidget(centralwidget);
        listWidgetCurrentPlay->setObjectName("listWidgetCurrentPlay");
        listWidgetCurrentPlay->setMinimumSize(QSize(400, 200));

        centerLayout->addWidget(listWidgetCurrentPlay);

        listWidgetHand = new QListWidget(centralwidget);
        listWidgetHand->setObjectName("listWidgetHand");
        listWidgetHand->setFlow(QListView::LeftToRight);
        listWidgetHand->setMinimumSize(QSize(800, 150));

        centerLayout->addWidget(listWidgetHand);


        mainLayout->addLayout(centerLayout);

        rightControlLayout = new QVBoxLayout();
        rightControlLayout->setObjectName("rightControlLayout");
        btnPlay = new QPushButton(centralwidget);
        btnPlay->setObjectName("btnPlay");
        btnPlay->setMinimumSize(QSize(100, 40));

        rightControlLayout->addWidget(btnPlay);

        btnPass = new QPushButton(centralwidget);
        btnPass->setObjectName("btnPass");
        btnPass->setMinimumSize(QSize(100, 40));

        rightControlLayout->addWidget(btnPass);

        btnHint = new QPushButton(centralwidget);
        btnHint->setObjectName("btnHint");
        btnHint->setMinimumSize(QSize(100, 40));

        rightControlLayout->addWidget(btnHint);


        mainLayout->addLayout(rightControlLayout);


        verticalLayout->addLayout(mainLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1200, 22));
        menuGame = new QMenu(menubar);
        menuGame->setObjectName("menuGame");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuGame->menuAction());
        menuGame->addAction(actionNewGame);
        menuGame->addAction(actionRules);
        menuGame->addSeparator();
        menuGame->addAction(actionExit);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\346\216\274\350\233\213", nullptr));
        actionNewGame->setText(QCoreApplication::translate("MainWindow", "\346\226\260\346\270\270\346\210\217", nullptr));
        actionRules->setText(QCoreApplication::translate("MainWindow", "\350\247\204\345\210\231\350\257\264\346\230\216", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
        labelHint->setText(QCoreApplication::translate("MainWindow", "\345\275\223\345\211\215\350\275\256\345\210\260\347\216\251\345\256\266: 1", nullptr));
        labelMultiplier->setText(QCoreApplication::translate("MainWindow", "\345\275\223\345\211\215\345\200\215\346\225\260\357\274\2321", nullptr));
        btnSettings->setText(QCoreApplication::translate("MainWindow", "\350\256\276\347\275\256", nullptr));
        btnSound->setText(QCoreApplication::translate("MainWindow", "\345\205\263\351\227\255\351\237\263\346\225\210", nullptr));
        labelRemaining->setText(QCoreApplication::translate("MainWindow", "\345\211\251\344\275\231\347\211\214\346\225\260", nullptr));
        labelRank->setText(QCoreApplication::translate("MainWindow", "\346\216\222\350\241\214\346\246\234", nullptr));
        labelAI1->setText(QCoreApplication::translate("MainWindow", "AI 1", nullptr));
        labelAI2->setText(QCoreApplication::translate("MainWindow", "AI 2", nullptr));
        labelAI3->setText(QCoreApplication::translate("MainWindow", "AI 3", nullptr));
        btnPlay->setText(QCoreApplication::translate("MainWindow", "\345\207\272\347\211\214", nullptr));
        btnPass->setText(QCoreApplication::translate("MainWindow", "\350\267\263\350\277\207", nullptr));
        btnHint->setText(QCoreApplication::translate("MainWindow", "\346\217\220\347\244\272", nullptr));
        menuGame->setTitle(QCoreApplication::translate("MainWindow", "\346\270\270\346\210\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
