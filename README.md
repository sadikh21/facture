# GestionFacturationEau

Application de bureau Qt/C++ pour gérer les clients, les compteurs, les abonnements, les factures et les prélèvements d’un service de facturation d’eau.

## Technologies

- C++17 et Qt Widgets
- Qt SQL avec SQLite pour les données locales

## Ouvrir et compiler

1. Ouvrir `GestionFacturationEau.pro` dans Qt Creator.
2. Sélectionner un kit Qt Desktop disposant des modules Widgets et SQL ainsi que du pilote SQLite.
3. Compiler et lancer le projet.

Au premier démarrage, l’application crée des comptes locaux administrateur et gestionnaire avec des mots de passe aléatoires. Ils s’affichent une seule fois dans l’application ; conserve-les en lieu sûr.

La base SQLite est créée localement et ignorée par Git. Aucune base de données réelle ni donnée client n’est incluse dans ce dépôt.
