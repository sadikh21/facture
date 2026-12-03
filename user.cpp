#include "user.h"

User::User()
    : m_id(0)
{
}

User::User(int id, const QString& nom, const QString& prenom, 
           const QString& email, const QString& civilite, const QString& password)
    : m_id(id)
    , m_nom(nom)
    , m_prenom(prenom)
    , m_email(email)
    , m_civilite(civilite)
    , m_password(password)
{
}