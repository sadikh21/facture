#ifndef FACTURATION_H
#define FACTURATION_H

#include <QString>
#include <QDate>

class Facturation
{
public:
    Facturation();
    Facturation(int id, const QDate& datePaiement, const QString& numCompteur, 
                int idFacture, int idClient, double mensualite);
    
    // Getters
    int getId() const { return m_id; }
    QDate getDatePaiement() const { return m_datePaiement; }
    QString getNumCompteur() const { return m_numCompteur; }
    int getIdFacture() const { return m_idFacture; }
    int getIdClient() const { return m_idClient; }
    double getMensualite() const { return m_mensualite; }
    
    // Setters
    void setId(int id) { m_id = id; }
    void setDatePaiement(const QDate& datePaiement) { m_datePaiement = datePaiement; }
    void setNumCompteur(const QString& numCompteur) { m_numCompteur = numCompteur; }
    void setIdFacture(int idFacture) { m_idFacture = idFacture; }
    void setIdClient(int idClient) { m_idClient = idClient; }
    void setMensualite(double mensualite) { m_mensualite = mensualite; }
    
private:
    int m_id;
    QDate m_datePaiement;
    QString m_numCompteur;
    int m_idFacture;
    int m_idClient;
    double m_mensualite;
};

#endif // FACTURATION_H