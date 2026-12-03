#include "mainwindow.h"
#include <QApplication>
#include <QMessageBox>
#include <QHeaderView>
#include <QSplitter>
#include <QGridLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Initialiser les gestionnaires
    m_clientManager = new ClientManager(this);
    m_compteurManager = new CompteurManager(this);
    m_abonnementManager = new AbonnementManager(this);
    m_facturationManager = new FacturationManager(this);
    
    setupUI();
    connectSlots();
    
    // Charger les données initiales
    chargerClients();
    chargerCompteurs();
    chargerAbonnements();
    chargerFactures();
    chargerPaiements();
    chargerPrelevements();
    
    setWindowTitle("Gestion Facturation Eau");
    resize(1200, 800);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // Widget central avec onglets
    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);
    
    // Configurer les onglets
    setupClientTab();
    setupCompteurTab();
    setupAbonnementTab();
    setupFacturationTab();
    
    // Ajouter les onglets
    m_tabWidget->addTab(m_clientTab, "Clients");
    m_tabWidget->addTab(m_compteurTab, "Compteurs");
    m_tabWidget->addTab(m_abonnementTab, "Abonnements");
    m_tabWidget->addTab(m_facturationTab, "Facturation");
}

void MainWindow::setupClientTab()
{
    m_clientTab = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(m_clientTab);
    
    // Splitter pour diviser la vue
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    
    // Partie gauche : formulaire et boutons
    QWidget *leftWidget = new QWidget();
    leftWidget->setMaximumWidth(400);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    
    // Groupe formulaire client
    QGroupBox *formGroup = new QGroupBox("Informations Client");
    QFormLayout *formLayout = new QFormLayout(formGroup);
    
    m_clientNomEdit = new QLineEdit();
    m_clientPrenomEdit = new QLineEdit();
    m_clientAdresseEdit = new QLineEdit();
    m_clientTelephoneEdit = new QLineEdit();
    
    formLayout->addRow("Nom:", m_clientNomEdit);
    formLayout->addRow("Prénom:", m_clientPrenomEdit);
    formLayout->addRow("Adresse:", m_clientAdresseEdit);
    formLayout->addRow("Téléphone:", m_clientTelephoneEdit);
    
    leftLayout->addWidget(formGroup);
    
    // Boutons d'action
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_ajouterClientBtn = new QPushButton("Ajouter");
    m_modifierClientBtn = new QPushButton("Modifier");
    m_supprimerClientBtn = new QPushButton("Supprimer");
    m_ficheClientBtn = new QPushButton("Fiche Client");
    
    m_modifierClientBtn->setEnabled(false);
    m_supprimerClientBtn->setEnabled(false);
    m_ficheClientBtn->setEnabled(false);
    
    buttonLayout->addWidget(m_ajouterClientBtn);
    buttonLayout->addWidget(m_modifierClientBtn);
    buttonLayout->addWidget(m_supprimerClientBtn);
    buttonLayout->addWidget(m_ficheClientBtn);
    
    leftLayout->addLayout(buttonLayout);
    
    // Groupe recherche
    QGroupBox *searchGroup = new QGroupBox("Recherche");
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);
    
    m_rechercheClientEdit = new QLineEdit();
    m_rechercheClientEdit->setPlaceholderText("Rechercher par nom ou prénom...");
    m_rechercherClientBtn = new QPushButton("Rechercher");
    
    searchLayout->addWidget(m_rechercheClientEdit);
    searchLayout->addWidget(m_rechercherClientBtn);
    
    leftLayout->addWidget(searchGroup);
    
    // Label d'information
    m_clientInfoLabel = new QLabel("Sélectionnez un client pour voir les détails");
    m_clientInfoLabel->setWordWrap(true);
    leftLayout->addWidget(m_clientInfoLabel);
    
    leftLayout->addStretch();
    
    // Partie droite : tableau
    QWidget *rightWidget = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    
    QLabel *titleLabel = new QLabel("Liste des Clients");
    titleLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    rightLayout->addWidget(titleLabel);
    
    m_clientTable = new QTableWidget();
    m_clientTable->setColumnCount(5);
    QStringList headers = {"ID", "Nom", "Prénom", "Adresse", "Téléphone"};
    m_clientTable->setHorizontalHeaderLabels(headers);
    m_clientTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_clientTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_clientTable->horizontalHeader()->setStretchLastSection(true);
    
    rightLayout->addWidget(m_clientTable);
    
    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(1, 1);
    
    mainLayout->addWidget(splitter);
}

