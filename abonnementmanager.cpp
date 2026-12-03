#include "abonnementmanager.h"
#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QVariant>
#include <QDate>

AbonnementManager::AbonnementManager(QObject *parent)
    : QObject(parent)
{
}

bool AbonnementManager::creerAbonnement(int idClient, const QString& numCompteur)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    // Vérifier si l'abonnement existe déjà
    query.prepare("SELECT COUNT(*) FROM Abonnement WHERE idClient = ? AND numCompteur = ?");
    query.addBindValue(idClient);
    query.addBindValue(numCompteur);
    
    if (query.exec() && query.next() && query.value(0).toInt() > 0) {
        QMessageBox::warning(nullptr, "Avertissement", "Cet abonnement existe déjà!");
        return false;
    }
    
    // Créer l'abonnement
    query.prepare("INSERT INTO Abonnement (idClient, numCompteur, date_abonnement) VALUES (?, ?, ?)");
    query.addBindValue(idClient);
    query.addBindValue(numCompteur);
    query.addBindValue(QDate::currentDate());
    
    if (query.exec()) {
        emit abonnementCree();
        QMessageBox::information(nullptr, "Succès", "Abonnement créé avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la création de l'abonnement: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool AbonnementManager::supprimerAbonnement(int idAbonnement)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("DELETE FROM Abonnement WHERE id = ?");
    query.addBindValue(idAbonnement);
    
    if (query.exec()) {
        emit abonnementSupprime();
        QMessageBox::information(nullptr, "Succès", "Abonnement supprimé avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la suppression de l'abonnement: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool AbonnementManager::supprimerAbonnementClient(int idClient, const QString& numCompteur)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("DELETE FROM Abonnement WHERE idClient = ? AND numCompteur = ?");
    query.addBindValue(idClient);
    query.addBindValue(numCompteur);
    
    if (query.exec()) {
        emit abonnementSupprime();
        QMessageBox::information(nullptr, "Succès", "Abonnement supprimé avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la suppression de l'abonnement: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

QList<Abonnement> AbonnementManager::obtenirAbonnementsClient(int idClient)
{
    QList<Abonnement> abonnements;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Abonnement WHERE idClient = ? ORDER BY date_abonnement DESC");
    query.addBindValue(idClient);
    
    if (query.exec()) {
        while (query.next()) {
            Abonnement abonnement;
            abonnement.setId(query.value("id").toInt());
            abonnement.setIdClient(query.value("idClient").toInt());
            abonnement.setNumCompteur(query.value("numCompteur").toString());
            abonnement.setDateAbonnement(query.value("date_abonnement").toDate());
            abonnements.append(abonnement);
        }
    }
    
    return abonnements;
}

QList<Abonnement> AbonnementManager::obtenirAbonnementsCompteur(const QString& numCompteur)
{
    QList<Abonnement> abonnements;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Abonnement WHERE numCompteur = ? ORDER BY date_abonnement DESC");
    query.addBindValue(numCompteur);
    
    if (query.exec()) {
        while (query.next()) {
            Abonnement abonnement;
            abonnement.setId(query.value("id").toInt());
            abonnement.setIdClient(query.value("idClient").toInt());
            abonnement.setNumCompteur(query.value("numCompteur").toString());
            abonnement.setDateAbonnement(query.value("date_abonnement").toDate());
            abonnements.append(abonnement);
        }
    }
    
    return abonnements;
}

QList<Abonnement> AbonnementManager::obtenirTousLesAbonnements()
{
    QList<Abonnement> abonnements;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Abonnement ORDER BY date_abonnement DESC");
    
    if (query.exec()) {
        while (query.next()) {
            Abonnement abonnement;
            abonnement.setId(query.value("id").toInt());
            abonnement.setIdClient(query.value("idClient").toInt());
            abonnement.setNumCompteur(query.value("numCompteur").toString());
            abonnement.setDateAbonnement(query.value("date_abonnement").toDate());
            abonnements.append(abonnement);
        }
    }
    
    return abonnements;
}