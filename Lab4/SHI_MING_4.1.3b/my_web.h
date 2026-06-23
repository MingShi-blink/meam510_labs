const char body[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html>
<head>
  <title>LEDC Blink Control</title>
</head>

<body>
  <h2>LEDC Blink Control</h2>

  <!--Create a frequency slider with a minimum value of 4, a maximum value of 25, and an initial value of 10.-->
  <p>
    Frequency (Hz):
    <input id="freq" type="range" min="4" max="25" step="1" value="10">
    <span id="fval">10 Hz</span>  <!-- Show current frequency percentage -->
  </p>

  <!--Create a duty cycle slider with a minimum value of 0, a maximum value of 100, and an initial value of 0.-->
  <p>
    Duty (%):
    <input id="duty" type="range" min="0" max="100" step="1" value="0">
    <span id="dval">0 %</span>  <!-- Show current duty cycle percentage -->
  </p>


<script>
 function send(u){
    var x = new XMLHttpRequest();    // create a new request(AJAX)
    x.open("GET", u, true);    // send keyword(URL) via HTTP to ESP32 without full page load
    x.send();
  }
  var f = document.getElementById('freq');  // frequency slider
  var d = document.getElementById('duty');  // duty cycle slider
  var fval = document.getElementById('fval');  // frequency text display
  var dval = document.getElementById('dval');  // duty cycle text display

  f.oninput = function(){
    fval.textContent = f.value + " Hz";   // display the value of the frequency slider
    send("/freq?val=" + f.value);    // send the frequency value to ESP32, "?" meams a query string to follow
  };
  d.oninput = function(){
    dval.textContent = d.value + " %";   // display the value of the duty cycle slider
    send("/duty?val=" + d.value);    // send the duty cycle value to ESP32
  };
</script>
</body>
</html>
)HTML";