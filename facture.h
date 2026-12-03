#ifndef FACTURE_H
#define FACTURE_H

#include <QString>
#include <QDate>

class Facture
{
public:
    Facture();
    Facture(int idFacture, const QString& numCompteur, int idClient, 
            double soldeAnterieur, int consommation, double montant, const QDate& dateCreation);
    
    // Getters
    int getIdFacture() const { return m_idFacture; }
    QString getNumCompteur() const { return m_numCompteur; }
    int getIdClient() const { return m_idClient; }
    double getSoldeAnterieur() const { return m_soldeAnterieur; }
    int getConsommation() const { return m_consommation; }
    double getMontant() const { return m_montant; }
    QDate getDateCreation() const { return m_dateCreation; }
    
    // Setters
    void setIdFacture(int idFacture) { m_idFacture = idFacture; }
    void setNumCompteur(const QString& numCompteur) { m_numCompteur = numCompteur; }
    void setIdClient(int idClient) { m_idClient = idClient; }
    void setSoldeAnterieur(double soldeAnterieur) { m_soldeAnterieur = soldeAnterieur; }
    void setConsommation(int consommation) { m_consommation = consommation; }
    void setMontant(double montant) { m_montant = montant; }
    void setDateCreation(const QDate& dateCreation) { m_dateCreation = dateCreation; }
    
    // Méthode pour calculer le montant de la facture
    double calculerMontant() const;
    
private:
    int m_idFacture;
    QString m_numCompteur;
    int m_idClient;
    double m_soldeAnterieur;
    int m_consommation;
    double m_montant;
    QDate m_dateCreation;
};

#endif // FACTURE_H