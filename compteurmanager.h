#ifndef COMPTEURMANAGER_H
#define COMPTEURMANAGER_H

#include <QObject>
#include <QList>
#include "compteur.h"

class CompteurManager : public QObject
{
    Q_OBJECT
    
public:
    explicit CompteurManager(QObject *parent = nullptr);
    
    // Opérations CRUD
    bool ajouterCompteur(const Compteur& compteur);
    bool modifierCompteur(const Compteur& compteur);
    bool supprimerCompteur(const QString& numCompteur);
    bool archiverCompteur(const QString& numCompteur);
    bool desarchiverCompteur(const QString& numCompteur);
    Compteur obtenirCompteur(const QString& numCompteur);
    QList<Compteur> obtenirTousLesCompteurs();
    QList<Compteur> obtenirCompteursActifs();
    QList<Compteur> obtenirCompteursArchives();
    
signals:
    void compteurAjoute();
    void compteurModifie();
    void compteurSupprime();
    void compteurArchive();
    void erreur(const QString& message);
};

#endif // COMPTEURMANAGER_H