void MainWindow::setupCompteurTab()
{
    m_compteurTab = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(m_compteurTab);
    
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    
    // Partie gauche : formulaire et boutons
    QWidget *leftWidget = new QWidget();
    leftWidget->setMaximumWidth(400);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    
    // Groupe formulaire compteur
    QGroupBox *formGroup = new QGroupBox("Informations Compteur");
    QFormLayout *formLayout = new QFormLayout(formGroup);
    
    m_compteurNumEdit = new QLineEdit();
    m_compteurAttributEdit = new QLineEdit();
    m_compteurIndexSpin = new QSpinBox();
    m_compteurIndexSpin->setRange(0, 999999);
    m_compteurSerieEdit = new QLineEdit();
    
    formLayout->addRow("Numéro:", m_compteurNumEdit);
    formLayout->addRow("Attribut:", m_compteurAttributEdit);
    formLayout->addRow("Index:", m_compteurIndexSpin);
    formLayout->addRow("Série:", m_compteurSerieEdit);
    
    leftLayout->addWidget(formGroup);
    
    // Boutons d'action
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_ajouterCompteurBtn = new QPushButton("Ajouter");
    m_modifierCompteurBtn = new QPushButton("Modifier");
    m_supprimerCompteurBtn = new QPushButton("Supprimer");
    m_archiverCompteurBtn = new QPushButton("Archiver");
    
    m_modifierCompteurBtn->setEnabled(false);
    m_supprimerCompteurBtn->setEnabled(false);
    m_archiverCompteurBtn->setEnabled(false);
    
    buttonLayout->addWidget(m_ajouterCompteurBtn);
    buttonLayout->addWidget(m_modifierCompteurBtn);
    buttonLayout->addWidget(m_supprimerCompteurBtn);
    buttonLayout->addWidget(m_archiverCompteurBtn);
    
    leftLayout->addLayout(buttonLayout);
    
    // Groupe filtre
    QGroupBox *filterGroup = new QGroupBox("Filtres");
    QHBoxLayout *filterLayout = new QHBoxLayout(filterGroup);
    
    QLabel *filterLabel = new QLabel("Afficher:");
    m_filtreCompteurCombo = new QComboBox();
    m_filtreCompteurCombo->addItems({"Tous", "Actifs", "Archivés"});
    
    filterLayout->addWidget(filterLabel);
    filterLayout->addWidget(m_filtreCompteurCombo);
    filterLayout->addStretch();
    
    leftLayout->addWidget(filterGroup);
    leftLayout->addStretch();
    
    // Partie droite : tableau
    QWidget *rightWidget = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    
    QLabel *titleLabel = new QLabel("Liste des Compteurs");
    titleLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    rightLayout->addWidget(titleLabel);
    
    m_compteurTable = new QTableWidget();
    m_compteurTable->setColumnCount(6);
    QStringList headers = {"Numéro", "Attribut", "Index", "Série", "Archivé", "Statut"};
    m_compteurTable->setHorizontalHeaderLabels(headers);
    m_compteurTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_compteurTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_compteurTable->horizontalHeader()->setStretchLastSection(true);
    
    rightLayout->addWidget(m_compteurTable);
    
    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(1, 1);
    
    mainLayout->addWidget(splitter);
}

void MainWindow::setupAbonnementTab()
{
    m_abonnementTab = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(m_abonnementTab);
    
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    
    // Partie gauche : formulaire
    QWidget *leftWidget = new QWidget();
    leftWidget->setMaximumWidth(400);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    
    // Groupe formulaire abonnement
    QGroupBox *formGroup = new QGroupBox("Nouvel Abonnement");
    QFormLayout *formLayout = new QFormLayout(formGroup);
    
    m_abonnementClientCombo = new QComboBox();
    m_abonnementCompteurCombo = new QComboBox();
    
    formLayout->addRow("Client:", m_abonnementClientCombo);
    formLayout->addRow("Compteur:", m_abonnementCompteurCombo);
    
    leftLayout->addWidget(formGroup);
    
    // Boutons d'action
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_creerAbonnementBtn = new QPushButton("Créer Abonnement");
    m_supprimerAbonnementBtn = new QPushButton("Supprimer Abonnement");
    m_supprimerAbonnementBtn->setEnabled(false);
    
    buttonLayout->addWidget(m_creerAbonnementBtn);
    buttonLayout->addWidget(m_supprimerAbonnementBtn);
    buttonLayout->addStretch();
    
    leftLayout->addLayout(buttonLayout);
    leftLayout->addStretch();
    
    // Partie droite : tableau
    QWidget *rightWidget = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    
    QLabel *titleLabel = new QLabel("Liste des Abonnements");
    titleLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    rightLayout->addWidget(titleLabel);
    
    m_abonnementTable = new QTableWidget();
    m_abonnementTable->setColumnCount(5);
    QStringList headers = {"ID", "Client", "Compteur", "Date Abonnement", "Nom Complet"};
    m_abonnementTable->setHorizontalHeaderLabels(headers);
    m_abonnementTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_abonnementTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_abonnementTable->horizontalHeader()->setStretchLastSection(true);
    
    rightLayout->addWidget(m_abonnementTable);
    
    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(1, 1);
    
    mainLayout->addWidget(splitter);
}

