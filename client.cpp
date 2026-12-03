#include "client.h"

Client::Client()
    : m_idClient(0)
{
}

Client::Client(int idClient, const QString& nom, const QString& prenom, 
               const QString& adresse, const QString& telephone)
    : m_idClient(idClient)
    , m_nom(nom)
    , m_prenom(prenom)
    , m_adresse(adresse)
    , m_telephone(telephone)
{
}