#include "abonnement.h"

Abonnement::Abonnement()
    : m_id(0)
    , m_idClient(0)
{
}

Abonnement::Abonnement(int id, int idClient, const QString& numCompteur, const QDate& dateAbonnement)
    : m_id(id)
    , m_idClient(idClient)
    , m_numCompteur(numCompteur)
    , m_dateAbonnement(dateAbonnement)
{
}