void MainWindow::setupFacturationTab()
{
    m_facturationTab = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(m_facturationTab);
    
    // Sous-onglets pour facturation
    m_facturationSubTab = new QTabWidget();
    
    // Sous-onglet Factures
    m_factureTab = new QWidget();
    QHBoxLayout *factureLayout = new QHBoxLayout(m_factureTab);
    
    QSplitter *factureSplitter = new QSplitter(Qt::Horizontal);
    
    // Formulaire facture
    QWidget *factureFormWidget = new QWidget();
    factureFormWidget->setMaximumWidth(400);
    QVBoxLayout *factureFormLayout = new QVBoxLayout(factureFormWidget);
    
    QGroupBox *factureFormGroup = new QGroupBox("Nouvelle Facture");
    QFormLayout *factureFormForm = new QFormLayout(factureFormGroup);
    
    m_factureCompteurCombo = new QComboBox();
    m_factureClientCombo = new QComboBox();
    m_factureSoldeSpin = new QDoubleSpinBox();
    m_factureSoldeSpin->setRange(-9999.99, 9999.99);
    m_factureSoldeSpin->setDecimals(2);
    m_factureSoldeSpin->setSuffix(" €");
    m_factureConsommationSpin = new QSpinBox();
    m_factureConsommationSpin->setRange(0, 99999);
    m_factureConsommationSpin->setSuffix(" m³");
    
    factureFormForm->addRow("Compteur:", m_factureCompteurCombo);
    factureFormForm->addRow("Client:", m_factureClientCombo);
    factureFormForm->addRow("Solde antérieur:", m_factureSoldeSpin);
    factureFormForm->addRow("Consommation:", m_factureConsommationSpin);
    
    factureFormLayout->addWidget(factureFormGroup);
    
    m_creerFactureBtn = new QPushButton("Créer Facture");
    factureFormLayout->addWidget(m_creerFactureBtn);
    factureFormLayout->addStretch();
    
    // Tableau factures
    QWidget *factureTableWidget = new QWidget();
    QVBoxLayout *factureTableLayout = new QVBoxLayout(factureTableWidget);
    
    QLabel *factureTitle = new QLabel("Liste des Factures");
    factureTitle->setStyleSheet("font-weight: bold; font-size: 14px;");
    factureTableLayout->addWidget(factureTitle);
    
    m_factureTable = new QTableWidget();
    m_factureTable->setColumnCount(7);
    QStringList factureHeaders = {"ID", "Compteur", "Client", "Solde Ant.", "Consommation", "Montant", "Date"};
    m_factureTable->setHorizontalHeaderLabels(factureHeaders);
    m_factureTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_factureTable->horizontalHeader()->setStretchLastSection(true);
    
    factureTableLayout->addWidget(m_factureTable);
    
    factureSplitter->addWidget(factureFormWidget);
    factureSplitter->addWidget(factureTableWidget);
    factureSplitter->setStretchFactor(1, 1);
    
    factureLayout->addWidget(factureSplitter);
    
    // Sous-onglet Paiements
    m_paiementTab = new QWidget();
    QHBoxLayout *paiementLayout = new QHBoxLayout(m_paiementTab);
    
    QSplitter *paiementSplitter = new QSplitter(Qt::Horizontal);
    
    // Formulaire paiement
    QWidget *paiementFormWidget = new QWidget();
    paiementFormWidget->setMaximumWidth(400);
    QVBoxLayout *paiementFormLayout = new QVBoxLayout(paiementFormWidget);
    
    QGroupBox *paiementFormGroup = new QGroupBox("Nouveau Paiement");
    QFormLayout *paiementFormForm = new QFormLayout(paiementFormGroup);
    
    m_paiementFactureCombo = new QComboBox();
    m_paiementMontantSpin = new QDoubleSpinBox();
    m_paiementMontantSpin->setRange(0.0, 9999.99);
    m_paiementMontantSpin->setDecimals(2);
    m_paiementMontantSpin->setSuffix(" €");
    
    paiementFormForm->addRow("Facture:", m_paiementFactureCombo);
    paiementFormForm->addRow("Montant:", m_paiementMontantSpin);
    
    paiementFormLayout->addWidget(paiementFormGroup);
    
    m_enregistrerPaiementBtn = new QPushButton("Enregistrer Paiement");
    paiementFormLayout->addWidget(m_enregistrerPaiementBtn);
    paiementFormLayout->addStretch();
    
    // Tableau paiements
    QWidget *paiementTableWidget = new QWidget();
    QVBoxLayout *paiementTableLayout = new QVBoxLayout(paiementTableWidget);
    
    QLabel *paiementTitle = new QLabel("Liste des Paiements");
    paiementTitle->setStyleSheet("font-weight: bold; font-size: 14px;");
    paiementTableLayout->addWidget(paiementTitle);
    
    m_paiementTable = new QTableWidget();
    m_paiementTable->setColumnCount(6);
    QStringList paiementHeaders = {"ID", "Date", "Compteur", "Facture", "Client", "Montant"};
    m_paiementTable->setHorizontalHeaderLabels(paiementHeaders);
    m_paiementTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_paiementTable->horizontalHeader()->setStretchLastSection(true);
    
    paiementTableLayout->addWidget(m_paiementTable);
    
    paiementSplitter->addWidget(paiementFormWidget);
    paiementSplitter->addWidget(paiementTableWidget);
    paiementSplitter->setStretchFactor(1, 1);
    
    paiementLayout->addWidget(paiementSplitter);
    
    // Sous-onglet Prélèvements
    m_prelevementTab = new QWidget();
    QHBoxLayout *prelevementLayout = new QHBoxLayout(m_prelevementTab);
    
    QSplitter *prelevementSplitter = new QSplitter(Qt::Horizontal);
    
    // Formulaire prélèvement
    QWidget *prelevementFormWidget = new QWidget();
    prelevementFormWidget->setMaximumWidth(400);
    QVBoxLayout *prelevementFormLayout = new QVBoxLayout(prelevementFormWidget);
    
    QGroupBox *prelevementFormGroup = new QGroupBox("Nouveau Prélèvement");
    QFormLayout *prelevementFormForm = new QFormLayout(prelevementFormGroup);
    
    m_prelevementCompteurCombo = new QComboBox();
    m_prelevementAncienIndexSpin = new QSpinBox();
    m_prelevementAncienIndexSpin->setRange(0, 999999);
    m_prelevementAncienIndexSpin->setReadOnly(true);
    m_prelevementNouvelIndexSpin = new QSpinBox();
    m_prelevementNouvelIndexSpin->setRange(0, 999999);
    
    prelevementFormForm->addRow("Compteur:", m_prelevementCompteurCombo);
    prelevementFormForm->addRow("Ancien Index:", m_prelevementAncienIndexSpin);
    prelevementFormForm->addRow("Nouvel Index:", m_prelevementNouvelIndexSpin);
    
    prelevementFormLayout->addWidget(prelevementFormGroup);
    
    m_creerPrelevementBtn = new QPushButton("Créer Prélèvement");
    prelevementFormLayout->addWidget(m_creerPrelevementBtn);
    prelevementFormLayout->addStretch();
    
    // Tableau prélèvements
    QWidget *prelevementTableWidget = new QWidget();
    QVBoxLayout *prelevementTableLayout = new QVBoxLayout(prelevementTableWidget);
    
    QLabel *prelevementTitle = new QLabel("Liste des Prélèvements");
    prelevementTitle->setStyleSheet("font-weight: bold; font-size: 14px;");
    prelevementTableLayout->addWidget(prelevementTitle);
    
    m_prelevementTable = new QTableWidget();
    m_prelevementTable->setColumnCount(6);
    QStringList prelevementHeaders = {"ID", "Date", "Compteur", "Ancien Index", "Nouvel Index", "Consommation"};
    m_prelevementTable->setHorizontalHeaderLabels(prelevementHeaders);
    m_prelevementTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_prelevementTable->horizontalHeader()->setStretchLastSection(true);
    
    prelevementTableLayout->addWidget(m_prelevementTable);
    
    prelevementSplitter->addWidget(prelevementFormWidget);
    prelevementSplitter->addWidget(prelevementTableWidget);
    prelevementSplitter->setStretchFactor(1, 1);
    
    prelevementLayout->addWidget(prelevementSplitter);
    
    // Ajouter les sous-onglets
    m_facturationSubTab->addTab(m_factureTab, "Factures");
    m_facturationSubTab->addTab(m_paiementTab, "Paiements");
    m_facturationSubTab->addTab(m_prelevementTab, "Prélèvements");
    
    mainLayout->addWidget(m_facturationSubTab);
}

