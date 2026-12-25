/* ===========================
   Diva's Girl's Restaurant
   Interactions (JavaScript)
   =========================== */

document.addEventListener('DOMContentLoaded', function () {
  // Année courante dans le pied de page
  var yearEl = document.getElementById('current-year');
  if (yearEl) {
    yearEl.textContent = new Date().getFullYear();
  }

  // Menu mobile
  var navToggle = document.querySelector('.nav-toggle');
  var mainNav = document.getElementById('main-nav');

  if (navToggle && mainNav) {
    navToggle.addEventListener('click', function () {
      var isOpen = mainNav.classList.toggle('open');
      navToggle.classList.toggle('open', isOpen);
      navToggle.setAttribute('aria-expanded', String(isOpen));
      navToggle.setAttribute('aria-label', isOpen ? 'Fermer le menu' : 'Ouvrir le menu');
    });

    // Ferme le menu après un clic sur un lien
    mainNav.querySelectorAll('a').forEach(function (link) {
      link.addEventListener('click', function () {
        mainNav.classList.remove('open');
        navToggle.classList.remove('open');
        navToggle.setAttribute('aria-expanded', 'false');
        navToggle.setAttribute('aria-label', 'Ouvrir le menu');
      });
    });
  }

  // Formulaire de réservation
  var form = document.getElementById('reservation-form');
  if (!form) return;

  var dateInput = document.getElementById('date');
  var feedback = document.getElementById('form-feedback');

  // Date minimale = aujourd'hui
  if (dateInput) {
    var today = new Date();
    var yyyy = today.getFullYear();
    var mm = String(today.getMonth() + 1).padStart(2, '0');
    var dd = String(today.getDate()).padStart(2, '0');
    dateInput.min = yyyy + '-' + mm + '-' + dd;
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

  function formatDateFr(dateStr) {
    if (!dateStr) return '';
    var parts = dateStr.split('-');
    return parts[2] + '/' + parts[1] + '/' + parts[0];
  }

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

    var name = document.getElementById('name').value.trim();
    var phone = document.getElementById('phone').value.trim();
    var email = document.getElementById('email').value.trim();
    var guests = document.getElementById('guests').value;
    var date = formatDateFr(document.getElementById('date').value);
    var time = document.getElementById('time').value;
    var message = document.getElementById('message').value.trim();

    var recap =
      'Nom : ' + name + '\n' +
      'Téléphone : ' + phone + '\n' +
      'E-mail : ' + email + '\n' +
      'Personnes : ' + guests + '\n' +
      'Date : ' + date + ' à ' + time + '\n' +
      (message ? 'Message : ' + message : '');

    var subject = encodeURIComponent('Demande de réservation - ' + name + ' (' + date + ')');
    var body = encodeURIComponent('Bonjour,\n\nJe souhaite réserver une table au Diva\'s Girl\'s Restaurant :\n\n' + recap + '\n\nMerci.');
    var mailto = 'mailto:contact@divasgirls.fr?subject=' + subject + '&body=' + body;

    feedback.innerHTML =
      '<strong>Merci ' + escapeHtml(name) + ' !</strong><br>' +
      'Votre demande pour le <strong>' + escapeHtml(date) + ' à ' + escapeHtml(time) +
      '</strong> (' + escapeHtml(guests) + ' personne' + (guests === '1' ? '' : 's') +
      ') est bien remplie.<br><br>' +
      '<a href="' + mailto + '" class="link-arrow">Envoyer la demande par e-mail <span aria-hidden="true">&rarr;</span></a><br>' +
      '<small style="display:block;margin-top:10px;opacity:0.85">Ce site est statique : les demandes ne sont pas enregistrées automatiquement. Cliquez sur le lien ci-dessus ou appelez-nous au +33 1 23 45 67 89 pour confirmer.</small>';
    feedback.className = 'form-feedback success';
    feedback.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
  });

  function escapeHtml(str) {
    return String(str)
      .replace(/&/g, '&amp;')
      .replace(/</g, '&lt;')
      .replace(/>/g, '&gt;')
      .replace(/"/g, '&quot;')
      .replace(/'/g, '&#39;');
  }
});
