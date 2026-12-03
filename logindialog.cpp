#include "logindialog.h"
#include "usermanager.h"
#include <QMessageBox>
#include <QUuid>
#include <QApplication>
#include <QIcon>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , m_userManager(new UserManager(this))
{
    setupUI();
    connectSlots();
    
    setWindowTitle("Connexion - Gestion Facturation Eau");
    setWindowIcon(QIcon(":/icons/water.png")); // Optionnel
    setModal(true);
    setFixedSize(400, 300);
    
    // Créer des comptes par défaut si nécessaire
    creerCompteDefaut();
}

LoginDialog::~LoginDialog()
{
}

void LoginDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Titre de l'application
    QLabel *titleLabel = new QLabel("🌊 GESTION FACTURATION EAU 🌊");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2E8B57; margin: 10px;");
    mainLayout->addWidget(titleLabel);
    
    // Groupe de connexion
    QGroupBox *loginGroup = new QGroupBox("Authentification");
    QFormLayout *formLayout = new QFormLayout(loginGroup);
    
    m_emailEdit = new QLineEdit();
    m_emailEdit->setPlaceholderText("admin@eau.fr");
    m_motDePasseEdit = new QLineEdit();
    m_motDePasseEdit->setEchoMode(QLineEdit::Password);
    m_motDePasseEdit->setPlaceholderText("Entrez votre mot de passe");
    
    formLayout->addRow("Email:", m_emailEdit);
    formLayout->addRow("Mot de passe:", m_motDePasseEdit);
    
    // Case à cocher pour afficher le mot de passe
    m_afficherMdpCheck = new QCheckBox("Afficher le mot de passe");
    formLayout->addRow("", m_afficherMdpCheck);
    
    mainLayout->addWidget(loginGroup);
    
    // Message d'erreur/info
    m_messageLabel = new QLabel("");
    m_messageLabel->setStyleSheet("color: red; font-weight: bold;");
    m_messageLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_messageLabel);
    
    // Boutons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_connexionBtn = new QPushButton("Se Connecter");
    m_connexionBtn->setStyleSheet("QPushButton { background-color: #2E8B57; color: white; font-weight: bold; padding: 8px; } QPushButton:hover { background-color: #228B22; }");
    m_connexionBtn->setDefault(true);
    
    m_creerCompteBtn = new QPushButton("Créer Compte Admin");
    m_creerCompteBtn->setStyleSheet("QPushButton { background-color: #4682B4; color: white; padding: 8px; } QPushButton:hover { background-color: #4169E1; }");
    
    m_annulerBtn = new QPushButton("Annuler");
    
    buttonLayout->addWidget(m_connexionBtn);
    buttonLayout->addWidget(m_creerCompteBtn);
    buttonLayout->addWidget(m_annulerBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    // Informations par défaut
    m_infoLabel = new QLabel("💡 Compte par défaut:\nEmail: admin@eau.fr\nMot de passe: admin123");
    m_infoLabel->setStyleSheet("color: #666666; font-size: 11px; border: 1px solid #cccccc; padding: 5px; background-color: #f9f9f9;");
    m_infoLabel->setWordWrap(true);
    mainLayout->addWidget(m_infoLabel);
    
    mainLayout->addStretch();
}

void LoginDialog::connectSlots()
{
    connect(m_connexionBtn, &QPushButton::clicked, this, &LoginDialog::tentativeConnexion);
    connect(m_annulerBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_creerCompteBtn, &QPushButton::clicked, this, &LoginDialog::creerCompteDefaut);
    connect(m_afficherMdpCheck, &QCheckBox::toggled, this, &LoginDialog::afficherMotDePasse);
    
    // Connexion sur Entrée
    connect(m_emailEdit, &QLineEdit::returnPressed, this, &LoginDialog::tentativeConnexion);
    connect(m_motDePasseEdit, &QLineEdit::returnPressed, this, &LoginDialog::tentativeConnexion);
}

void LoginDialog::tentativeConnexion()
{
    QString email = m_emailEdit->text().trimmed();
    QString motDePasse = m_motDePasseEdit->text();
    
    if (email.isEmpty() || motDePasse.isEmpty()) {
        m_messageLabel->setText("⚠️ Veuillez remplir tous les champs !");
        return;
    }
    
    if (authentifierUtilisateur(email, motDePasse)) {
        m_messageLabel->setText("✅ Connexion réussie !");
        m_messageLabel->setStyleSheet("color: green; font-weight: bold;");
        
        // Récupérer les infos de l'utilisateur
        User utilisateur = m_userManager->obtenirUtilisateurParEmail(email);
        m_utilisateurConnecte = QString("%1 %2").arg(utilisateur.getPrenom(), utilisateur.getNom());
        
        accept(); // Fermer le dialog avec succès
    } else {
        m_messageLabel->setText("❌ Email ou mot de passe incorrect !");
        m_messageLabel->setStyleSheet("color: red; font-weight: bold;");
        m_motDePasseEdit->clear();
        m_motDePasseEdit->setFocus();
    }
}

void LoginDialog::afficherMotDePasse()
{
    if (m_afficherMdpCheck->isChecked()) {
        m_motDePasseEdit->setEchoMode(QLineEdit::Normal);
    } else {
        m_motDePasseEdit->setEchoMode(QLineEdit::Password);
    }
}

void LoginDialog::creerCompteDefaut()
{
    QString comptesCrees;

    const QString emailAdmin = "admin@facturation-eau.local";
    if (!m_userManager->emailExiste(emailAdmin)) {
        const QString motDePasseAdmin = QUuid::createUuid().toString(QUuid::WithoutBraces);
        User adminUser(0, "Administrateur", "Local", emailAdmin, "N/A", motDePasseAdmin);
        if (m_userManager->ajouterUtilisateur(adminUser)) {
            comptesCrees += "Administrateur\nAdresse : " + emailAdmin
                + "\nMot de passe temporaire : " + motDePasseAdmin + "\n\n";
        }
    }

    const QString emailGestionnaire = "gestionnaire@facturation-eau.local";
    if (!m_userManager->emailExiste(emailGestionnaire)) {
        const QString motDePasseGestionnaire = QUuid::createUuid().toString(QUuid::WithoutBraces);
        User gestUser(0, "Gestionnaire", "Local", emailGestionnaire, "N/A", motDePasseGestionnaire);
        if (m_userManager->ajouterUtilisateur(gestUser)) {
            comptesCrees += "Gestionnaire\nAdresse : " + emailGestionnaire
                + "\nMot de passe temporaire : " + motDePasseGestionnaire + "\n\n";
        }
    }

    if (!comptesCrees.isEmpty()) {
        QMessageBox::information(this, "Comptes initiaux",
            "Les comptes locaux suivants ont été créés. Conservez ces mots de passe :\n\n" + comptesCrees);
    }
}

bool LoginDialog::authentifierUtilisateur(const QString& email, const QString& motDePasse)
{
    return m_userManager->authentifierUtilisateur(email, motDePasse);
}