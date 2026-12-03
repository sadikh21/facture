#include "usermanager.h"
#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QVariant>
#include <QCryptographicHash>
#include <QDebug>

UserManager::UserManager(QObject *parent)
    : QObject(parent)
{
}

bool UserManager::ajouterUtilisateur(const User& user)
{
    // Vérifier si l'email existe déjà
    if (emailExiste(user.getEmail())) {
        QString errorMsg = "Un utilisateur avec cet email existe déjà !";
        emit erreur(errorMsg);
        // QMessageBox::warning(nullptr, "Email existant", errorMsg);
        return false;
    }
    
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    // Hash du mot de passe
    QString motDePasseHash = hashMotDePasse(user.getPassword());
    
    query.prepare("INSERT INTO User (nom, prenom, email, civilite, password) VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(user.getNom());
    query.addBindValue(user.getPrenom());
    query.addBindValue(user.getEmail());
    query.addBindValue(user.getCivilite());
    query.addBindValue(motDePasseHash);
    
    if (query.exec()) {
        emit utilisateurAjoute();
        return true;
    } else {
        QString errorMsg = "Erreur lors de l'ajout de l'utilisateur: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool UserManager::modifierUtilisateur(const User& user)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    QString motDePasseHash = hashMotDePasse(user.getPassword());
    
    query.prepare("UPDATE User SET nom = ?, prenom = ?, email = ?, civilite = ?, password = ? WHERE id = ?");
    query.addBindValue(user.getNom());
    query.addBindValue(user.getPrenom());
    query.addBindValue(user.getEmail());
    query.addBindValue(user.getCivilite());
    query.addBindValue(motDePasseHash);
    query.addBindValue(user.getId());
    
    if (query.exec()) {
        emit utilisateurModifie();
        QMessageBox::information(nullptr, "Succès", "Utilisateur modifié avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la modification de l'utilisateur: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

bool UserManager::supprimerUtilisateur(int id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("DELETE FROM User WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec()) {
        emit utilisateurSupprime();
        QMessageBox::information(nullptr, "Succès", "Utilisateur supprimé avec succès!");
        return true;
    } else {
        QString errorMsg = "Erreur lors de la suppression de l'utilisateur: " + query.lastError().text();
        emit erreur(errorMsg);
        QMessageBox::critical(nullptr, "Erreur", errorMsg);
        return false;
    }
}

User UserManager::obtenirUtilisateur(int id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM User WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        User user;
        user.setId(query.value("id").toInt());
        user.setNom(query.value("nom").toString());
        user.setPrenom(query.value("prenom").toString());
        user.setEmail(query.value("email").toString());
        user.setCivilite(query.value("civilite").toString());
        user.setPassword(query.value("password").toString());
        return user;
    }
    
    return User(); // Retourne un utilisateur vide si non trouvé
}

User UserManager::obtenirUtilisateurParEmail(const QString& email)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM User WHERE email = ?");
    query.addBindValue(email);
    
    if (query.exec() && query.next()) {
        User user;
        user.setId(query.value("id").toInt());
        user.setNom(query.value("nom").toString());
        user.setPrenom(query.value("prenom").toString());
        user.setEmail(query.value("email").toString());
        user.setCivilite(query.value("civilite").toString());
        user.setPassword(query.value("password").toString());
        return user;
    }
    
    return User(); // Retourne un utilisateur vide si non trouvé
}

QList<User> UserManager::obtenirTousLesUtilisateurs()
{
    QList<User> users;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT * FROM User ORDER BY nom, prenom");
    
    if (query.exec()) {
        while (query.next()) {
            User user;
            user.setId(query.value("id").toInt());
            user.setNom(query.value("nom").toString());
            user.setPrenom(query.value("prenom").toString());
            user.setEmail(query.value("email").toString());
            user.setCivilite(query.value("civilite").toString());
            user.setPassword(query.value("password").toString());
            users.append(user);
        }
    }
    
    return users;
}

bool UserManager::authentifierUtilisateur(const QString& email, const QString& motDePasse)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT password FROM User WHERE email = ?");
    query.addBindValue(email);
    
    if (query.exec() && query.next()) {
        QString hashStocke = query.value("password").toString();
        return verifierMotDePasse(motDePasse, hashStocke);
    }
    
    return false;
}

bool UserManager::emailExiste(const QString& email)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    
    query.prepare("SELECT COUNT(*) FROM User WHERE email = ?");
    query.addBindValue(email);
    
    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    
    return false;
}

QString UserManager::hashMotDePasse(const QString& motDePasse)
{
    return hashSimple(motDePasse);
}

bool UserManager::verifierMotDePasse(const QString& motDePasse, const QString& hash)
{
    return hashSimple(motDePasse) == hash;
}

QString UserManager::hashSimple(const QString& text)
{
    // Hash simple avec SHA-256 pour l'exemple
    // Dans un vrai projet, utilisez bcrypt ou scrypt avec un salt
    QCryptographicHash hash(QCryptographicHash::Sha256);
    hash.addData(text.toUtf8());
    hash.addData("eau_salt_2024"); // Salt fixe (pas recommandé en production)
    return hash.result().toHex();
}