#ifndef PRELEVEMENT_H
#define PRELEVEMENT_H

#include <QString>
#include <QDate>

class Prelevement
{
public:
    Prelevement();
    Prelevement(int idPreleve, const QDate& datePrelevement, const QString& numCompteur, 
                int newIndex, int ancienIndex);
    
    // Getters
    int getIdPreleve() const { return m_idPreleve; }
    QDate getDatePrelevement() const { return m_datePrelevement; }
    QString getNumCompteur() const { return m_numCompteur; }
    int getNewIndex() const { return m_newIndex; }
    int getAncienIndex() const { return m_ancienIndex; }
    
    // Setters
    void setIdPreleve(int idPreleve) { m_idPreleve = idPreleve; }
    void setDatePrelevement(const QDate& datePrelevement) { m_datePrelevement = datePrelevement; }
    void setNumCompteur(const QString& numCompteur) { m_numCompteur = numCompteur; }
    void setNewIndex(int newIndex) { m_newIndex = newIndex; }
    void setAncienIndex(int ancienIndex) { m_ancienIndex = ancienIndex; }
    
    // Méthode pour calculer la consommation
    int getConsommation() const { return m_newIndex - m_ancienIndex; }
    
private:
    int m_idPreleve;
    QDate m_datePrelevement;
    QString m_numCompteur;
    int m_newIndex;
    int m_ancienIndex;
};

#endif // PRELEVEMENT_H