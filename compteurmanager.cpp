#include "compteurmanager.h"
#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QVariant>

CompteurManager::CompteurManager(QObject *parent)
    : QObject(parent)
{
}

bool CompteurManager::ajouterCompteur(const Compteur& compteur)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("INSERT INTO Compteur (numCompteur, attributComp, ancienIndex, serie, archive) VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(compteur.getNumCompteur());
    query.addBindValue(compteur.getAttributComp());
    query.addBindValue(compteur.getAncienIndex());
    query.addBindValue(compteur.getSerie());
    query.addBindValue(compteur.isArchive() ? 1 : 0);
    
    if (query.exec()) {
        emit compteurAjoute();
        QMessageBox::information(nullptr, "Succès", "Compteur ajouté avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de l'ajout du compteur: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool CompteurManager::modifierCompteur(const Compteur& compteur)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("UPDATE Compteur SET attributComp = ?, ancienIndex = ?, serie = ?, archive = ? WHERE numCompteur = ?");
    query.addBindValue(compteur.getAttributComp());
    query.addBindValue(compteur.getAncienIndex());
    query.addBindValue(compteur.getSerie());
    query.addBindValue(compteur.isArchive() ? 1 : 0);
    query.addBindValue(compteur.getNumCompteur());
    
    if (query.exec()) {
        emit compteurModifie();
        QMessageBox::information(nullptr, "Succès", "Compteur modifié avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la modification du compteur: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool CompteurManager::supprimerCompteur(const QString& numCompteur)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("DELETE FROM Compteur WHERE numCompteur = ?");
    query.addBindValue(numCompteur);
    
    if (query.exec()) {
        emit compteurSupprime();
        QMessageBox::information(nullptr, "Succès", "Compteur supprimé avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la suppression du compteur: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool CompteurManager::archiverCompteur(const QString& numCompteur)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("UPDATE Compteur SET archive = 1 WHERE numCompteur = ?");
    query.addBindValue(numCompteur);
    
    if (query.exec()) {
        emit compteurArchive();
        QMessageBox::information(nullptr, "Succès", "Compteur archivé avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de l'archivage du compteur: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool CompteurManager::desarchiverCompteur(const QString& numCompteur)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("UPDATE Compteur SET archive = 0 WHERE numCompteur = ?");
    query.addBindValue(numCompteur);
    
    if (query.exec()) {
        emit compteurModifie();
        QMessageBox::information(nullptr, "Succès", "Compteur désarchivé avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors du désarchivage du compteur: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

Compteur CompteurManager::obtenirCompteur(const QString& numCompteur)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Compteur WHERE numCompteur = ?");
    query.addBindValue(numCompteur);
    
    if (query.exec() && query.next()) {
        Compteur compteur;
        compteur.setNumCompteur(query.value("numCompteur").toString());
        compteur.setAttributComp(query.value("attributComp").toString());
        compteur.setAncienIndex(query.value("ancienIndex").toInt());
        compteur.setSerie(query.value("serie").toString());
        compteur.setArchive(query.value("archive").toInt() == 1);
        return compteur;
    }
    
    return Compteur(); // Retourne un compteur vide si non trouvé
}

QList<Compteur> CompteurManager::obtenirTousLesCompteurs()
{
    QList<Compteur> compteurs;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Compteur ORDER BY numCompteur");
    
    if (query.exec()) {
        while (query.next()) {
            Compteur compteur;
            compteur.setNumCompteur(query.value("numCompteur").toString());
            compteur.setAttributComp(query.value("attributComp").toString());
            compteur.setAncienIndex(query.value("ancienIndex").toInt());
            compteur.setSerie(query.value("serie").toString());
            compteur.setArchive(query.value("archive").toInt() == 1);
            compteurs.append(compteur);
        }
    }
    
    return compteurs;
}

QList<Compteur> CompteurManager::obtenirCompteursActifs()
{
    QList<Compteur> compteurs;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Compteur WHERE archive = 0 ORDER BY numCompteur");
    
    if (query.exec()) {
        while (query.next()) {
            Compteur compteur;
            compteur.setNumCompteur(query.value("numCompteur").toString());
            compteur.setAttributComp(query.value("attributComp").toString());
            compteur.setAncienIndex(query.value("ancienIndex").toInt());
            compteur.setSerie(query.value("serie").toString());
            compteur.setArchive(query.value("archive").toInt() == 1);
            compteurs.append(compteur);
        }
    }
    
    return compteurs;
}

QList<Compteur> CompteurManager::obtenirCompteursArchives()
{
    QList<Compteur> compteurs;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Compteur WHERE archive = 1 ORDER BY numCompteur");
    
    if (query.exec()) {
        while (query.next()) {
            Compteur compteur;
            compteur.setNumCompteur(query.value("numCompteur").toString());
            compteur.setAttributComp(query.value("attributComp").toString());
            compteur.setAncienIndex(query.value("ancienIndex").toInt());
            compteur.setSerie(query.value("serie").toString());
            compteur.setArchive(query.value("archive").toInt() == 1);
            compteurs.append(compteur);
        }
    }
    
    return compteurs;
}