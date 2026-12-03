#ifndef CLIENTMANAGER_H
#define CLIENTMANAGER_H

#include <QObject>
#include <QList>
#include "client.h"

class ClientManager : public QObject
{
    Q_OBJECT
    
public:
    explicit ClientManager(QObject *parent = nullptr);
    
    // Opérations CRUD
    bool ajouterClient(const Client& client);
    bool modifierClient(const Client& client);
    bool supprimerClient(int idClient);
    Client obtenirClient(int idClient);
    QList<Client> obtenirTousLesClients();
    QList<Client> rechercherClientsParNom(const QString& nom);
    
signals:
    void clientAjoute();
    void clientModifie();
    void clientSupprime();
    void erreur(const QString& message);
};

#endif // CLIENTMANAGER_H