void MainWindow::connectSlots()
{
    // Connexions pour les clients
    connect(m_ajouterClientBtn, &QPushButton::clicked, this, &MainWindow::ajouterClient);
    connect(m_modifierClientBtn, &QPushButton::clicked, this, &MainWindow::modifierClient);
    connect(m_supprimerClientBtn, &QPushButton::clicked, this, &MainWindow::supprimerClient);
    connect(m_ficheClientBtn, &QPushButton::clicked, this, &MainWindow::afficherFicheClient);
    connect(m_rechercherClientBtn, &QPushButton::clicked, this, &MainWindow::rechercherClients);
    connect(m_clientTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::selectionClientChanged);
    
    // Connexions pour les compteurs
    connect(m_ajouterCompteurBtn, &QPushButton::clicked, this, &MainWindow::ajouterCompteur);
    connect(m_modifierCompteurBtn, &QPushButton::clicked, this, &MainWindow::modifierCompteur);
    connect(m_supprimerCompteurBtn, &QPushButton::clicked, this, &MainWindow::supprimerCompteur);
    connect(m_archiverCompteurBtn, &QPushButton::clicked, this, &MainWindow::archiverCompteur);
    connect(m_compteurTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::selectionCompteurChanged);
    connect(m_filtreCompteurCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::filtrerCompteurs);
    
    // Connexions pour les abonnements
    connect(m_creerAbonnementBtn, &QPushButton::clicked, this, &MainWindow::creerAbonnement);
    connect(m_supprimerAbonnementBtn, &QPushButton::clicked, this, &MainWindow::supprimerAbonnement);
    
    // Connexions pour la facturation
    connect(m_creerFactureBtn, &QPushButton::clicked, this, &MainWindow::creerFacture);
    connect(m_enregistrerPaiementBtn, &QPushButton::clicked, this, &MainWindow::enregistrerPaiement);
    connect(m_creerPrelevementBtn, &QPushButton::clicked, this, &MainWindow::creerPrelevement);
    
    // Connexions pour actualiser les données
    connect(m_clientManager, &ClientManager::clientAjoute, this, &MainWindow::chargerClients);
    connect(m_clientManager, &ClientManager::clientModifie, this, &MainWindow::chargerClients);
    connect(m_clientManager, &ClientManager::clientSupprime, this, &MainWindow::chargerClients);
    
    connect(m_compteurManager, &CompteurManager::compteurAjoute, this, &MainWindow::chargerCompteurs);
    connect(m_compteurManager, &CompteurManager::compteurModifie, this, &MainWindow::chargerCompteurs);
    connect(m_compteurManager, &CompteurManager::compteurSupprime, this, &MainWindow::chargerCompteurs);
    connect(m_compteurManager, &CompteurManager::compteurArchive, this, &MainWindow::chargerCompteurs);
    
    connect(m_abonnementManager, &AbonnementManager::abonnementCree, this, &MainWindow::chargerAbonnements);
    connect(m_abonnementManager, &AbonnementManager::abonnementSupprime, this, &MainWindow::chargerAbonnements);
    
    connect(m_facturationManager, &FacturationManager::factureCreee, this, &MainWindow::chargerFactures);
    connect(m_facturationManager, &FacturationManager::paiementEnregistre, this, &MainWindow::chargerPaiements);
    connect(m_facturationManager, &FacturationManager::prelevementCree, this, &MainWindow::chargerPrelevements);
    
    // Connexion pour mettre à jour les combos quand on change d'onglet de prélèvement
    connect(m_prelevementCompteurCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int index) {
        if (index >= 0 && m_prelevementCompteurCombo->count() > 0) {
            QString numCompteur = m_prelevementCompteurCombo->currentData().toString();
            Compteur compteur = m_compteurManager->obtenirCompteur(numCompteur);
            m_prelevementAncienIndexSpin->setValue(compteur.getAncienIndex());
            m_prelevementNouvelIndexSpin->setMinimum(compteur.getAncienIndex());
        }
    });
}

