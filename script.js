document.addEventListener('DOMContentLoaded', () => {
  const currentFile = decodeURIComponent(location.pathname.split('/').pop() || 'index.html').toLowerCase();

  document.querySelectorAll('.navbar a').forEach(a => {
    const target = (a.getAttribute('href') || '').split(/[?#]/)[0].split('/').pop().toLowerCase();
    if (target === currentFile) a.classList.add('active');
  });

  const year = document.querySelector('[data-current-year]');
  if (year) year.textContent = new Date().getFullYear();

  const readTrail = () => {
    const raw = new URLSearchParams(location.search).get('trail') || '';
    return raw.split(',').filter(name => /^[a-z0-9-]+\.html$/i.test(name));
  };
  const makeUrl = (file, trail) => file + (trail.length ? '?trail=' + encodeURIComponent(trail.join(',')) : '');

  // Store the in-site path in the URL itself. This works with local file:// pages
  // and does not depend on browser history, referrer, localStorage, or sessionStorage.
  document.addEventListener('click', event => {
    const link = event.target.closest('a');
    if (!link || link.target === '_blank' || link.classList.contains('history-back')) return;
    const rawHref = link.getAttribute('href') || '';
    if (!rawHref || rawHref.startsWith('#') || /^(mailto:|tel:|https?:|javascript:|data:)/i.test(rawHref)) return;
    const file = rawHref.split(/[?#]/)[0].split('/').pop();
    if (!/^[a-z0-9-]+\.html$/i.test(file || '')) return;
    if (file.toLowerCase() === currentFile) return;
    const trail = readTrail();
    if (!trail.length || trail[trail.length - 1].toLowerCase() !== currentFile) trail.push(currentFile);
    event.preventDefault();
    location.href = makeUrl(rawHref.split(/[?#]/)[0], trail);
  });

  // Back buttons pop the previous in-site page from the URL trail.
  document.querySelectorAll('a.history-back').forEach(link => {
    link.addEventListener('click', event => {
      event.preventDefault();
      const trail = readTrail();
      const fallback = link.dataset.backFallback || link.getAttribute('href') || 'index.html';
      if (trail.length) {
        const previous = trail.pop();
        location.href = makeUrl(previous, trail);
      } else {
        location.href = fallback;
      }
    });
  });

  // Responsive Explore More drawer.
  const nav = document.querySelector('.navbar');
  if (nav) {
    const wrap = document.createElement('div');
    wrap.className = 'mobile-menu-wrap';
    wrap.innerHTML = `
      <button class="mobile-menu-toggle" type="button" aria-label="Open navigation menu" aria-expanded="false">
        <span></span><span></span><span></span>
      </button>
      <div class="drawer-backdrop" hidden></div>
      <aside class="explore-drawer" aria-label="Explore More" aria-hidden="true">
        <div class="drawer-heading"><div><p class="drawer-eyebrow">PORTFOLIO NAVIGATION</p><h2>Explore More</h2></div>
          <button class="drawer-close" type="button" aria-label="Close navigation menu">×</button></div>
        <p class="drawer-intro">Explore my education, projects, skills, and learning journey.</p>
        <nav class="drawer-links">
          <a href="index.html">Home <span>→</span></a>
          <a href="about.html">About <span>→</span></a>
          <a href="education.html">Education <span>→</span></a>
          <a href="roadmap.html">Career Roadmap <span>→</span></a>
          <a href="projects.html">Projects <span>→</span></a>
          <a href="contact.html">Contact <span>→</span></a>
        </nav>
      </aside>`;
    document.querySelector('.header-inner')?.appendChild(wrap);
    const toggle = wrap.querySelector('.mobile-menu-toggle');
    const drawer = wrap.querySelector('.explore-drawer');
    const backdrop = wrap.querySelector('.drawer-backdrop');
    const close = wrap.querySelector('.drawer-close');
    const setOpen = open => {
      drawer.classList.toggle('open', open);
      drawer.setAttribute('aria-hidden', String(!open));
      toggle.setAttribute('aria-expanded', String(open));
      backdrop.hidden = !open;
      document.body.classList.toggle('drawer-active', open);
    };
    toggle.addEventListener('click', () => setOpen(!drawer.classList.contains('open')));
    close.addEventListener('click', () => setOpen(false));
    backdrop.addEventListener('click', () => setOpen(false));
    document.addEventListener('keydown', e => { if (e.key === 'Escape') setOpen(false); });
  }

  // Preserve the real FormSubmit POST endpoint; only validate email format.
  const form = document.querySelector('.contact-form');
  if (form) form.addEventListener('submit', event => {
    const email = form.querySelector('[name="email"]');
    if (email && !/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(email.value.trim())) {
      event.preventDefault();
      alert('Please enter a valid email address.');
    }
  });
});
