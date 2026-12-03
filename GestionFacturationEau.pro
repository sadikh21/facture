QT += core widgets sql

CONFIG += c++17

TARGET = GestionFacturationEau
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    client.cpp \
    compteur.cpp \
    abonnement.cpp \
    facture.cpp \
    facturation.cpp \
    prelevement.cpp \
    user.cpp \
    clientmanager.cpp \
    compteurmanager.cpp \
    abonnementmanager.cpp \
    facturationmanager.cpp \
    databasemanager.cpp

HEADERS += \
    mainwindow.h \
    client.h \
    compteur.h \
    abonnement.h \
    facture.h \
    facturation.h \
    prelevement.h \
    user.h \
    clientmanager.h \
    compteurmanager.h \
    abonnementmanager.h \
    facturationmanager.h \
    databasemanager.h