// Implémentation des slots pour les clients
void MainWindow::ajouterClient()
{
    QString nom = m_clientNomEdit->text().trimmed();
    QString prenom = m_clientPrenomEdit->text().trimmed();
    QString adresse = m_clientAdresseEdit->text().trimmed();
    QString telephone = m_clientTelephoneEdit->text().trimmed();
    
    if (nom.isEmpty() || prenom.isEmpty() || adresse.isEmpty()) {
        QMessageBox::warning(this, "Champs requis", "Veuillez remplir tous les champs obligatoires (nom, prénom, adresse).");
        return;
    }
    
    Client client(0, nom, prenom, adresse, telephone);
    if (m_clientManager->ajouterClient(client)) {
        // Vider les champs après ajout réussi
        m_clientNomEdit->clear();
        m_clientPrenomEdit->clear();
        m_clientAdresseEdit->clear();
        m_clientTelephoneEdit->clear();
    }
}

void MainWindow::modifierClient()
{
    int row = m_clientTable->currentRow();
    if (row < 0) return;
    
    int idClient = m_clientTable->item(row, 0)->text().toInt();
    QString nom = m_clientNomEdit->text().trimmed();
    QString prenom = m_clientPrenomEdit->text().trimmed();
    QString adresse = m_clientAdresseEdit->text().trimmed();
    QString telephone = m_clientTelephoneEdit->text().trimmed();
    
    if (nom.isEmpty() || prenom.isEmpty() || adresse.isEmpty()) {
        QMessageBox::warning(this, "Champs requis", "Veuillez remplir tous les champs obligatoires.");
        return;
    }
    
    Client client(idClient, nom, prenom, adresse, telephone);
    m_clientManager->modifierClient(client);
}

void MainWindow::supprimerClient()
{
    int row = m_clientTable->currentRow();
    if (row < 0) return;
    
    int idClient = m_clientTable->item(row, 0)->text().toInt();
    QString nom = m_clientTable->item(row, 1)->text();
    QString prenom = m_clientTable->item(row, 2)->text();
    
    int ret = QMessageBox::question(this, "Confirmation", 
        QString("Êtes-vous sûr de vouloir supprimer le client %1 %2 ?").arg(prenom, nom),
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        m_clientManager->supprimerClient(idClient);
    }
}

void MainWindow::selectionClientChanged()
{
    int row = m_clientTable->currentRow();
    bool hasSelection = (row >= 0);
    
    m_modifierClientBtn->setEnabled(hasSelection);
    m_supprimerClientBtn->setEnabled(hasSelection);
    m_ficheClientBtn->setEnabled(hasSelection);
    
    if (hasSelection) {
        // Remplir les champs avec les données sélectionnées
        m_clientNomEdit->setText(m_clientTable->item(row, 1)->text());
        m_clientPrenomEdit->setText(m_clientTable->item(row, 2)->text());
        m_clientAdresseEdit->setText(m_clientTable->item(row, 3)->text());
        m_clientTelephoneEdit->setText(m_clientTable->item(row, 4)->text());
        
        // Afficher info client
        int idClient = m_clientTable->item(row, 0)->text().toInt();
        QList<Abonnement> abonnements = m_abonnementManager->obtenirAbonnementsClient(idClient);
        m_clientInfoLabel->setText(QString("Client sélectionné: %1 %2\nAbonnements actifs: %3")
            .arg(m_clientTable->item(row, 2)->text())
            .arg(m_clientTable->item(row, 1)->text())
            .arg(abonnements.size()));
    } else {
        // Vider les champs
        m_clientNomEdit->clear();
        m_clientPrenomEdit->clear();
        m_clientAdresseEdit->clear();
        m_clientTelephoneEdit->clear();
        m_clientInfoLabel->setText("Sélectionnez un client pour voir les détails");
    }
}

void MainWindow::chargerClients()
{
    QList<Client> clients = m_clientManager->obtenirTousLesClients();
    
    m_clientTable->setRowCount(clients.size());
    
    for (int i = 0; i < clients.size(); ++i) {
        const Client& client = clients[i];
        m_clientTable->setItem(i, 0, new QTableWidgetItem(QString::number(client.getIdClient())));
        m_clientTable->setItem(i, 1, new QTableWidgetItem(client.getNom()));
        m_clientTable->setItem(i, 2, new QTableWidgetItem(client.getPrenom()));
        m_clientTable->setItem(i, 3, new QTableWidgetItem(client.getAdresse()));
        m_clientTable->setItem(i, 4, new QTableWidgetItem(client.getTelephone()));
    }
    
    // Actualiser les ComboBox
    m_abonnementClientCombo->clear();
    m_factureClientCombo->clear();
    for (const Client& client : clients) {
        QString displayText = QString("%1 %2 (ID: %3)")
            .arg(client.getPrenom())
            .arg(client.getNom())
            .arg(client.getIdClient());
        m_abonnementClientCombo->addItem(displayText, client.getIdClient());
        m_factureClientCombo->addItem(displayText, client.getIdClient());
    }
}

void MainWindow::rechercherClients()
{
    QString terme = m_rechercheClientEdit->text().trimmed();
    if (terme.isEmpty()) {
        chargerClients();
        return;
    }
    
    QList<Client> clients = m_clientManager->rechercherClientsParNom(terme);
    
    m_clientTable->setRowCount(clients.size());
    
    for (int i = 0; i < clients.size(); ++i) {
        const Client& client = clients[i];
        m_clientTable->setItem(i, 0, new QTableWidgetItem(QString::number(client.getIdClient())));
        m_clientTable->setItem(i, 1, new QTableWidgetItem(client.getNom()));
        m_clientTable->setItem(i, 2, new QTableWidgetItem(client.getPrenom()));
        m_clientTable->setItem(i, 3, new QTableWidgetItem(client.getAdresse()));
        m_clientTable->setItem(i, 4, new QTableWidgetItem(client.getTelephone()));
    }
}

