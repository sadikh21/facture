#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QCheckBox>

class UserManager;

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();
    
    QString getUtilisateurConnecte() const { return m_utilisateurConnecte; }
    
private slots:
    void tentativeConnexion();
    void afficherMotDePasse();
    void creerCompteDefaut();
    
private:
    void setupUI();
    void connectSlots();
    bool authentifierUtilisateur(const QString& email, const QString& motDePasse);
    
    // Interface
    QLineEdit *m_emailEdit;
    QLineEdit *m_motDePasseEdit;
    QPushButton *m_connexionBtn;
    QPushButton *m_annulerBtn;
    QPushButton *m_creerCompteBtn;
    QCheckBox *m_afficherMdpCheck;
    QLabel *m_messageLabel;
    QLabel *m_infoLabel;
    
    // Gestionnaire
    UserManager *m_userManager;
    
    // Utilisateur connecté
    QString m_utilisateurConnecte;
};

#endif // LOGINDIALOG_H