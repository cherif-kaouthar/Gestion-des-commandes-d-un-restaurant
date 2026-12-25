# Diva's Girl's Restaurant — Site web & espace de gestion

Site statique en **HTML / CSS / JavaScript** (français), thème beige / vert / bordeaux.

## Ouvrir le site
Double-cliquez sur `index.html` dans votre navigateur. Aucune installation ni connexion Internet n'est nécessaire : toutes les illustrations par défaut sont locales (`assets/`).

## Pages
- `index.html` — Accueil (présentation, spécialités issues de la carte, appel à la réservation)
- `menu.html` — Carte complète générée depuis les Paramètres
- `reservation.html` — Formulaire de réservation client (enregistre la demande + lien e-mail)
- `reservations.html` — Espace de gestion : **calendrier** et **liste des réservations** (changement de statut, suppression, ajout manuel, filtres, export CSV)
- `parametres.html` — Espace de gestion : **informations du restaurant** (nom, téléphone, e-mail, adresse, horaires), **gestion de la carte** (ajouter / modifier / supprimer des recettes, photo par recette, mise en avant sur l'accueil) et **sauvegarde JSON**

## Comment ça marche ?
Les informations, la carte (avec les photos) et les réservations sont enregistrées dans le `localStorage` du navigateur via `data.js`.

- Toute modification dans **Paramètres** est appliquée immédiatement à toutes les pages.
- Une réservation soumise depuis **Réserver** apparaît aussitôt dans le calendrier et la liste de **Réservations**.
- Les photos uploadées sont compressées automatiquement pour tenir dans le stockage local.
- **Sauvegarde** : exportez un fichier JSON depuis l'onglet « Sauvegarde » de Paramètres pour conserver ou transférer vos données (les réservations peuvent aussi être exportées en CSV).

> **Limite importante :** ces données restent sur l'appareil/navigateur utilisé. Elles ne sont pas partagées entre plusieurs ordinateurs ou visiteurs. Pour un fonctionnement multi-appareils réel (réservations reçues de clients externes), il faudra brancher un serveur et une base de données.

## Personnaliser
- **Informations & carte** : directement dans `parametres.html` (interface graphique).
- **Couleurs** : variables en haut de `styles.css` (`--bg`, `--green`, `--burgundy`, etc.).
- **Illustrations par défaut** : fichiers SVG dans `assets/`.

## Fichiers
```
website/
├── index.html
├── menu.html
├── reservation.html
├── reservations.html
├── parametres.html
├── styles.css
├── data.js           (données par défaut + stockage local + import/export)
├── script.js         (navigation, affichage dynamique, formulaire client)
├── reservations.js   (calendrier + liste des réservations)
├── parametres.js     (informations + éditeur de recettes + sauvegarde)
├── README.md
└── assets/
    ├── favicon.svg
    ├── hero.svg
    ├── about.svg
    ├── menu-hero.svg
    ├── reservation-hero.svg
    └── dish-*.svg
```
