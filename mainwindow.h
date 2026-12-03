#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDateEdit>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QSplitter>

#include "clientmanager.h"
#include "compteurmanager.h"
#include "abonnementmanager.h"
#include "facturationmanager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Slots pour les clients
    void ajouterClient();
    void modifierClient();
    void supprimerClient();
    void selectionClientChanged();
    void chargerClients();
    void rechercherClients();
    void afficherFicheClient();
    
    // Slots pour les compteurs
    void ajouterCompteur();
    void modifierCompteur();
    void supprimerCompteur();
    void archiverCompteur();
    void selectionCompteurChanged();
    void chargerCompteurs();
    void filtrerCompteurs();
    
    // Slots pour les abonnements
    void creerAbonnement();
    void supprimerAbonnement();
    void chargerAbonnements();
    
    // Slots pour la facturation
    void creerFacture();
    void enregistrerPaiement();
    void creerPrelevement();
    void chargerFactures();
    void chargerPaiements();
    void chargerPrelevements();

private:
    void setupUI();
    void setupClientTab();
    void setupCompteurTab();
    void setupAbonnementTab();
    void setupFacturationTab();
    void connectSlots();
    
    // Interface principale
    QTabWidget *m_tabWidget;
    
    // Onglet Clients
    QWidget *m_clientTab;
    QTableWidget *m_clientTable;
    QLineEdit *m_clientNomEdit;
    QLineEdit *m_clientPrenomEdit;
    QLineEdit *m_clientAdresseEdit;
    QLineEdit *m_clientTelephoneEdit;
    QLineEdit *m_rechercheClientEdit;
    QPushButton *m_ajouterClientBtn;
    QPushButton *m_modifierClientBtn;
    QPushButton *m_supprimerClientBtn;
    QPushButton *m_ficheClientBtn;
    QPushButton *m_rechercherClientBtn;
    QLabel *m_clientInfoLabel;
    
    // Onglet Compteurs
    QWidget *m_compteurTab;
    QTableWidget *m_compteurTable;
    QLineEdit *m_compteurNumEdit;
    QLineEdit *m_compteurAttributEdit;
    QSpinBox *m_compteurIndexSpin;
    QLineEdit *m_compteurSerieEdit;
    QComboBox *m_filtreCompteurCombo;
    QPushButton *m_ajouterCompteurBtn;
    QPushButton *m_modifierCompteurBtn;
    QPushButton *m_supprimerCompteurBtn;
    QPushButton *m_archiverCompteurBtn;
    
    // Onglet Abonnements
    QWidget *m_abonnementTab;
    QTableWidget *m_abonnementTable;
    QComboBox *m_abonnementClientCombo;
    QComboBox *m_abonnementCompteurCombo;
    QPushButton *m_creerAbonnementBtn;
    QPushButton *m_supprimerAbonnementBtn;
    
    // Onglet Facturation
    QWidget *m_facturationTab;
    QTabWidget *m_facturationSubTab;
    
    // Sous-onglet Factures
    QWidget *m_factureTab;
    QTableWidget *m_factureTable;
    QComboBox *m_factureCompteurCombo;
    QComboBox *m_factureClientCombo;
    QDoubleSpinBox *m_factureSoldeSpin;
    QSpinBox *m_factureConsommationSpin;
    QPushButton *m_creerFactureBtn;
    
    // Sous-onglet Paiements
    QWidget *m_paiementTab;
    QTableWidget *m_paiementTable;
    QComboBox *m_paiementFactureCombo;
    QDoubleSpinBox *m_paiementMontantSpin;
    QPushButton *m_enregistrerPaiementBtn;
    
    // Sous-onglet Prélèvements
    QWidget *m_prelevementTab;
    QTableWidget *m_prelevementTable;
    QComboBox *m_prelevementCompteurCombo;
    QSpinBox *m_prelevementNouvelIndexSpin;
    QSpinBox *m_prelevementAncienIndexSpin;
    QPushButton *m_creerPrelevementBtn;
    
    // Gestionnaires
    ClientManager *m_clientManager;
    CompteurManager *m_compteurManager;
    AbonnementManager *m_abonnementManager;
    FacturationManager *m_facturationManager;
};

#endif // MAINWINDOW_H