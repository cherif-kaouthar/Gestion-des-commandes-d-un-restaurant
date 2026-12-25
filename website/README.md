# Diva's Girl's Restaurant — Site web

Site statique en **HTML / CSS / JavaScript** (français), thème beige / vert / bordeaux.

## Ouvrir le site
Double-cliquez sur `index.html` dans votre navigateur. Aucune installation ni connexion Internet n'est nécessaire : toutes les illustrations sont locales (`assets/`).

## Pages
- `index.html` — Accueil (présentation, spécialités, appel à la réservation)
- `menu.html` — Carte complète (entrées, plats, desserts, boissons)
- `reservation.html` — Formulaire de réservation + coordonnées et horaires

## Personnaliser
- **Nom, adresse, téléphone, e-mail, horaires** : présents dans le pied de page de chaque page, et dans la colonne « Nos coordonnées » de `reservation.html`.
- **Plats et prix** : section `.menu-list` de `menu.html` et aperçu dans `index.html`.
- **Couleurs** : variables en haut de `styles.css` (`--beige`, `--green`, `--burgundy`, etc.).
- **Photos** : remplacez les fichiers SVG dans `assets/` par vos propres photos si vous le souhaitez (puis ajustez les chemins dans `styles.css` et `index.html`).

## Important à propos des réservations
Le site étant **statique** (sans serveur ni base de données), le formulaire valide les champs et prépare un récapitulatif avec un lien `mailto:` permettant d'envoyer la demande par e-mail. Pour recevoir et stocker les réservations automatiquement, il faudra ajouter un backend (par ex. un service de formulaires, PHP, ou une application Java/Spring).

## Fichiers
```
website/
├── index.html
├── menu.html
├── reservation.html
├── styles.css
├── script.js
└── assets/
    ├── favicon.svg
    ├── hero.svg
    ├── about.svg
    ├── menu-hero.svg
    ├── reservation-hero.svg
    ├── dish-salad.svg
    ├── dish-chicken.svg
    └── dish-dessert.svg
```
