/* ===========================
   Diva's Girl's Restaurant
   Interactions communes (JavaScript)
   =========================== */
(function () {
  'use strict';

  var Data = window.RestaurantData;

  document.addEventListener('DOMContentLoaded', function () {
    var config = Data.loadConfig();

    // Année courante dans le pied de page
    var yearEl = document.getElementById('current-year');
    if (yearEl) yearEl.textContent = new Date().getFullYear();

    applyRestaurantInfo(config);
    setupNav();
    renderFeaturedDishes(config);
    renderMenuPage(config);
    setupReservationForm(config);
  });

  // API publique pour rafraîchir les infos après modification dans Paramètres
  window.RestaurantUI = {
    refreshInfo: function () {
      applyRestaurantInfo(Data.loadConfig());
    }
  };

  /* ---------- Applique les informations du restaurant ---------- */
  function applyRestaurantInfo(config) {
    var info = config.info;
    var values = {
      brandMark: info.brandMark,
      brandSub: info.brandSub,
      fullName: info.fullName,
      address: info.address,
      phone: info.phone,
      phoneHref: info.phoneHref || info.phone.replace(/\s+/g, ''),
      email: info.email,
      groupNote: info.groupNote,
      'hours.weekdays': info.hours.weekdays,
      'hours.saturday': info.hours.saturday,
      'hours.sunday': info.hours.sunday
    };

    document.querySelectorAll('[data-info]').forEach(function (el) {
      var key = el.getAttribute('data-info');
      if (!(key in values)) return;
      var value = values[key] || '';
      if (el.tagName === 'A' && (key === 'phoneHref' || key === 'email')) {
        el.setAttribute('href', (key === 'phoneHref' ? 'tel:' : 'mailto:') + value);
        el.textContent = key === 'phoneHref' ? info.phone : value;
      } else {
        el.textContent = value;
      }
    });

    // Liens tel:/mailto: sans data-info (ex. boutons d'appel)
    document.querySelectorAll('a[href^="tel:"]').forEach(function (a) {
      if (a.hasAttribute('data-info')) return;
      a.setAttribute('href', 'tel:' + values.phoneHref);
      a.textContent = info.phone;
    });
    document.querySelectorAll('a[href^="mailto:"]').forEach(function (a) {
      if (a.hasAttribute('data-info')) return;
      a.setAttribute('href', 'mailto:' + info.email);
      a.textContent = info.email;
    });

    document.querySelectorAll('[data-page-title]').forEach(function (el) {
      document.title = info.fullName + ' | ' + el.getAttribute('data-page-title');
    });
  }

  /* ---------- Menu mobile ---------- */
  function setupNav() {
    var navToggle = document.querySelector('.nav-toggle');
    var mainNav = document.getElementById('main-nav');
    if (!navToggle || !mainNav) return;

    function closeNav() {
      mainNav.classList.remove('open');
      navToggle.classList.remove('open');
      navToggle.setAttribute('aria-expanded', 'false');
      navToggle.setAttribute('aria-label', 'Ouvrir le menu');
    }

    navToggle.addEventListener('click', function () {
      var isOpen = mainNav.classList.toggle('open');
      navToggle.classList.toggle('open', isOpen);
      navToggle.setAttribute('aria-expanded', String(isOpen));
      navToggle.setAttribute('aria-label', isOpen ? 'Fermer le menu' : 'Ouvrir le menu');
    });

    mainNav.querySelectorAll('a').forEach(function (link) {
      link.addEventListener('click', closeNav);
    });
  }

  /* ---------- Aperçu des plats sur l'accueil ---------- */
  function renderFeaturedDishes(config) {
    var container = document.getElementById('featured-dishes');
    if (!container) return;

    var featured = config.menu.filter(function (item) { return item.featured; }).slice(0, 3);
    if (featured.length < 3) {
      config.menu.forEach(function (item) {
        if (featured.length < 3 && featured.indexOf(item) === -1) featured.push(item);
      });
    }

    if (!featured.length) {
      container.innerHTML = '<p class="empty-state">Aucun plat pour le moment. Ajoutez des recettes dans <a href="parametres.html">Paramètres</a>.</p>';
      return;
    }

    container.innerHTML = featured.map(function (item) {
      return '<article class="dish-card">' +
        '<div class="dish-image" style="background-image: url(\'' + Data.escapeHtml(item.image || Data.categoryImage(item.category)) + '\')" role="img" aria-label="' + Data.escapeHtml(item.name) + '"></div>' +
        '<div class="dish-body">' +
          '<div class="dish-top">' +
            '<h3>' + Data.escapeHtml(item.name) + '</h3>' +
            '<span class="dish-price">' + Data.escapeHtml(Data.formatPrice(item.price)) + '</span>' +
          '</div>' +
          '<p>' + Data.escapeHtml(item.description || '') + '</p>' +
        '</div>' +
      '</article>';
    }).join('');
  }

  /* ---------- Carte complète ---------- */
  function escapeAttr(str) {
    return Data.escapeHtml(str).replace(/'/g, '&#39;');
  }

  function renderMenuPage(config) {
    var container = document.getElementById('menu-layout');
    if (!container) return;

    var subtitles = {
      'Entrées': 'Pour commencer',
      'Plats': 'Les incontournables',
      'Desserts': 'La touche sucrée',
      'Boissons': 'Pour accompagner'
    };

    var categories = Data.CATEGORIES.slice();
    config.menu.forEach(function (item) {
      if (categories.indexOf(item.category) === -1) categories.push(item.category);
    });

    var html = categories.map(function (category) {
      var items = config.menu.filter(function (item) { return item.category === category; });
      if (!items.length) return '';
      return '<div class="menu-category">' +
        '<div class="menu-category-header">' +
          '<p class="eyebrow">' + Data.escapeHtml(subtitles[category] || 'À la carte') + '</p>' +
          '<h2>' + Data.escapeHtml(category) + '</h2>' +
        '</div>' +
        '<ul class="menu-list">' +
          items.map(function (item) {
            return '<li class="menu-item">' +
              '<div class="menu-item-main">' +
                '<div class="menu-item-top">' +
                  '<h3 class="menu-item-name">' + Data.escapeHtml(item.name) + '</h3>' +
                  '<span class="menu-item-line" aria-hidden="true"></span>' +
                  '<span class="menu-item-price">' + Data.escapeHtml(Data.formatPrice(item.price)) + '</span>' +
                '</div>' +
                '<p class="menu-item-desc">' + Data.escapeHtml(item.description || '') + '</p>' +
              '</div>' +
            '</li>';
          }).join('') +
        '</ul>' +
      '</div>';
    }).join('');

    container.innerHTML = html || '<p class="empty-state">La carte est vide. Ajoutez votre première recette dans <a href="parametres.html">Paramètres</a>.</p>';
  }

  /* ---------- Formulaire de réservation ---------- */
  function setupReservationForm(config) {
    var form = document.getElementById('reservation-form');
    if (!form) return;

    var dateInput = document.getElementById('date');
    var feedback = document.getElementById('form-feedback');

    if (dateInput) {
      dateInput.min = Data.todayIso();
    }

    function setError(id, message) {
      var errorEl = document.getElementById('error-' + id);
      var inputEl = document.getElementById(id);
      if (errorEl) errorEl.textContent = message || '';
      if (inputEl) inputEl.classList.toggle('input-error', Boolean(message));
    }

    function validateField(id) {
      var input = document.getElementById(id);
      if (!input) return true;
      var value = input.value.trim();
      var message = '';

      switch (id) {
        case 'name':
          if (!value) message = 'Veuillez indiquer votre nom.';
          else if (value.length < 2) message = 'Le nom doit contenir au moins 2 caractères.';
          break;
        case 'phone':
          if (!value) message = 'Veuillez indiquer votre numéro de téléphone.';
          else if (!/^[+\d\s().-]{8,20}$/.test(value)) message = 'Numéro de téléphone invalide.';
          break;
        case 'email':
          if (!value) message = 'Veuillez indiquer votre adresse e-mail.';
          else if (!/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(value)) message = 'Adresse e-mail invalide.';
          break;
        case 'guests':
          if (!value) message = 'Veuillez choisir le nombre de personnes.';
          break;
        case 'date':
          if (!value) message = 'Veuillez choisir une date.';
          else if (dateInput.min && value < dateInput.min) message = 'La date ne peut pas être dans le passé.';
          break;
        case 'time':
          if (!value) message = 'Veuillez choisir une heure.';
          break;
      }

      setError(id, message);
      return !message;
    }

    var requiredIds = ['name', 'phone', 'email', 'guests', 'date', 'time'];

    requiredIds.forEach(function (id) {
      var input = document.getElementById(id);
      if (!input) return;
      input.addEventListener('blur', function () { validateField(id); });
      input.addEventListener('input', function () {
        if (input.classList.contains('input-error')) validateField(id);
      });
      input.addEventListener('change', function () {
        if (input.classList.contains('input-error')) validateField(id);
      });
    });

    form.addEventListener('submit', function (event) {
      event.preventDefault();

      var firstInvalid = null;
      var isValid = true;
      requiredIds.forEach(function (id) {
        if (!validateField(id)) {
          isValid = false;
          if (!firstInvalid) firstInvalid = document.getElementById(id);
        }
      });

      if (!isValid) {
        feedback.className = 'form-feedback error';
        feedback.textContent = 'Veuillez corriger les champs signalés avant de continuer.';
        if (firstInvalid) firstInvalid.focus();
        return;
      }

      var reservation = {
        id: Data.uid(),
        name: document.getElementById('name').value.trim(),
        phone: document.getElementById('phone').value.trim(),
        email: document.getElementById('email').value.trim(),
        guests: document.getElementById('guests').value,
        date: document.getElementById('date').value,
        time: document.getElementById('time').value,
        message: document.getElementById('message').value.trim(),
        status: 'En attente',
        createdAt: new Date().toISOString()
      };

      try {
        var list = Data.loadReservations();
        list.push(reservation);
        Data.saveReservations(list);
      } catch (e) {
        feedback.className = 'form-feedback error';
        feedback.textContent = 'Impossible d’enregistrer la réservation dans ce navigateur (stockage plein ou désactivé).';
        return;
      }

      var recap =
        'Nom : ' + reservation.name + '\n' +
        'Téléphone : ' + reservation.phone + '\n' +
        'E-mail : ' + reservation.email + '\n' +
        'Personnes : ' + reservation.guests + '\n' +
        'Date : ' + Data.formatDateFr(reservation.date) + ' à ' + reservation.time + '\n' +
        (reservation.message ? 'Message : ' + reservation.message : '');

      var subject = encodeURIComponent('Demande de réservation - ' + reservation.name + ' (' + Data.formatDateFr(reservation.date) + ')');
      var body = encodeURIComponent('Bonjour,\n\nJe souhaite réserver une table au ' + config.info.fullName + ' :\n\n' + recap + '\n\nMerci.');
      var mailto = 'mailto:' + config.info.email + '?subject=' + subject + '&body=' + body;

      feedback.innerHTML =
        '<strong>Merci ' + Data.escapeHtml(reservation.name) + ' !</strong><br>' +
        'Votre demande pour le <strong>' + Data.escapeHtml(Data.formatDateFr(reservation.date)) + ' à ' +
        Data.escapeHtml(reservation.time) + '</strong> (' + Data.escapeHtml(reservation.guests) +
        ' personne' + (reservation.guests === '1' ? '' : 's') + ') a été enregistrée dans la liste des réservations.<br><br>' +
        '<a href="reservations.html" class="link-arrow">Voir le calendrier et la liste <span aria-hidden="true">&rarr;</span></a>' +
        '&nbsp;&nbsp;·&nbsp;&nbsp;' +
        '<a href="' + mailto + '" class="link-arrow">Envoyer aussi par e-mail <span aria-hidden="true">&rarr;</span></a>';
      feedback.className = 'form-feedback success';
      feedback.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
      form.reset();
      if (dateInput) dateInput.min = Data.todayIso();
    });
  }
})();
