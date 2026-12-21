/* English pages only: if the browser prefers one of the site's other
   languages, show a small dismissible note linking to that version.
   Never redirects. Dismissal is remembered in localStorage. */
(function (w, d, n) {
    var KEY = 'notepatra-lang-hint';
    var TEXT = {
        hi: ['यह पेज हिन्दी में भी उपलब्ध है:', 'हिन्दी में पढ़ें', 'बंद करें'],
        ja: ['このページは日本語でもご覧いただけます:', '日本語で読む', '閉じる'],
        ko: ['이 페이지는 한국어로도 볼 수 있습니다:', '한국어로 보기', '닫기'],
        fr: ['Cette page existe aussi en français :', 'Lire en français', 'Fermer'],
        es: ['Esta página también está en español:', 'Leer en español', 'Cerrar'],
        de: ['Diese Seite gibt es auch auf Deutsch:', 'Auf Deutsch lesen', 'Schließen'],
        pt: ['Esta página também está em português:', 'Ler em português', 'Fechar'],
        zh: ['本页面也有简体中文版：', '阅读中文版', '关闭'],
        ru: ['Эта страница есть и на русском языке:', 'Читать на русском', 'Закрыть']
    };
    if ((d.documentElement.lang || '').toLowerCase() !== 'en') return;
    var store;
    try { store = w.localStorage; if (store.getItem(KEY)) return; } catch (e) { return; }

    // Arrived from a translated page via the language bar: that was a choice.
    try {
        var r = new URL(d.referrer);
        if (r.origin === w.location.origin && /^\/(hi|ja|ko|fr|es|de|pt|zh|ru)\//.test(r.pathname)) {
            store.setItem(KEY, 'chose-en');
            return;
        }
    } catch (e) { /* no referrer */ }

    var alt = {};
    d.querySelectorAll('link[rel="alternate"][hreflang]').forEach(function (l) {
        alt[l.getAttribute('hreflang').split('-')[0].toLowerCase()] = l.getAttribute('href');
    });
    var prefs = n.languages && n.languages.length ? n.languages : [n.language || ''];
    var code = null;
    for (var i = 0; i < prefs.length; i++) {
        var p = String(prefs[i]).split('-')[0].toLowerCase();
        if (p === 'en') return;
        if (TEXT[p] && alt[p]) { code = p; break; }
    }
    if (!code) return;

    function show() {
        var t = TEXT[code];
        var box = d.createElement('div');
        box.className = 'lang-hint';
        box.setAttribute('role', 'note');
        box.lang = code;
        var msg = d.createElement('span');
        msg.textContent = t[0] + ' ';
        var a = d.createElement('a');
        a.href = new URL(alt[code], w.location.href).pathname;
        a.hreflang = code;
        a.textContent = t[1];
        msg.appendChild(a);
        var b = d.createElement('button');
        b.type = 'button';
        b.setAttribute('aria-label', t[2]);
        b.title = t[2];
        b.textContent = '\u00d7';
        b.addEventListener('click', function () {
            try { store.setItem(KEY, 'dismissed'); } catch (e) { /* ignore */ }
            box.remove();
        });
        box.appendChild(msg);
        box.appendChild(b);
        d.body.appendChild(box);
    }
    if (d.readyState === 'complete') show();
    else w.addEventListener('load', show, { once: true });
})(window, document, navigator);
