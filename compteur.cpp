#include "compteur.h"

Compteur::Compteur()
    : m_ancienIndex(0)
    , m_archive(false)
{
}

Compteur::Compteur(const QString& numCompteur, const QString& attributComp, 
                   int ancienIndex, const QString& serie, bool archive)
    : m_numCompteur(numCompteur)
    , m_attributComp(attributComp)
    , m_ancienIndex(ancienIndex)
    , m_serie(serie)
    , m_archive(archive)
{
}