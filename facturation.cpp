#include "facturation.h"

Facturation::Facturation()
    : m_id(0)
    , m_idFacture(0)
    , m_idClient(0)
    , m_mensualite(0.0)
{
}

Facturation::Facturation(int id, const QDate& datePaiement, const QString& numCompteur, 
                         int idFacture, int idClient, double mensualite)
    : m_id(id)
    , m_datePaiement(datePaiement)
    , m_numCompteur(numCompteur)
    , m_idFacture(idFacture)
    , m_idClient(idClient)
    , m_mensualite(mensualite)
{
}