/* =========================================================
   Diva's Girl's Restaurant — Couche de données locale
   Stockage dans le navigateur (localStorage) + import/export
   ========================================================= */
(function (global) {
  'use strict';

  var CONFIG_KEY = 'divas_config_v1';
  var RES_KEY = 'divas_reservations_v1';

  var CATEGORIES = ['Entrées', 'Plats', 'Desserts', 'Boissons'];

  var CATEGORY_IMAGES = {
    'Entrées': 'assets/dish-salad.svg',
    'Plats': 'assets/dish-chicken.svg',
    'Desserts': 'assets/dish-dessert.svg',
    'Boissons': 'assets/dish-drink.svg'
  };

  var DEFAULT_CONFIG = {
    info: {
      brandMark: "Diva's",
      brandSub: "Girl's Restaurant",
      fullName: "Diva's Girl's Restaurant",
      address: '12 Rue de la Saveur, 75000 Paris',
      phone: '+33 1 23 45 67 89',
      phoneHref: '+33123456789',
      email: 'contact@divasgirls.fr',
      hours: {
        weekdays: '11h00 - 22h00',
        saturday: '12h00 - 23h00',
        sunday: '12h00 - 17h00'
      },
      groupNote: 'Pour les groupes de plus de 8 personnes, merci de nous appeler directement.'
    },
    menu: [
      {
        id: 'e1', category: 'Entrées', name: 'Salade Fraîcheur',
        description: "Mesclun croquant, tomates cerises, concombre, avocat et vinaigrette maison.",
        price: 9, image: 'assets/dish-salad.svg', featured: true
      },
      {
        id: 'e2', category: 'Entrées', name: 'Soupe du Jour',
        description: "Une recette du moment, douce et réconfortante, servie avec du pain grillé.",
        price: 8, image: 'assets/dish-salad.svg', featured: false
      },
      {
        id: 'e3', category: 'Entrées', name: 'Bruschetta Maison',
        description: "Pain doré, tomates fraîches, basilic, ail et un filet d'huile d'olive.",
        price: 10, image: 'assets/dish-salad.svg', featured: false
      },
      {
        id: 'e4', category: 'Entrées', name: 'Assiette Gourmande',
        description: "Sélection de charcuterie fine, fromages et petits accompagnements.",
        price: 12, image: 'assets/dish-salad.svg', featured: false
      },
      {
        id: 'p1', category: 'Plats', name: 'Poulet Rôti aux Herbes',
        description: "Poulet tendre mariné aux herbes, servi avec légumes de saison et pommes grenaille.",
        price: 16, image: 'assets/dish-chicken.svg', featured: true
      },
      {
        id: 'p2', category: 'Plats', name: 'Pavé de Saumon',
        description: "Saumon fondant, sauce citronnée légère, riz parfumé et légumes verts.",
        price: 19, image: 'assets/dish-chicken.svg', featured: false
      },
      {
        id: 'p3', category: 'Plats', name: 'Pâtes Fraîches à la Crème',
        description: "Pâtes fraîches, crème onctueuse, champignons et parmesan.",
        price: 15, image: 'assets/dish-chicken.svg', featured: false
      },
      {
        id: 'p4', category: 'Plats', name: 'Risotto aux Champignons',
        description: "Riz arborio crémeux, champignons sautés, persil frais et touche de parmesan.",
        price: 17, image: 'assets/dish-chicken.svg', featured: false
      },
      {
        id: 'd1', category: 'Desserts', name: 'Fondant au Chocolat',
        description: "Cœur coulant au chocolat noir, servi tiède avec une pointe de crème.",
        price: 8, image: 'assets/dish-dessert.svg', featured: true
      },
      {
        id: 'd2', category: 'Desserts', name: 'Tarte aux Fruits de Saison',
        description: "Pâte croustillante et fruits frais, selon l'inspiration du moment.",
        price: 7, image: 'assets/dish-dessert.svg', featured: false
      },
      {
        id: 'd3', category: 'Desserts', name: 'Crème Brûlée à la Vanille',
        description: "Crème onctueuse à la vanille, caramélisée à la minute.",
        price: 8, image: 'assets/dish-dessert.svg', featured: false
      },
      {
        id: 'b1', category: 'Boissons', name: 'Jus Maison',
        description: "Fruits frais pressés du jour (mangue, ananas, orange ou cocktail).",
        price: 5, image: 'assets/dish-drink.svg', featured: false
      },
      {
        id: 'b2', category: 'Boissons', name: 'Thé ou Café',
        description: "Un café aromatique ou un thé chaud pour terminer en douceur.",
        price: 3, image: 'assets/dish-drink.svg', featured: false
      },
      {
        id: 'b3', category: 'Boissons', name: 'Eau Minérale',
        description: "Plate ou pétillante, 50 cl.",
        price: 3, image: 'assets/dish-drink.svg', featured: false
      }
    ]
  };

  function clone(obj) {
    return JSON.parse(JSON.stringify(obj));
  }

  function uid() {
    return Date.now().toString(36) + '-' + Math.random().toString(36).slice(2, 8);
  }

  function escapeHtml(str) {
    return String(str == null ? '' : str)
      .replace(/&/g, '&amp;')
      .replace(/</g, '&lt;')
      .replace(/>/g, '&gt;')
      .replace(/"/g, '&quot;')
      .replace(/'/g, '&#39;');
  }

  function formatPrice(value) {
    var num = Number(value);
    if (isNaN(num)) return String(value == null ? '' : value);
    var text = Number.isInteger(num) ? String(num) : num.toFixed(2).replace('.', ',');
    return text + ' €';
  }

  function formatDateFr(iso) {
    if (!iso) return '';
    var parts = String(iso).split('-');
    if (parts.length !== 3) return String(iso);
    return parts[2] + '/' + parts[1] + '/' + parts[0];
  }

  function todayIso() {
    var d = new Date();
    return d.getFullYear() + '-' + String(d.getMonth() + 1).padStart(2, '0') + '-' + String(d.getDate()).padStart(2, '0');
  }

  function defaultConfig() {
    return clone(DEFAULT_CONFIG);
  }

  function loadConfig() {
    try {
      var raw = global.localStorage.getItem(CONFIG_KEY);
      if (!raw) return defaultConfig();
      var parsed = JSON.parse(raw);
      var base = defaultConfig();
      return {
        info: Object.assign({}, base.info, parsed.info || {}, {
          hours: Object.assign({}, base.info.hours, (parsed.info && parsed.info.hours) || {})
        }),
        menu: Array.isArray(parsed.menu) ? parsed.menu : base.menu
      };
    } catch (e) {
      return defaultConfig();
    }
  }

  function saveConfig(config) {
    global.localStorage.setItem(CONFIG_KEY, JSON.stringify(config));
    return true;
  }

  function resetConfig() {
    global.localStorage.removeItem(CONFIG_KEY);
    return defaultConfig();
  }

  function loadReservations() {
    try {
      var raw = global.localStorage.getItem(RES_KEY);
      if (!raw) return [];
      var list = JSON.parse(raw);
      return Array.isArray(list) ? list : [];
    } catch (e) {
      return [];
    }
  }

  function saveReservations(list) {
    global.localStorage.setItem(RES_KEY, JSON.stringify(list));
    return true;
  }

  function categoryImage(category) {
    return CATEGORY_IMAGES[category] || 'assets/dish-chicken.svg';
  }

  // Compresse une image uploadée en data URL pour rester dans la limite localStorage
  function compressImage(file, maxDimension, quality) {
    maxDimension = maxDimension || 720;
    quality = quality || 0.76;
    return new Promise(function (resolve, reject) {
      if (!file || !file.type || file.type.indexOf('image/') !== 0) {
        reject(new Error('Veuillez choisir un fichier image.'));
        return;
      }
      var reader = new FileReader();
      reader.onerror = function () { reject(new Error('Lecture du fichier impossible.')); };
      reader.onload = function () {
        var img = new Image();
        img.onerror = function () { reject(new Error('Image illisible.')); };
        img.onload = function () {
          var w = img.naturalWidth;
          var h = img.naturalHeight;
          var scale = Math.min(1, maxDimension / Math.max(w, h));
          var canvas = document.createElement('canvas');
          canvas.width = Math.max(1, Math.round(w * scale));
          canvas.height = Math.max(1, Math.round(h * scale));
          var ctx = canvas.getContext('2d');
          if (!ctx) { reject(new Error('Canvas indisponible.')); return; }
          ctx.fillStyle = '#fbf7f2';
          ctx.fillRect(0, 0, canvas.width, canvas.height);
          ctx.drawImage(img, 0, 0, canvas.width, canvas.height);
          var type = file.type === 'image/png' ? 'image/png' : 'image/jpeg';
          resolve(canvas.toDataURL(type, type === 'image/png' ? undefined : quality));
        };
        img.src = reader.result;
      };
      reader.readAsDataURL(file);
    });
  }

  function exportData() {
    return JSON.stringify({
      version: 1,
      exportedAt: new Date().toISOString(),
      config: loadConfig(),
      reservations: loadReservations()
    }, null, 2);
  }

  function importData(text) {
    var parsed = JSON.parse(text);
    if (!parsed || typeof parsed !== 'object') throw new Error('Fichier invalide.');
    var base = defaultConfig();
    var config = parsed.config
      ? {
          info: Object.assign({}, base.info, parsed.config.info || {}, {
            hours: Object.assign({}, base.info.hours, (parsed.config.info && parsed.config.info.hours) || {})
          }),
          menu: Array.isArray(parsed.config.menu) ? parsed.config.menu : base.menu
        }
      : null;
    var reservations = Array.isArray(parsed.reservations) ? parsed.reservations : null;
    if (!config && !reservations) throw new Error('Aucune donnée de restaurant ou de réservation trouvée.');
    if (config) saveConfig(config);
    if (reservations) saveReservations(reservations);
    return { config: Boolean(config), reservations: Boolean(reservations) };
  }

  global.RestaurantData = {
    CONFIG_KEY: CONFIG_KEY,
    RES_KEY: RES_KEY,
    CATEGORIES: CATEGORIES,
    CATEGORY_IMAGES: CATEGORY_IMAGES,
    defaultConfig: defaultConfig,
    loadConfig: loadConfig,
    saveConfig: saveConfig,
    resetConfig: resetConfig,
    loadReservations: loadReservations,
    saveReservations: saveReservations,
    categoryImage: categoryImage,
    formatPrice: formatPrice,
    formatDateFr: formatDateFr,
    todayIso: todayIso,
    escapeHtml: escapeHtml,
    compressImage: compressImage,
    exportData: exportData,
    importData: importData,
    uid: uid,
    clone: clone
  };
})(window);
