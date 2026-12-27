// Phones (<= 760 px): the fixed header slides away while you scroll down and
// comes back as soon as you scroll up, so it never covers the page you read.
(function () {
    var nav = document.querySelector('body > nav');
    if (!nav || !window.matchMedia || !window.requestAnimationFrame) return;
    var phone = window.matchMedia('(max-width: 760px)');
    var last = window.scrollY, queued = false;
    function update() {
        queued = false;
        var y = window.scrollY;
        if (!phone.matches || y <= nav.offsetHeight || y < last) {
            nav.classList.remove('nav-away');
        } else if (y > last) {
            nav.classList.add('nav-away');
        }
        last = y;
    }
    window.addEventListener('scroll', function () {
        if (!queued) { queued = true; window.requestAnimationFrame(update); }
    }, { passive: true });
})();
