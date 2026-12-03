#include "facture.h"

Facture::Facture()
    : m_idFacture(0)
    , m_idClient(0)
    , m_soldeAnterieur(0.0)
    , m_consommation(0)
    , m_montant(0.0)
{
}

Facture::Facture(int idFacture, const QString& numCompteur, int idClient, 
                 double soldeAnterieur, int consommation, double montant, const QDate& dateCreation)
    : m_idFacture(idFacture)
    , m_numCompteur(numCompteur)
    , m_idClient(idClient)
    , m_soldeAnterieur(soldeAnterieur)
    , m_consommation(consommation)
    , m_montant(montant)
    , m_dateCreation(dateCreation)
{
}

double Facture::calculerMontant() const
{
    // Tarif simplifié : 1.5€ par m³ + frais fixes de 10€
    const double tarifParM3 = 1.5;
    const double fraisFixe = 10.0;
    
    return (m_consommation * tarifParM3) + fraisFixe + m_soldeAnterieur;
}