#ifndef CLIENT_H
#define CLIENT_H

#include <QString>

class Client
{
public:
    Client();
    Client(int idClient, const QString& nom, const QString& prenom, 
           const QString& adresse, const QString& telephone);
    
    // Getters
    int getIdClient() const { return m_idClient; }
    QString getNom() const { return m_nom; }
    QString getPrenom() const { return m_prenom; }
    QString getAdresse() const { return m_adresse; }
    QString getTelephone() const { return m_telephone; }
    
    // Setters
    void setIdClient(int idClient) { m_idClient = idClient; }
    void setNom(const QString& nom) { m_nom = nom; }
    void setPrenom(const QString& prenom) { m_prenom = prenom; }
    void setAdresse(const QString& adresse) { m_adresse = adresse; }
    void setTelephone(const QString& telephone) { m_telephone = telephone; }
    
private:
    int m_idClient;
    QString m_nom;
    QString m_prenom;
    QString m_adresse;
    QString m_telephone;
};

#endif // CLIENT_H