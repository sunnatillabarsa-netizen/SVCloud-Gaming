// Lightweight vanilla JS: keep the demo simple for older browsers.
(function () {
  var links = document.querySelectorAll('a[href^="#"]');
  for (var i = 0; i < links.length; i++) {
    links[i].addEventListener('click', function (event) {
      var target = document.querySelector(this.getAttribute('href'));
      if (target) {
        event.preventDefault();
        target.scrollIntoView ? target.scrollIntoView() : (window.location.hash = this.getAttribute('href'));
      }
    });
  }
}());
