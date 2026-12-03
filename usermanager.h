#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <QObject>
#include <QList>
#include "user.h"

class UserManager : public QObject
{
    Q_OBJECT
    
public:
    explicit UserManager(QObject *parent = nullptr);
    
    // Opérations CRUD
    bool ajouterUtilisateur(const User& user);
    bool modifierUtilisateur(const User& user);
    bool supprimerUtilisateur(int id);
    User obtenirUtilisateur(int id);
    User obtenirUtilisateurParEmail(const QString& email);
    QList<User> obtenirTousLesUtilisateurs();
    
    // Authentification
    bool authentifierUtilisateur(const QString& email, const QString& motDePasse);
    bool emailExiste(const QString& email);
    
    // Gestion des mots de passe
    QString hashMotDePasse(const QString& motDePasse);
    bool verifierMotDePasse(const QString& motDePasse, const QString& hash);
    
signals:
    void utilisateurAjoute();
    void utilisateurModifie();
    void utilisateurSupprime();
    void erreur(const QString& message);
    
private:
    QString hashSimple(const QString& text); // Hash simple pour l'exemple
};

#endif // USERMANAGER_H