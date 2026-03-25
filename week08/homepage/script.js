document.addEventListener("DOMContentLoaded", function() {
    const sections = document.querySelectorAll(".section");

    sections.forEach(section => {
    section.addEventListener("mouseenter", function() {
        section.classList.add("active");
    });

    section.addEventListener("mouseleave", function() {
        section.classList.remove("active");
    });
    });
});
