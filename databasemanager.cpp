#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QDir>

DatabaseManager& DatabaseManager::getInstance()
{
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::DatabaseManager()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("gestion_eau.db");
}

DatabaseManager::~DatabaseManager()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DatabaseManager::initDatabase()
{
    if (!m_db.open()) {
        QMessageBox::critical(nullptr, "Erreur Base de Données", 
            "Impossible d'ouvrir la base de données: " + m_db.lastError().text());
        return false;
    }
    
    return createTables();
}

QSqlDatabase DatabaseManager::getDatabase()
{
    return m_db;
}

bool DatabaseManager::createTables()
{
    QSqlQuery query(m_db);
    
    // Table User
    QString createUserTable = R"(
        CREATE TABLE IF NOT EXISTS User (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            nom TEXT NOT NULL,
            prenom TEXT NOT NULL,
            email TEXT UNIQUE NOT NULL,
            civilite TEXT,
            password TEXT NOT NULL
        )
    )";
    
    // Table Client
    QString createClientTable = R"(
        CREATE TABLE IF NOT EXISTS Client (
            idClient INTEGER PRIMARY KEY AUTOINCREMENT,
            nom TEXT NOT NULL,
            prenom TEXT NOT NULL,
            adresse TEXT NOT NULL,
            telephone TEXT
        )
    )";
    
    // Table Compteur
    QString createCompteurTable = R"(
        CREATE TABLE IF NOT EXISTS Compteur (
            numCompteur TEXT PRIMARY KEY,
            attributComp TEXT,
            ancienIndex INTEGER DEFAULT 0,
            serie TEXT,
            archive INTEGER DEFAULT 0
        )
    )";
    
    // Table Abonnement
    QString createAbonnementTable = R"(
        CREATE TABLE IF NOT EXISTS Abonnement (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            idClient INTEGER,
            numCompteur TEXT,
            date_abonnement DATE DEFAULT CURRENT_DATE,
            FOREIGN KEY (idClient) REFERENCES Client(idClient),
            FOREIGN KEY (numCompteur) REFERENCES Compteur(numCompteur)
        )
    )";
    
    // Table Facturation
    QString createFacturationTable = R"(
        CREATE TABLE IF NOT EXISTS Facturation (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            date_paiement DATE,
            numCompteur TEXT,
            idFacture INTEGER,
            idClient INTEGER,
            mensualite REAL,
            FOREIGN KEY (numCompteur) REFERENCES Compteur(numCompteur),
            FOREIGN KEY (idClient) REFERENCES Client(idClient),
            FOREIGN KEY (idFacture) REFERENCES Facture(idFacture)
        )
    )";
    
    // Table Prelevement
    QString createPrelevementTable = R"(
        CREATE TABLE IF NOT EXISTS Prelevement (
            idPreleve INTEGER PRIMARY KEY AUTOINCREMENT,
            datePrelevement DATE DEFAULT CURRENT_DATE,
            numCompteur TEXT,
            newIndex INTEGER,
            ancienIndex INTEGER,
            FOREIGN KEY (numCompteur) REFERENCES Compteur(numCompteur)
        )
    )";
    
    // Table Facture
    QString createFactureTable = R"(
        CREATE TABLE IF NOT EXISTS Facture (
            idFacture INTEGER PRIMARY KEY AUTOINCREMENT,
            numCompteur TEXT,
            idClient INTEGER,
            soldeAnterieur REAL DEFAULT 0,
            consommation INTEGER DEFAULT 0,
            montant REAL DEFAULT 0,
            date_creation DATE DEFAULT CURRENT_DATE,
            FOREIGN KEY (numCompteur) REFERENCES Compteur(numCompteur),
            FOREIGN KEY (idClient) REFERENCES Client(idClient)
        )
    )";
    
    // Créer les tables
    QStringList tables = {
        createUserTable,
        createClientTable, 
        createCompteurTable,
        createAbonnementTable,
        createFacturationTable,
        createPrelevementTable,
        createFactureTable
    };
    
    for (const QString& tableQuery : tables) {
        if (!query.exec(tableQuery)) {
            QMessageBox::critical(nullptr, "Erreur Création Tables", 
                "Erreur lors de la création des tables: " + query.lastError().text());
            return false;
        }
    }
    
    QMessageBox::information(nullptr, "Base de Données", "Base de données initialisée avec succès!");
    return true;
}