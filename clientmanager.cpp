#include "clientmanager.h"
#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QVariant>

ClientManager::ClientManager(QObject *parent)
    : QObject(parent)
{
}

bool ClientManager::ajouterClient(const Client& client)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("INSERT INTO Client (nom, prenom, adresse, telephone) VALUES (?, ?, ?, ?)");
    query.addBindValue(client.getNom());
    query.addBindValue(client.getPrenom());
    query.addBindValue(client.getAdresse());
    query.addBindValue(client.getTelephone());
    
    if (query.exec()) {
        emit clientAjoute();
        QMessageBox::information(nullptr, "Succès", "Client ajouté avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de l'ajout du client: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool ClientManager::modifierClient(const Client& client)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("UPDATE Client SET nom = ?, prenom = ?, adresse = ?, telephone = ? WHERE idClient = ?");
    query.addBindValue(client.getNom());
    query.addBindValue(client.getPrenom());
    query.addBindValue(client.getAdresse());
    query.addBindValue(client.getTelephone());
    query.addBindValue(client.getIdClient());
    
    if (query.exec()) {
        emit clientModifie();
        QMessageBox::information(nullptr, "Succès", "Client modifié avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la modification du client: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool ClientManager::supprimerClient(int idClient)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("DELETE FROM Client WHERE idClient = ?");
    query.addBindValue(idClient);
    
    if (query.exec()) {
        emit clientSupprime();
        QMessageBox::information(nullptr, "Succès", "Client supprimé avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la suppression du client: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

Client ClientManager::obtenirClient(int idClient)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Client WHERE idClient = ?");
    query.addBindValue(idClient);
    
    if (query.exec() && query.next()) {
        Client client;
        client.setIdClient(query.value("idClient").toInt());
        client.setNom(query.value("nom").toString());
        client.setPrenom(query.value("prenom").toString());
        client.setAdresse(query.value("adresse").toString());
        client.setTelephone(query.value("telephone").toString());
        return client;
    }
    
    return Client(); // Retourne un client vide si non trouvé
}

QList<Client> ClientManager::obtenirTousLesClients()
{
    QList<Client> clients;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Client ORDER BY nom, prenom");
    
    if (query.exec()) {
        while (query.next()) {
            Client client;
            client.setIdClient(query.value("idClient").toInt());
            client.setNom(query.value("nom").toString());
            client.setPrenom(query.value("prenom").toString());
            client.setAdresse(query.value("adresse").toString());
            client.setTelephone(query.value("telephone").toString());
            clients.append(client);
        }
    }
    
    return clients;
}

QList<Client> ClientManager::rechercherClientsParNom(const QString& nom)
{
    QList<Client> clients;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM Client WHERE nom LIKE ? OR prenom LIKE ? ORDER BY nom, prenom");
    QString pattern = "%" + nom + "%";
    query.addBindValue(pattern);
    query.addBindValue(pattern);
    
    if (query.exec()) {
        while (query.next()) {
            Client client;
            client.setIdClient(query.value("idClient").toInt());
            client.setNom(query.value("nom").toString());
            client.setPrenom(query.value("prenom").toString());
            client.setAdresse(query.value("adresse").toString());
            client.setTelephone(query.value("telephone").toString());
            clients.append(client);
        }
    }
    
    return clients;
}