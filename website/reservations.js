/* ===========================
   Page Réservations : calendrier + liste + ajout/export
   =========================== */
(function () {
  'use strict';

  var Data = window.RestaurantData;
  var html = Data.escapeHtml;
  var list = Data.loadReservations();
  var viewDate = new Date();
  var selectedDate = '';
  var statusFilter = '';
  var searchTerm = '';

  var MONTH_FORMAT = new Intl.DateTimeFormat('fr-FR', { month: 'long', year: 'numeric' });

  document.addEventListener('DOMContentLoaded', function () {
    document.getElementById('r-date').value = Data.todayIso();
    setupControls();
    setupForm();
    renderAll();
  });

  function persist() {
    try {
      Data.saveReservations(list);
      return true;
    } catch (err) {
      window.alert('Impossible d’enregistrer : ' + err.message);
      return false;
    }
  }

  function renderAll() {
    renderCalendar();
    renderList();
  }

  /* ---------- Contrôles ---------- */
  function setupControls() {
    document.getElementById('cal-prev').addEventListener('click', function () {
      viewDate = new Date(viewDate.getFullYear(), viewDate.getMonth() - 1, 1);
      renderCalendar();
    });
    document.getElementById('cal-next').addEventListener('click', function () {
      viewDate = new Date(viewDate.getFullYear(), viewDate.getMonth() + 1, 1);
      renderCalendar();
    });
    document.getElementById('cal-today').addEventListener('click', function () {
      viewDate = new Date();
      selectedDate = '';
      renderAll();
    });

    document.getElementById('filter-status').addEventListener('change', function (e) {
      statusFilter = e.target.value;
      renderList();
    });
    document.getElementById('filter-search').addEventListener('input', function (e) {
      searchTerm = e.target.value.trim().toLowerCase();
      renderList();
    });
    document.getElementById('btn-clear-filters').addEventListener('click', function () {
      selectedDate = '';
      statusFilter = '';
      searchTerm = '';
      document.getElementById('filter-status').value = '';
      document.getElementById('filter-search').value = '';
      renderAll();
    });

    var editor = document.getElementById('res-editor');
    document.getElementById('btn-add-res').addEventListener('click', function () {
      editor.hidden = false;
      editor.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
      document.getElementById('r-name').focus();
    });
    document.getElementById('btn-close-res-editor').addEventListener('click', function () { editor.hidden = true; });
    document.getElementById('btn-cancel-res-editor').addEventListener('click', function () { editor.hidden = true; });

    document.getElementById('btn-export-csv').addEventListener('click', exportCsv);
    document.getElementById('btn-demo').addEventListener('click', loadDemoData);
    document.getElementById('btn-clear-all').addEventListener('click', function () {
      if (!list.length) return;
      if (!window.confirm('Supprimer toutes les réservations enregistrées dans ce navigateur ?')) return;
      list = [];
      persist();
      renderAll();
    });
  }

  /* ---------- Ajout manuel ---------- */
  function setupForm() {
    document.getElementById('res-form').addEventListener('submit', function (e) {
      e.preventDefault();
      var guests = parseInt(document.getElementById('r-guests').value, 10);
      if (isNaN(guests) || guests < 1) return;

      var item = {
        id: Data.uid(),
        name: document.getElementById('r-name').value.trim(),
        phone: document.getElementById('r-phone').value.trim(),
        email: document.getElementById('r-email').value.trim(),
        guests: guests,
        date: document.getElementById('r-date').value,
        time: document.getElementById('r-time').value,
        message: document.getElementById('r-message').value.trim(),
        status: document.getElementById('r-status').value,
        createdAt: new Date().toISOString()
      };

      list.push(item);
      if (!persist()) { list.pop(); return; }

      var parts = item.date.split('-');
      viewDate = new Date(Number(parts[0]), Number(parts[1]) - 1, 1);
      selectedDate = item.date;
      e.target.reset();
      document.getElementById('r-date').value = Data.todayIso();
      document.getElementById('r-guests').value = 2;
      document.getElementById('r-time').value = '20:00';
      document.getElementById('res-editor').hidden = true;
      renderAll();
    });
  }

  /* ---------- Calendrier ---------- */
  function countByDate() {
    var counts = {};
    list.forEach(function (r) {
      if (!r.date || r.status === 'Annulée') return;
      counts[r.date] = (counts[r.date] || 0) + 1;
    });
    return counts;
  }

  function iso(y, m, d) {
    return y + '-' + String(m + 1).padStart(2, '0') + '-' + String(d).padStart(2, '0');
  }

  function renderCalendar() {
    var year = viewDate.getFullYear();
    var month = viewDate.getMonth();
    document.getElementById('cal-month-label').textContent = MONTH_FORMAT.format(viewDate);

    var firstDay = new Date(year, month, 1).getDay();
    var offset = (firstDay + 6) % 7; // lundi = 0
    var daysInMonth = new Date(year, month + 1, 0).getDate();
    var totalCells = Math.ceil((offset + daysInMonth) / 7) * 7;
    var counts = countByDate();
    var today = Data.todayIso();
    var cells = '';

    for (var i = 0; i < totalCells; i++) {
      var day = i - offset + 1;
      if (day < 1 || day > daysInMonth) {
        cells += '<div class="cal-cell empty" aria-hidden="true"></div>';
        continue;
      }
      var dateIso = iso(year, month, day);
      var count = counts[dateIso] || 0;
      var classes = ['cal-cell'];
      if (dateIso === today) classes.push('today');
      if (dateIso === selectedDate) classes.push('selected');
      if (count) classes.push('has-res');

      cells += '<button type="button" class="' + classes.join(' ') + '" data-date="' + dateIso + '" ' +
        'aria-label="' + day + ' ' + MONTH_FORMAT.format(viewDate) + (count ? ', ' + count + ' réservation' + (count > 1 ? 's' : '') : '') + '">' +
        '<span class="cal-day">' + day + '</span>' +
        (count ? '<span class="cal-count">' + count + '</span>' : '') +
      '</button>';
    }

    var grid = document.getElementById('calendar-grid');
    grid.innerHTML = cells;
    grid.querySelectorAll('[data-date]').forEach(function (btn) {
      btn.addEventListener('click', function () {
        var d = btn.getAttribute('data-date');
        selectedDate = (selectedDate === d) ? '' : d;
        renderAll();
      });
    });
  }

  /* ---------- Liste ---------- */
  function statusClass(status) {
    if (status === 'Confirmée') return 'status-confirmed';
    if (status === 'Annulée') return 'status-cancelled';
    return 'status-pending';
  }

  function renderList() {
    var filtered = list.filter(function (r) {
      if (selectedDate && r.date !== selectedDate) return false;
      if (statusFilter && r.status !== statusFilter) return false;
      if (searchTerm) {
        var hay = (r.name + ' ' + r.phone + ' ' + r.email + ' ' + (r.message || '')).toLowerCase();
        if (hay.indexOf(searchTerm) === -1) return false;
      }
      return true;
    }).sort(function (a, b) {
      return (String(a.date) + String(a.time)).localeCompare(String(b.date) + String(b.time));
    });

    document.getElementById('res-total').textContent = filtered.length;

    var dateFilterEl = document.getElementById('active-date-filter');
    if (selectedDate) {
      dateFilterEl.hidden = false;
      dateFilterEl.innerHTML = 'Filtre du jour : <strong>' + html(Data.formatDateFr(selectedDate)) + '</strong> ' +
        '<button type="button" id="btn-remove-date" class="link-btn">✕</button>';
      document.getElementById('btn-remove-date').addEventListener('click', function () {
        selectedDate = '';
        renderAll();
      });
    } else {
      dateFilterEl.hidden = true;
      dateFilterEl.innerHTML = '';
    }

    var tbody = document.getElementById('res-table-body');
    tbody.innerHTML = filtered.map(function (r) {
      return '<tr data-id="' + html(r.id) + '">' +
        '<td class="cell-date"><strong>' + html(Data.formatDateFr(r.date)) + '</strong><span>' + html(r.time || '') + '</span></td>' +
        '<td class="cell-client"><strong>' + html(r.name) + '</strong>' +
          '<span>' + html(r.phone) + '</span>' +
          '<span><a href="mailto:' + html(r.email) + '">' + html(r.email) + '</a></span>' +
          (r.message ? '<em>' + html(r.message) + '</em>' : '') +
        '</td>' +
        '<td class="cell-guests">' + html(r.guests) + '</td>' +
        '<td><select class="status-select ' + statusClass(r.status) + '" data-status="' + html(r.id) + '" aria-label="Statut de ' + html(r.name) + '">' +
          ['En attente', 'Confirmée', 'Annulée'].map(function (s) {
            return '<option value="' + s + '"' + (r.status === s ? ' selected' : '') + '>' + s + '</option>';
          }).join('') +
        '</select></td>' +
        '<td><button type="button" class="btn-icon delete-res" data-delete="' + html(r.id) + '" aria-label="Supprimer la réservation de ' + html(r.name) + '">&times;</button></td>' +
      '</tr>';
    }).join('');

    document.getElementById('res-empty').hidden = filtered.length > 0;

    tbody.querySelectorAll('[data-status]').forEach(function (sel) {
      sel.addEventListener('change', function () {
        var item = list.find(function (r) { return r.id === sel.getAttribute('data-status'); });
        if (!item) return;
        item.status = sel.value;
        persist();
        renderAll();
      });
    });

    tbody.querySelectorAll('[data-delete]').forEach(function (btn) {
      btn.addEventListener('click', function () {
        var id = btn.getAttribute('data-delete');
        var item = list.find(function (r) { return r.id === id; });
        if (!item || !window.confirm('Supprimer la réservation de « ' + item.name + ' » ?')) return;
        list = list.filter(function (r) { return r.id !== id; });
        persist();
        renderAll();
      });
    });
  }

  /* ---------- Export CSV ---------- */
  function csvField(value) {
    return '"' + String(value == null ? '' : value).replace(/"/g, '""') + '"';
  }

  function exportCsv() {
    var header = ['Date', 'Heure', 'Nom', 'Téléphone', 'E-mail', 'Personnes', 'Statut', 'Message'];
    var rows = list.slice().sort(function (a, b) {
      return (String(a.date) + String(a.time)).localeCompare(String(b.date) + String(b.time));
    }).map(function (r) {
      return [Data.formatDateFr(r.date), r.time, r.name, r.phone, r.email, r.guests, r.status, r.message || '']
        .map(csvField).join(';');
    });
    var content = '\uFEFF' + header.map(csvField).join(';') + '\r\n' + rows.join('\r\n');
    var blob = new Blob([content], { type: 'text/csv;charset=utf-8' });
    var url = URL.createObjectURL(blob);
    var a = document.createElement('a');
    a.href = url;
    a.download = 'reservations-' + Data.todayIso() + '.csv';
    document.body.appendChild(a);
    a.click();
    a.remove();
    setTimeout(function () { URL.revokeObjectURL(url); }, 1000);
  }

  /* ---------- Données d'exemple ---------- */
  function loadDemoData() {
    if (list.length && !window.confirm('Ajouter des réservations d’exemple à la liste actuelle ?')) return;
    var base = new Date();
    function dayOffset(n) {
      var d = new Date(base.getFullYear(), base.getMonth(), base.getDate() + n);
      return d.getFullYear() + '-' + String(d.getMonth() + 1).padStart(2, '0') + '-' + String(d.getDate()).padStart(2, '0');
    }
    var samples = [
      { name: 'Marie Dupont', phone: '06 12 34 56 78', email: 'marie.dupont@exemple.fr', guests: 4, date: dayOffset(0), time: '20:00', message: 'Anniversaire', status: 'Confirmée' },
      { name: 'Karim Benali', phone: '06 98 76 54 32', email: 'karim.benali@exemple.fr', guests: 2, date: dayOffset(0), time: '12:30', message: '', status: 'En attente' },
      { name: 'Sophie Laurent', phone: '07 55 44 33 22', email: 'sophie.laurent@exemple.fr', guests: 6, date: dayOffset(2), time: '19:30', message: 'Table près de la fenêtre', status: 'Confirmée' },
      { name: 'Thomas Moreau', phone: '06 11 22 33 44', email: 'thomas.moreau@exemple.fr', guests: 3, date: dayOffset(4), time: '13:00', message: 'Allergie aux fruits à coque', status: 'En attente' },
      { name: 'Léa Bernard', phone: '06 77 88 99 00', email: 'lea.bernard@exemple.fr', guests: 8, date: dayOffset(7), time: '20:30', message: 'Dîner entre amis', status: 'Confirmée' }
    ];
    samples.forEach(function (s) {
      s.id = Data.uid();
      s.createdAt = new Date().toISOString();
      list.push(s);
    });
    if (!persist()) { list = list.slice(0, list.length - samples.length); return; }
    viewDate = new Date();
    selectedDate = '';
    renderAll();
  }
})();
