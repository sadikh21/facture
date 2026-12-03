#ifndef USER_H
#define USER_H

#include <QString>

class User
{
public:
    User();
    User(int id, const QString& nom, const QString& prenom, 
         const QString& email, const QString& civilite, const QString& password);
    
    // Getters
    int getId() const { return m_id; }
    QString getNom() const { return m_nom; }
    QString getPrenom() const { return m_prenom; }
    QString getEmail() const { return m_email; }
    QString getCivilite() const { return m_civilite; }
    QString getPassword() const { return m_password; }
    
    // Setters
    void setId(int id) { m_id = id; }
    void setNom(const QString& nom) { m_nom = nom; }
    void setPrenom(const QString& prenom) { m_prenom = prenom; }
    void setEmail(const QString& email) { m_email = email; }
    void setCivilite(const QString& civilite) { m_civilite = civilite; }
    void setPassword(const QString& password) { m_password = password; }
    
private:
    int m_id;
    QString m_nom;
    QString m_prenom;
    QString m_email;
    QString m_civilite;
    QString m_password;
};

#endif // USER_H