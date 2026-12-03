#ifndef ABONNEMENTMANAGER_H
#define ABONNEMENTMANAGER_H

#include <QObject>
#include <QList>
#include "abonnement.h"

class AbonnementManager : public QObject
{
    Q_OBJECT
    
public:
    explicit AbonnementManager(QObject *parent = nullptr);
    
    // Opérations CRUD
    bool creerAbonnement(int idClient, const QString& numCompteur);
    bool supprimerAbonnement(int idAbonnement);
    bool supprimerAbonnementClient(int idClient, const QString& numCompteur);
    QList<Abonnement> obtenirAbonnementsClient(int idClient);
    QList<Abonnement> obtenirAbonnementsCompteur(const QString& numCompteur);
    QList<Abonnement> obtenirTousLesAbonnements();
    
signals:
    void abonnementCree();
    void abonnementSupprime();
    void erreur(const QString& message);
};

#endif // ABONNEMENTMANAGER_H