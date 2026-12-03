#ifndef FACTURATIONMANAGER_H
#define FACTURATIONMANAGER_H

#include <QObject>
#include <QList>
#include "facture.h"
#include "facturation.h"
#include "prelevement.h"

class FacturationManager : public QObject
{
    Q_OBJECT
    
public:
    explicit FacturationManager(QObject *parent = nullptr);
    
    // Gestion des factures
    bool creerFacture(const QString& numCompteur, int idClient, double soldeAnterieur, int consommation);
    bool modifierFacture(const Facture& facture);
    bool supprimerFacture(int idFacture);
    Facture obtenirFacture(int idFacture);
    QList<Facture> obtenirFacturesClient(int idClient);
    QList<Facture> obtenirToutesLesFactures();
    
    // Gestion des paiements
    bool enregistrerPaiement(int idFacture, const QString& numCompteur, int idClient, double mensualite);
    QList<Facturation> obtenirPaiementsClient(int idClient);
    QList<Facturation> obtenirTousLesPaiements();
    
    // Gestion des prélèvements
    bool creerPrelevement(const QString& numCompteur, int newIndex, int ancienIndex);
    QList<Prelevement> obtenirPrelevements(const QString& numCompteur);
    QList<Prelevement> obtenirTousLesPrelevements();
    
signals:
    void factureCreee();
    void factureModifiee();
    void factureSupprimee();
    void paiementEnregistre();
    void prelevementCree();
    void erreur(const QString& message);
};

#endif // FACTURATIONMANAGER_H