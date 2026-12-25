/* ===========================
   Page Paramètres : informations + carte/recettes + sauvegarde
   =========================== */
(function () {
  'use strict';

  var Data = window.RestaurantData;
  var html = Data.escapeHtml;
  var config = Data.loadConfig();
  var editingId = null;
  var selectedImage = '';

  document.addEventListener('DOMContentLoaded', function () {
    setupTabs();
    fillInfoForm();
    setupInfoForm();
    setupCategorySelects();
    setupRecipeEditor();
    setupBackup();
    renderRecipeList();
  });

  /* ---------- Onglets ---------- */
  function setupTabs() {
    var buttons = document.querySelectorAll('.tab-btn');
    buttons.forEach(function (btn) {
      btn.addEventListener('click', function () {
        buttons.forEach(function (b) {
          b.classList.remove('active');
          b.setAttribute('aria-selected', 'false');
        });
        document.querySelectorAll('.tab-panel').forEach(function (p) { p.classList.remove('active'); });
        btn.classList.add('active');
        btn.setAttribute('aria-selected', 'true');
        var panel = document.getElementById(btn.getAttribute('data-tab'));
        if (panel) panel.classList.add('active');
      });
    });
  }

  /* ---------- Informations du restaurant ---------- */
  function fillInfoForm() {
    var info = config.info;
    var map = {
      'cfg-brandMark': info.brandMark,
      'cfg-brandSub': info.brandSub,
      'cfg-fullName': info.fullName,
      'cfg-phone': info.phone,
      'cfg-email': info.email,
      'cfg-address': info.address,
      'cfg-weekdays': info.hours.weekdays,
      'cfg-saturday': info.hours.saturday,
      'cfg-sunday': info.hours.sunday,
      'cfg-groupNote': info.groupNote
    };
    Object.keys(map).forEach(function (id) {
      var el = document.getElementById(id);
      if (el) el.value = map[id] || '';
    });
  }

  function setupInfoForm() {
    var form = document.getElementById('info-form');
    var feedback = document.getElementById('info-feedback');

    form.addEventListener('submit', function (e) {
      e.preventDefault();
      var phone = document.getElementById('cfg-phone').value.trim();
      config.info = {
        brandMark: document.getElementById('cfg-brandMark').value.trim(),
        brandSub: document.getElementById('cfg-brandSub').value.trim(),
        fullName: document.getElementById('cfg-fullName').value.trim(),
        phone: phone,
        phoneHref: phone.replace(/[^\d+]/g, ''),
        email: document.getElementById('cfg-email').value.trim(),
        address: document.getElementById('cfg-address').value.trim(),
        hours: {
          weekdays: document.getElementById('cfg-weekdays').value.trim(),
          saturday: document.getElementById('cfg-saturday').value.trim(),
          sunday: document.getElementById('cfg-sunday').value.trim()
        },
        groupNote: document.getElementById('cfg-groupNote').value.trim()
      };

      try {
        Data.saveConfig(config);
        window.RestaurantUI.refreshInfo();
        feedback.className = 'inline-feedback success';
        feedback.textContent = 'Informations enregistrées et appliquées à toutes les pages.';
      } catch (err) {
        feedback.className = 'inline-feedback error';
        feedback.textContent = 'Enregistrement impossible : ' + err.message;
      }
    });
  }

  /* ---------- Catégories ---------- */
  function setupCategorySelects() {
    var options = Data.CATEGORIES.map(function (c) {
      return '<option value="' + html(c) + '">' + html(c) + '</option>';
    }).join('');

    var recCat = document.getElementById('rec-category');
    var filterCat = document.getElementById('filter-category');
    recCat.innerHTML = options;
    filterCat.innerHTML += options;
  }

  /* ---------- Liste des recettes ---------- */
  function renderRecipeList() {
    var container = document.getElementById('recipe-list');
    var filter = document.getElementById('filter-category').value;
    var list = config.menu.filter(function (item) {
      return !filter || item.category === filter;
    });
    document.getElementById('recipe-count').textContent = list.length + ' recette' + (list.length > 1 ? 's' : '');

    if (!list.length) {
      container.innerHTML = '<p class="empty-state">Aucune recette dans cette catégorie. Cliquez sur « Ajouter une recette ».</p>';
      return;
    }

    container.innerHTML = '<div class="recipe-grid">' + list.map(function (item) {
      return '<article class="recipe-card">' +
        '<div class="recipe-thumb" style="background-image: url(\'' + html(item.image || Data.categoryImage(item.category)) + '\')"></div>' +
        '<div class="recipe-card-body">' +
          '<div class="recipe-card-meta">' +
            '<span class="recipe-cat">' + html(item.category) + '</span>' +
            '<span class="recipe-price">' + html(Data.formatPrice(item.price)) + '</span>' +
          '</div>' +
          '<h3>' + html(item.name) + (item.featured ? ' <span class="badge-featured">Accueil</span>' : '') + '</h3>' +
          '<p>' + html(item.description || '') + '</p>' +
          '<div class="recipe-card-actions">' +
            '<button type="button" class="btn btn-small btn-outline-dark" data-edit="' + html(item.id) + '">Modifier</button>' +
            '<button type="button" class="btn btn-small btn-danger" data-delete="' + html(item.id) + '">Supprimer</button>' +
          '</div>' +
        '</div>' +
      '</article>';
    }).join('') + '</div>';

    container.querySelectorAll('[data-edit]').forEach(function (btn) {
      btn.addEventListener('click', function () { openEditor(btn.getAttribute('data-edit')); });
    });
    container.querySelectorAll('[data-delete]').forEach(function (btn) {
      btn.addEventListener('click', function () { deleteRecipe(btn.getAttribute('data-delete')); });
    });
  }

  function deleteRecipe(id) {
    var item = config.menu.find(function (r) { return r.id === id; });
    if (!item) return;
    if (!window.confirm('Supprimer la recette « ' + item.name + ' » de la carte ?')) return;
    config.menu = config.menu.filter(function (r) { return r.id !== id; });
    persistMenu();
    renderRecipeList();
    if (editingId === id) closeEditor();
  }

  function persistMenu() {
    try {
      Data.saveConfig(config);
      setRecipeFeedback('Carte mise à jour.', 'success');
    } catch (err) {
      setRecipeFeedback('Enregistrement impossible : ' + err.message + ' (essayez des images plus petites).', 'error');
    }
  }

  function setRecipeFeedback(text, type) {
    var el = document.getElementById('recipe-feedback');
    el.className = 'inline-feedback ' + (type || '');
    el.textContent = text || '';
  }

  /* ---------- Éditeur de recette ---------- */
  function setupRecipeEditor() {
    var editor = document.getElementById('recipe-editor');
    var form = document.getElementById('recipe-form');
    var fileInput = document.getElementById('rec-image-file');
    var urlInput = document.getElementById('rec-image-url');
    var preview = document.getElementById('rec-image-preview');
    var catSelect = document.getElementById('rec-category');

    document.getElementById('btn-new-recipe').addEventListener('click', function () { openEditor(null); });
    document.getElementById('btn-close-editor').addEventListener('click', closeEditor);
    document.getElementById('btn-cancel-editor').addEventListener('click', closeEditor);
    document.getElementById('filter-category').addEventListener('change', renderRecipeList);

    catSelect.addEventListener('change', function () {
      // Met à jour l'image par défaut si aucune photo personnalisée n'a été choisie
      var defaults = Data.CATEGORY_IMAGES;
      var current = preview.getAttribute('data-src') || '';
      if (Object.keys(defaults).some(function (k) { return defaults[k] === current; })) {
        setImage(Data.categoryImage(catSelect.value));
      }
    });

    urlInput.addEventListener('input', function () {
      setImage(urlInput.value.trim() || Data.categoryImage(catSelect.value));
    });

    fileInput.addEventListener('change', function () {
      var file = fileInput.files && fileInput.files[0];
      if (!file) return;
      Data.compressImage(file).then(function (dataUrl) {
        setImage(dataUrl);
        setRecipeFeedback('Photo prête (' + Math.round(dataUrl.length / 1024) + ' Ko).', 'success');
      }).catch(function (err) {
        setRecipeFeedback(err.message, 'error');
      });
    });

    document.getElementById('btn-default-image').addEventListener('click', function () {
      setImage(Data.categoryImage(catSelect.value));
      setRecipeFeedback('Image par défaut de la catégorie appliquée.', '');
    });

    form.addEventListener('submit', function (e) {
      e.preventDefault();
      var price = parseFloat(document.getElementById('rec-price').value);
      if (isNaN(price) || price < 0) {
        setRecipeFeedback('Veuillez saisir un prix valide.', 'error');
        return;
      }

      var recipe = {
        id: editingId || Data.uid(),
        category: catSelect.value,
        name: document.getElementById('rec-name').value.trim(),
        description: document.getElementById('rec-description').value.trim(),
        price: price,
        image: selectedImage || Data.categoryImage(catSelect.value),
        featured: document.getElementById('rec-featured').checked
      };

      if (editingId) {
        var idx = config.menu.findIndex(function (r) { return r.id === editingId; });
        if (idx !== -1) config.menu[idx] = recipe;
      } else {
        config.menu.push(recipe);
      }

      try {
        Data.saveConfig(config);
        renderRecipeList();
        closeEditor();
      } catch (err) {
        setRecipeFeedback('Enregistrement impossible : ' + err.message + ' (essayez une image plus petite).', 'error');
      }
    });

    function setImage(src) {
      selectedImage = src;
      preview.setAttribute('data-src', src);
      preview.style.backgroundImage = 'url("' + (src || Data.categoryImage(catSelect.value)) + '")';
      urlInput.value = (src && src.indexOf('data:') === 0) ? '' : src;
    }

    editor._setImage = setImage;
  }

  function setImage(src) {
    document.getElementById('recipe-editor')._setImage(src);
  }

  function openEditor(id) {
    var editor = document.getElementById('recipe-editor');
    var item = id ? config.menu.find(function (r) { return r.id === id; }) : null;
    editingId = item ? item.id : null;

    document.getElementById('editor-title').textContent = item ? 'Modifier la recette' : 'Nouvelle recette';
    document.getElementById('rec-category').value = item ? item.category : Data.CATEGORIES[0];
    document.getElementById('rec-name').value = item ? item.name : '';
    document.getElementById('rec-price').value = item ? item.price : '';
    document.getElementById('rec-description').value = item ? item.description : '';
    document.getElementById('rec-featured').checked = item ? Boolean(item.featured) : false;
    document.getElementById('rec-image-file').value = '';
    setImage(item ? item.image : Data.categoryImage(Data.CATEGORIES[0]));
    setRecipeFeedback('', '');

    editor.hidden = false;
    editor.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
    document.getElementById('rec-name').focus();
  }

  function closeEditor() {
    document.getElementById('recipe-editor').hidden = true;
    editingId = null;
  }

  /* ---------- Sauvegarde ---------- */
  function setupBackup() {
    var feedback = document.getElementById('backup-feedback');

    document.getElementById('btn-export').addEventListener('click', function () {
      var blob = new Blob([Data.exportData()], { type: 'application/json;charset=utf-8' });
      var url = URL.createObjectURL(blob);
      var a = document.createElement('a');
      a.href = url;
      a.download = 'divas-donnees-' + Data.todayIso() + '.json';
      document.body.appendChild(a);
      a.click();
      a.remove();
      setTimeout(function () { URL.revokeObjectURL(url); }, 1000);
      feedback.className = 'inline-feedback success';
      feedback.textContent = 'Fichier de sauvegarde téléchargé.';
    });

    document.getElementById('btn-import').addEventListener('click', function () {
      var input = document.getElementById('input-import');
      var file = input.files && input.files[0];
      if (!file) {
        feedback.className = 'inline-feedback error';
        feedback.textContent = 'Choisissez d’abord un fichier JSON.';
        return;
      }
      var reader = new FileReader();
      reader.onload = function () {
        try {
          Data.importData(reader.result);
          config = Data.loadConfig();
          fillInfoForm();
          renderRecipeList();
          window.RestaurantUI.refreshInfo();
          feedback.className = 'inline-feedback success';
          feedback.textContent = 'Données importées avec succès.';
        } catch (err) {
          feedback.className = 'inline-feedback error';
          feedback.textContent = 'Import impossible : ' + err.message;
        }
      };
      reader.readAsText(file);
    });

    document.getElementById('btn-reset-config').addEventListener('click', function () {
      if (!window.confirm('Réinitialiser les informations et la carte d’origine ? Les réservations seront conservées.')) return;
      config = Data.resetConfig();
      fillInfoForm();
      renderRecipeList();
      window.RestaurantUI.refreshInfo();
      feedback.className = 'inline-feedback success';
      feedback.textContent = 'Informations et carte réinitialisées.';
    });
  }
})();
