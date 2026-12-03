#include <QApplication>
#include <QMessageBox>
#include <QStyleFactory>
#include <QPalette>
#include "mainwindow.h"
#include "logindialog.h"
#include "databasemanager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Configuration de l'application
    app.setApplicationName("Gestion Facturation Eau");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("Collectivité Eau");
    
    // Style moderne
    app.setStyle(QStyleFactory::create("Fusion"));
    
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(25, 25, 25));
    darkPalette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    // app.setPalette(darkPalette); // Commenté pour garder le thème clair
    
    // Initialiser la base de données
    if (!DatabaseManager::getInstance().initDatabase()) {
        QMessageBox::critical(nullptr, "Erreur Critique", 
            "Impossible d'initialiser la base de données !\nL'application va se fermer.");
        return -1;
    }
    
    // Afficher la fenêtre de connexion
    LoginDialog loginDialog;
    
    if (loginDialog.exec() == QDialog::Accepted) {
        // Connexion réussie, ouvrir l'application principale
        MainWindow window;
        
        // Afficher message de bienvenue
        QString utilisateur = loginDialog.getUtilisateurConnecte();
        window.setWindowTitle(QString("Gestion Facturation Eau - Connecté: %1").arg(utilisateur));
        
        QMessageBox::information(&window, "Bienvenue", 
            QString("Bienvenue %1 !\n\n🌊 Système de Gestion Facturation Eau 🌊\n\n"
                   "Fonctionnalités disponibles:\n"
                   "✅ Gestion des clients\n"
                   "✅ Gestion des compteurs\n"
                   "✅ Gestion des abonnements\n"
                   "✅ Facturation complète\n"
                   "✅ Suivi des paiements\n"
                   "✅ Relevés de compteurs").arg(utilisateur));
        
        window.show();
        return app.exec();
    } else {
        // Connexion annulée ou échouée
        return 0;
    }
}