void MainWindow::afficherFicheClient()
{
    int row = m_clientTable->currentRow();
    if (row < 0) return;
    
    int idClient = m_clientTable->item(row, 0)->text().toInt();
    Client client = m_clientManager->obtenirClient(idClient);
    QList<Abonnement> abonnements = m_abonnementManager->obtenirAbonnementsClient(idClient);
    QList<Facture> factures = m_facturationManager->obtenirFacturesClient(idClient);
    
    QString fiche = QString("=== FICHE CLIENT ===\n\n");
    fiche += QString("Nom: %1\nPrénom: %2\nAdresse: %3\nTéléphone: %4\n\n")
        .arg(client.getNom())
        .arg(client.getPrenom())
        .arg(client.getAdresse())
        .arg(client.getTelephone());
    
    fiche += QString("=== COMPTEURS ABONNÉS (%1) ===\n").arg(abonnements.size());
    for (const Abonnement& abonnement : abonnements) {
        Compteur compteur = m_compteurManager->obtenirCompteur(abonnement.getNumCompteur());
        fiche += QString("- Compteur %1 (Index: %2, Série: %3)\n")
            .arg(abonnement.getNumCompteur())
            .arg(compteur.getAncienIndex())
            .arg(compteur.getSerie());
    }
    
    double totalFactures = 0;
    fiche += QString("\n=== FACTURES (%1) ===\n").arg(factures.size());
    for (const Facture& facture : factures) {
        totalFactures += facture.getMontant();
        fiche += QString("- Facture #%1: %2€ (Consommation: %3m³, Date: %4)\n")
            .arg(facture.getIdFacture())
            .arg(facture.getMontant(), 0, 'f', 2)
            .arg(facture.getConsommation())
            .arg(facture.getDateCreation().toString("dd/MM/yyyy"));
    }
    
    fiche += QString("\nTOTAL FACTURES: %1€").arg(totalFactures, 0, 'f', 2);
    
    QMessageBox::information(this, "Fiche Client", fiche);
}

// Implémentation des slots pour les compteurs
void MainWindow::ajouterCompteur()
{
    QString numero = m_compteurNumEdit->text().trimmed();
    QString attribut = m_compteurAttributEdit->text().trimmed();
    int index = m_compteurIndexSpin->value();
    QString serie = m_compteurSerieEdit->text().trimmed();
    
    if (numero.isEmpty()) {
        QMessageBox::warning(this, "Champ requis", "Le numéro de compteur est obligatoire.");
        return;
    }
    
    Compteur compteur(numero, attribut, index, serie);
    if (m_compteurManager->ajouterCompteur(compteur)) {
        // Vider les champs après ajout réussi
        m_compteurNumEdit->clear();
        m_compteurAttributEdit->clear();
        m_compteurIndexSpin->setValue(0);
        m_compteurSerieEdit->clear();
    }
}

void MainWindow::modifierCompteur()
{
    int row = m_compteurTable->currentRow();
    if (row < 0) return;
    
    QString numero = m_compteurNumEdit->text().trimmed();
    QString attribut = m_compteurAttributEdit->text().trimmed();
    int index = m_compteurIndexSpin->value();
    QString serie = m_compteurSerieEdit->text().trimmed();
    bool archive = m_compteurTable->item(row, 4)->text() == "Oui";
    
    if (numero.isEmpty()) {
        QMessageBox::warning(this, "Champ requis", "Le numéro de compteur est obligatoire.");
        return;
    }
    
    Compteur compteur(numero, attribut, index, serie, archive);
    m_compteurManager->modifierCompteur(compteur);
}

void MainWindow::supprimerCompteur()
{
    int row = m_compteurTable->currentRow();
    if (row < 0) return;
    
    QString numCompteur = m_compteurTable->item(row, 0)->text();
    
    int ret = QMessageBox::question(this, "Confirmation", 
        QString("Êtes-vous sûr de vouloir supprimer le compteur %1 ?").arg(numCompteur),
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        m_compteurManager->supprimerCompteur(numCompteur);
    }
}

void MainWindow::archiverCompteur()
{
    int row = m_compteurTable->currentRow();
    if (row < 0) return;
    
    QString numCompteur = m_compteurTable->item(row, 0)->text();
    bool isArchive = m_compteurTable->item(row, 4)->text() == "Oui";
    
    if (isArchive) {
        m_compteurManager->desarchiverCompteur(numCompteur);
    } else {
        m_compteurManager->archiverCompteur(numCompteur);
    }
}

void MainWindow::selectionCompteurChanged()
{
    int row = m_compteurTable->currentRow();
    bool hasSelection = (row >= 0);
    
    m_modifierCompteurBtn->setEnabled(hasSelection);
    m_supprimerCompteurBtn->setEnabled(hasSelection);
    m_archiverCompteurBtn->setEnabled(hasSelection);
    
    if (hasSelection) {
        // Remplir les champs avec les données sélectionnées
        m_compteurNumEdit->setText(m_compteurTable->item(row, 0)->text());
        m_compteurAttributEdit->setText(m_compteurTable->item(row, 1)->text());
        m_compteurIndexSpin->setValue(m_compteurTable->item(row, 2)->text().toInt());
        m_compteurSerieEdit->setText(m_compteurTable->item(row, 3)->text());
        
        // Changer le texte du bouton archive
        bool isArchive = m_compteurTable->item(row, 4)->text() == "Oui";
        m_archiverCompteurBtn->setText(isArchive ? "Désarchiver" : "Archiver");
    } else {
        // Vider les champs
        m_compteurNumEdit->clear();
        m_compteurAttributEdit->clear();
        m_compteurIndexSpin->setValue(0);
        m_compteurSerieEdit->clear();
        m_archiverCompteurBtn->setText("Archiver");
    }
}

