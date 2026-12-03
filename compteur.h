#ifndef COMPTEUR_H
#define COMPTEUR_H

#include <QString>

class Compteur
{
public:
    Compteur();
    Compteur(const QString& numCompteur, const QString& attributComp, 
             int ancienIndex, const QString& serie, bool archive = false);
    
    // Getters
    QString getNumCompteur() const { return m_numCompteur; }
    QString getAttributComp() const { return m_attributComp; }
    int getAncienIndex() const { return m_ancienIndex; }
    QString getSerie() const { return m_serie; }
    bool isArchive() const { return m_archive; }
    
    // Setters
    void setNumCompteur(const QString& numCompteur) { m_numCompteur = numCompteur; }
    void setAttributComp(const QString& attributComp) { m_attributComp = attributComp; }
    void setAncienIndex(int ancienIndex) { m_ancienIndex = ancienIndex; }
    void setSerie(const QString& serie) { m_serie = serie; }
    void setArchive(bool archive) { m_archive = archive; }
    
private:
    QString m_numCompteur;
    QString m_attributComp;
    int m_ancienIndex;
    QString m_serie;
    bool m_archive;
};

#endif // COMPTEUR_H