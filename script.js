
document.addEventListener('DOMContentLoaded', () => {

    // Get the current page name
    const current =
        location.pathname.split('/').pop().toLowerCase() || 'index.html';

    // Highlight the active navigation link
    document.querySelectorAll('.navbar a').forEach(a => {

        if (
            a.getAttribute('href').split('/').pop().toLowerCase() === current
        ) {
            a.classList.add('active');
        }

    });

    // Contact Form Validation
    const form = document.querySelector('.contact-form');

    if (form) {

        form.addEventListener('submit', e => {

            // Get the email input field
            const email = form.querySelector('[name=email]');

            // Validate email address
            if (
                email &&
                !/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(email.value.trim())
            ) {

                e.preventDefault();

                alert('Please enter a valid email address.');

            }

        });

    }

});