void MainWindow::chargerCompteurs()
{
    QList<Compteur> compteurs;
    
    switch (m_filtreCompteurCombo->currentIndex()) {
        case 0: // Tous
            compteurs = m_compteurManager->obtenirTousLesCompteurs();
            break;
        case 1: // Actifs
            compteurs = m_compteurManager->obtenirCompteursActifs();
            break;
        case 2: // Archivés
            compteurs = m_compteurManager->obtenirCompteursArchives();
            break;
    }
    
    m_compteurTable->setRowCount(compteurs.size());
    
    for (int i = 0; i < compteurs.size(); ++i) {
        const Compteur& compteur = compteurs[i];
        m_compteurTable->setItem(i, 0, new QTableWidgetItem(compteur.getNumCompteur()));
        m_compteurTable->setItem(i, 1, new QTableWidgetItem(compteur.getAttributComp()));
        m_compteurTable->setItem(i, 2, new QTableWidgetItem(QString::number(compteur.getAncienIndex())));
        m_compteurTable->setItem(i, 3, new QTableWidgetItem(compteur.getSerie()));
        m_compteurTable->setItem(i, 4, new QTableWidgetItem(compteur.isArchive() ? "Oui" : "Non"));
        m_compteurTable->setItem(i, 5, new QTableWidgetItem(compteur.isArchive() ? "Archivé" : "Actif"));
    }
    
    // Actualiser les ComboBox
    m_abonnementCompteurCombo->clear();
    m_factureCompteurCombo->clear();
    m_prelevementCompteurCombo->clear();
    QList<Compteur> compteursActifs = m_compteurManager->obtenirCompteursActifs();
    for (const Compteur& compteur : compteursActifs) {
        QString displayText = QString("%1 (Index: %2)")
            .arg(compteur.getNumCompteur())
            .arg(compteur.getAncienIndex());
        m_abonnementCompteurCombo->addItem(displayText, compteur.getNumCompteur());
        m_factureCompteurCombo->addItem(displayText, compteur.getNumCompteur());
        m_prelevementCompteurCombo->addItem(displayText, compteur.getNumCompteur());
    }
}

void MainWindow::filtrerCompteurs()
{
    chargerCompteurs();
}

// Implémentation des slots pour les abonnements
void MainWindow::creerAbonnement()
{
    if (m_abonnementClientCombo->currentIndex() < 0 || m_abonnementCompteurCombo->currentIndex() < 0) {
        QMessageBox::warning(this, "Sélection requise", "Veuillez sélectionner un client et un compteur.");
        return;
    }
    
    int idClient = m_abonnementClientCombo->currentData().toInt();
    QString numCompteur = m_abonnementCompteurCombo->currentData().toString();
    
    m_abonnementManager->creerAbonnement(idClient, numCompteur);
}

void MainWindow::supprimerAbonnement()
{
    int row = m_abonnementTable->currentRow();
    if (row < 0) return;
    
    int idAbonnement = m_abonnementTable->item(row, 0)->text().toInt();
    QString client = m_abonnementTable->item(row, 4)->text();
    QString compteur = m_abonnementTable->item(row, 2)->text();
    
    int ret = QMessageBox::question(this, "Confirmation", 
        QString("Êtes-vous sûr de vouloir supprimer l'abonnement %1 - Compteur %2 ?").arg(client, compteur),
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        m_abonnementManager->supprimerAbonnement(idAbonnement);
    }
}

void MainWindow::chargerAbonnements()
{
    QList<Abonnement> abonnements = m_abonnementManager->obtenirTousLesAbonnements();
    
    m_abonnementTable->setRowCount(abonnements.size());
    
    for (int i = 0; i < abonnements.size(); ++i) {
        const Abonnement& abonnement = abonnements[i];
        Client client = m_clientManager->obtenirClient(abonnement.getIdClient());
        
        m_abonnementTable->setItem(i, 0, new QTableWidgetItem(QString::number(abonnement.getId())));
        m_abonnementTable->setItem(i, 1, new QTableWidgetItem(QString::number(abonnement.getIdClient())));
        m_abonnementTable->setItem(i, 2, new QTableWidgetItem(abonnement.getNumCompteur()));
        m_abonnementTable->setItem(i, 3, new QTableWidgetItem(abonnement.getDateAbonnement().toString("dd/MM/yyyy")));
        m_abonnementTable->setItem(i, 4, new QTableWidgetItem(QString("%1 %2").arg(client.getPrenom(), client.getNom())));
    }
    
    // Enable/disable delete button
    m_supprimerAbonnementBtn->setEnabled(m_abonnementTable->currentRow() >= 0);
}

// Implémentation des slots pour la facturation
void MainWindow::creerFacture()
{
    if (m_factureCompteurCombo->currentIndex() < 0 || m_factureClientCombo->currentIndex() < 0) {
        QMessageBox::warning(this, "Sélection requise", "Veuillez sélectionner un compteur et un client.");
        return;
    }
    
    QString numCompteur = m_factureCompteurCombo->currentData().toString();
    int idClient = m_factureClientCombo->currentData().toInt();
    double soldeAnterieur = m_factureSoldeSpin->value();
    int consommation = m_factureConsommationSpin->value();
    
    if (m_facturationManager->creerFacture(numCompteur, idClient, soldeAnterieur, consommation)) {
        // Reset du formulaire
        m_factureSoldeSpin->setValue(0.0);
        m_factureConsommationSpin->setValue(0);
    }
}

