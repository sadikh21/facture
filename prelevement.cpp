#include "prelevement.h"

Prelevement::Prelevement()
    : m_idPreleve(0)
    , m_newIndex(0)
    , m_ancienIndex(0)
{
}

Prelevement::Prelevement(int idPreleve, const QDate& datePrelevement, const QString& numCompteur, 
                         int newIndex, int ancienIndex)
    : m_idPreleve(idPreleve)
    , m_datePrelevement(datePrelevement)
    , m_numCompteur(numCompteur)
    , m_newIndex(newIndex)
    , m_ancienIndex(ancienIndex)
{
}