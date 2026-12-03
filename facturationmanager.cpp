#include "facturationmanager.h"
#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QVariant>
#include <QDate>

FacturationManager::FacturationManager(QObject *parent)
    : QObject(parent)
{
}

bool FacturationManager::creerFacture(const QString& numCompteur, int idClient, double soldeAnterieur, int consommation)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    // Calculer le montant
    const double tarifParM3 = 1.5;
    const double fraisFixe = 10.0;
    double montant = (consommation * tarifParM3) + fraisFixe + soldeAnterieur;
    
    query.prepare("INSERT INTO Facture (numCompteur, idClient, soldeAnterieur, consommation, montant, date_creation) VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(numCompteur);
    query.addBindValue(idClient);
    query.addBindValue(soldeAnterieur);
    query.addBindValue(consommation);
    query.addBindValue(montant);
    query.addBindValue(QDate::currentDate());
    
    if (query.exec()) {
        emit factureCreee();
        QMessageBox::information(nullptr, "Succès", QString("Facture créée avec succès!\nMontant: %.2f €").arg(montant));
        return true;
    } else {
        QString errorMsg = "Erreur lors de la création de la facture: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool FacturationManager::modifierFacture(const Facture& facture)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("UPDATE Facture SET numCompteur = ?, idClient = ?, soldeAnterieur = ?, consommation = ?, montant = ? WHERE idFacture = ?");
    query.addBindValue(facture.getNumCompteur());
    query.addBindValue(facture.getIdClient());
    query.addBindValue(facture.getSoldeAnterieur());
    query.addBindValue(facture.getConsommation());
    query.addBindValue(facture.getMontant());
    query.addBindValue(facture.getIdFacture());
    
    if (query.exec()) {
        emit factureModifiee();
        QMessageBox::information(nullptr, "Succès", "Facture modifiée avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la modification de la facture: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool FacturationManager::supprimerFacture(int idFacture)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("DELETE FROM Facture WHERE idFacture = ?");
    query.addBindValue(idFacture);
    
    if (query.exec()) {
        emit factureSupprimee();
        QMessageBox::information(nullptr, "Succès", "Facture supprimée avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la suppression de la facture: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

Facture FacturationManager::obtenirFacture(int idFacture)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Facture WHERE idFacture = ?");
    query.addBindValue(idFacture);
    
    if (query.exec() && query.next()) {
        Facture facture;
        facture.setIdFacture(query.value("idFacture").toInt());
        facture.setNumCompteur(query.value("numCompteur").toString());
        facture.setIdClient(query.value("idClient").toInt());
        facture.setSoldeAnterieur(query.value("soldeAnterieur").toDouble());
        facture.setConsommation(query.value("consommation").toInt());
        facture.setMontant(query.value("montant").toDouble());
        facture.setDateCreation(query.value("date_creation").toDate());
        return facture;
    }
    
    return Facture();
}

QList<Facture> FacturationManager::obtenirFacturesClient(int idClient)
{
    QList<Facture> factures;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Facture WHERE idClient = ? ORDER BY date_creation DESC");
    query.addBindValue(idClient);
    
    if (query.exec()) {
        while (query.next()) {
            Facture facture;
            facture.setIdFacture(query.value("idFacture").toInt());
            facture.setNumCompteur(query.value("numCompteur").toString());
            facture.setIdClient(query.value("idClient").toInt());
            facture.setSoldeAnterieur(query.value("soldeAnterieur").toDouble());
            facture.setConsommation(query.value("consommation").toInt());
            facture.setMontant(query.value("montant").toDouble());
            facture.setDateCreation(query.value("date_creation").toDate());
            factures.append(facture);
        }
    }
    
    return factures;
}

QList<Facture> FacturationManager::obtenirToutesLesFactures()
{
    QList<Facture> factures;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Facture ORDER BY date_creation DESC");
    
    if (query.exec()) {
        while (query.next()) {
            Facture facture;
            facture.setIdFacture(query.value("idFacture").toInt());
            facture.setNumCompteur(query.value("numCompteur").toString());
            facture.setIdClient(query.value("idClient").toInt());
            facture.setSoldeAnterieur(query.value("soldeAnterieur").toDouble());
            facture.setConsommation(query.value("consommation").toInt());
            facture.setMontant(query.value("montant").toDouble());
            facture.setDateCreation(query.value("date_creation").toDate());
            factures.append(facture);
        }
    }
    
    return factures;
}

bool FacturationManager::enregistrerPaiement(int idFacture, const QString& numCompteur, int idClient, double mensualite)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("INSERT INTO Facturation (date_paiement, numCompteur, idFacture, idClient, mensualite) VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(QDate::currentDate());
    query.addBindValue(numCompteur);
    query.addBindValue(idFacture);
    query.addBindValue(idClient);
    query.addBindValue(mensualite);
    
    if (query.exec()) {
        emit paiementEnregistre();
        QMessageBox::information(nullptr, "Succès", QString("Paiement enregistré avec succès!\nMontant: %.2f €").arg(mensualite));
        return true;
    } else {
        QString errorMsg = "Erreur lors de l'enregistrement du paiement: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

QList<Facturation> FacturationManager::obtenirPaiementsClient(int idClient)
{
    QList<Facturation> paiements;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Facturation WHERE idClient = ? ORDER BY date_paiement DESC");
    query.addBindValue(idClient);
    
    if (query.exec()) {
        while (query.next()) {
            Facturation paiement;
            paiement.setId(query.value("id").toInt());
            paiement.setDatePaiement(query.value("date_paiement").toDate());
            paiement.setNumCompteur(query.value("numCompteur").toString());
            paiement.setIdFacture(query.value("idFacture").toInt());
            paiement.setIdClient(query.value("idClient").toInt());
            paiement.setMensualite(query.value("mensualite").toDouble());
            paiements.append(paiement);
        }
    }
    
    return paiements;
}

QList<Facturation> FacturationManager::obtenirTousLesPaiements()
{
    QList<Facturation> paiements;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Facturation ORDER BY date_paiement DESC");
    
    if (query.exec()) {
        while (query.next()) {
            Facturation paiement;
            paiement.setId(query.value("id").toInt());
            paiement.setDatePaiement(query.value("date_paiement").toDate());
            paiement.setNumCompteur(query.value("numCompteur").toString());
            paiement.setIdFacture(query.value("idFacture").toInt());
            paiement.setIdClient(query.value("idClient").toInt());
            paiement.setMensualite(query.value("mensualite").toDouble());
            paiements.append(paiement);
        }
    }
    
    return paiements;
}

bool FacturationManager::creerPrelevement(const QString& numCompteur, int newIndex, int ancienIndex)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("INSERT INTO Prelevement (datePrelevement, numCompteur, newIndex, ancienIndex) VALUES (?, ?, ?, ?)");
    query.addBindValue(QDate::currentDate());
    query.addBindValue(numCompteur);
    query.addBindValue(newIndex);
    query.addBindValue(ancienIndex);
    
    if (query.exec()) {
        // Mettre à jour l'ancien index du compteur
        QSqlQuery updateQuery(DatabaseManager::getInstance().getDatabase());
        updateQuery.prepare("UPDATE Compteur SET ancienIndex = ? WHERE numCompteur = ?");
        updateQuery.addBindValue(newIndex);
        updateQuery.addBindValue(numCompteur);
        updateQuery.exec();
        
        emit prelevementCree();
        int consommation = newIndex - ancienIndex;
        QMessageBox::information(nullptr, "Succès", QString("Prélèvement créé avec succès!\nConsommation: %1 m³").arg(consommation));
        return true;
    } else {
        QString errorMsg = "Erreur lors de la création du prélèvement: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

QList<Prelevement> FacturationManager::obtenirPrelevements(const QString& numCompteur)
{
    QList<Prelevement> prelevements;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Prelevement WHERE numCompteur = ? ORDER BY datePrelevement DESC");
    query.addBindValue(numCompteur);
    
    if (query.exec()) {
        while (query.next()) {
            Prelevement prelevement;
            prelevement.setIdPreleve(query.value("idPreleve").toInt());
            prelevement.setDatePrelevement(query.value("datePrelevement").toDate());
            prelevement.setNumCompteur(query.value("numCompteur").toString());
            prelevement.setNewIndex(query.value("newIndex").toInt());
            prelevement.setAncienIndex(query.value("ancienIndex").toInt());
            prelevements.append(prelevement);
        }
    }
    
    return prelevements;
}

QList<Prelevement> FacturationManager::obtenirTousLesPrelevements()
{
    QList<Prelevement> prelevements;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Prelevement ORDER BY datePrelevement DESC");
    
    if (query.exec()) {
        while (query.next()) {
            Prelevement prelevement;
            prelevement.setIdPreleve(query.value("idPreleve").toInt());
            prelevement.setDatePrelevement(query.value("datePrelevement").toDate());
            prelevement.setNumCompteur(query.value("numCompteur").toString());
            prelevement.setNewIndex(query.value("newIndex").toInt());
            prelevement.setAncienIndex(query.value("ancienIndex").toInt());
            prelevements.append(prelevement);
        }
    }
    
    return prelevements;
}