void MainWindow::enregistrerPaiement()
{
    if (m_paiementFactureCombo->currentIndex() < 0) {
        QMessageBox::warning(this, "Sélection requise", "Veuillez sélectionner une facture.");
        return;
    }
    
    // Récupérer les données de la facture sélectionnée
    QStringList factureData = m_paiementFactureCombo->currentData().toString().split("|");
    if (factureData.size() != 3) return;
    
    int idFacture = factureData[0].toInt();
    QString numCompteur = factureData[1];
    int idClient = factureData[2].toInt();
    double mensualite = m_paiementMontantSpin->value();
    
    if (mensualite <= 0) {
        QMessageBox::warning(this, "Montant invalide", "Veuillez saisir un montant valide.");
        return;
    }
    
    if (m_facturationManager->enregistrerPaiement(idFacture, numCompteur, idClient, mensualite)) {
        m_paiementMontantSpin->setValue(0.0);
    }
}

void MainWindow::creerPrelevement()
{
    if (m_prelevementCompteurCombo->currentIndex() < 0) {
        QMessageBox::warning(this, "Sélection requise", "Veuillez sélectionner un compteur.");
        return;
    }
    
    QString numCompteur = m_prelevementCompteurCombo->currentData().toString();
    int ancienIndex = m_prelevementAncienIndexSpin->value();
    int nouvelIndex = m_prelevementNouvelIndexSpin->value();
    
    if (nouvelIndex <= ancienIndex) {
        QMessageBox::warning(this, "Index invalide", "Le nouvel index doit être supérieur à l'ancien index.");
        return;
    }
    
    if (m_facturationManager->creerPrelevement(numCompteur, nouvelIndex, ancienIndex)) {
        // Actualiser les compteurs pour refléter le nouvel index
        chargerCompteurs();
        // Reset du formulaire
        m_prelevementNouvelIndexSpin->setValue(0);
    }
}

void MainWindow::chargerFactures()
{
    QList<Facture> factures = m_facturationManager->obtenirToutesLesFactures();
    
    m_factureTable->setRowCount(factures.size());
    
    for (int i = 0; i < factures.size(); ++i) {
        const Facture& facture = factures[i];
        Client client = m_clientManager->obtenirClient(facture.getIdClient());
        
        m_factureTable->setItem(i, 0, new QTableWidgetItem(QString::number(facture.getIdFacture())));
        m_factureTable->setItem(i, 1, new QTableWidgetItem(facture.getNumCompteur()));
        m_factureTable->setItem(i, 2, new QTableWidgetItem(QString("%1 %2").arg(client.getPrenom(), client.getNom())));
        m_factureTable->setItem(i, 3, new QTableWidgetItem(QString::number(facture.getSoldeAnterieur(), 'f', 2)));
        m_factureTable->setItem(i, 4, new QTableWidgetItem(QString::number(facture.getConsommation())));
        m_factureTable->setItem(i, 5, new QTableWidgetItem(QString::number(facture.getMontant(), 'f', 2)));
        m_factureTable->setItem(i, 6, new QTableWidgetItem(facture.getDateCreation().toString("dd/MM/yyyy")));
    }
    
    // Actualiser le combo des paiements
    m_paiementFactureCombo->clear();
    for (const Facture& facture : factures) {
        Client client = m_clientManager->obtenirClient(facture.getIdClient());
        QString displayText = QString("Facture #%1 - %2 %3 (%4€)")
            .arg(facture.getIdFacture())
            .arg(client.getPrenom())
            .arg(client.getNom())
            .arg(facture.getMontant(), 0, 'f', 2);
        QString data = QString("%1|%2|%3")
            .arg(facture.getIdFacture())
            .arg(facture.getNumCompteur())
            .arg(facture.getIdClient());
        m_paiementFactureCombo->addItem(displayText, data);
    }
}

void MainWindow::chargerPaiements()
{
    QList<Facturation> paiements = m_facturationManager->obtenirTousLesPaiements();
    
    m_paiementTable->setRowCount(paiements.size());
    
    for (int i = 0; i < paiements.size(); ++i) {
        const Facturation& paiement = paiements[i];
        Client client = m_clientManager->obtenirClient(paiement.getIdClient());
        
        m_paiementTable->setItem(i, 0, new QTableWidgetItem(QString::number(paiement.getId())));
        m_paiementTable->setItem(i, 1, new QTableWidgetItem(paiement.getDatePaiement().toString("dd/MM/yyyy")));
        m_paiementTable->setItem(i, 2, new QTableWidgetItem(paiement.getNumCompteur()));
        m_paiementTable->setItem(i, 3, new QTableWidgetItem(QString::number(paiement.getIdFacture())));
        m_paiementTable->setItem(i, 4, new QTableWidgetItem(QString("%1 %2").arg(client.getPrenom(), client.getNom())));
        m_paiementTable->setItem(i, 5, new QTableWidgetItem(QString::number(paiement.getMensualite(), 'f', 2)));
    }
}

void MainWindow::chargerPrelevements()
{
    QList<Prelevement> prelevements = m_facturationManager->obtenirTousLesPrelevements();
    
    m_prelevementTable->setRowCount(prelevements.size());
    
    for (int i = 0; i < prelevements.size(); ++i) {
        const Prelevement& prelevement = prelevements[i];
        
        m_prelevementTable->setItem(i, 0, new QTableWidgetItem(QString::number(prelevement.getIdPreleve())));
        m_prelevementTable->setItem(i, 1, new QTableWidgetItem(prelevement.getDatePrelevement().toString("dd/MM/yyyy")));
        m_prelevementTable->setItem(i, 2, new QTableWidgetItem(prelevement.getNumCompteur()));
        m_prelevementTable->setItem(i, 3, new QTableWidgetItem(QString::number(prelevement.getAncienIndex())));
        m_prelevementTable->setItem(i, 4, new QTableWidgetItem(QString::number(prelevement.getNewIndex())));
        m_prelevementTable->setItem(i, 5, new QTableWidgetItem(QString::number(prelevement.getConsommation())));
    }
}