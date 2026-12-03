#ifndef ABONNEMENT_H
#define ABONNEMENT_H

#include <QString>
#include <QDate>

class Abonnement
{
public:
    Abonnement();
    Abonnement(int id, int idClient, const QString& numCompteur, const QDate& dateAbonnement);
    
    // Getters
    int getId() const { return m_id; }
    int getIdClient() const { return m_idClient; }
    QString getNumCompteur() const { return m_numCompteur; }
    QDate getDateAbonnement() const { return m_dateAbonnement; }
    
    // Setters
    void setId(int id) { m_id = id; }
    void setIdClient(int idClient) { m_idClient = idClient; }
    void setNumCompteur(const QString& numCompteur) { m_numCompteur = numCompteur; }
    void setDateAbonnement(const QDate& dateAbonnement) { m_dateAbonnement = dateAbonnement; }
    
private:
    int m_id;
    int m_idClient;
    QString m_numCompteur;
    QDate m_dateAbonnement;
};

#endif // ABONNEMENT_H