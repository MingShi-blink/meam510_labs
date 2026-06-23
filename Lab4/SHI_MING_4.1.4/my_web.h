const char body[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html>
<body>
  <h2>Motor Control</h2>

  <!--Create a speed slider with a minimum value of 0, a maximum value of 100, and an initial value of 0.-->
  <p>
    Speed (%):
    <input id="speed" type="range" min="0" max="100" step="1" value="0">
    <span id="sval">0%</span>   <!-- Show current speed percentage -->
  </p>

  <!--Create a direction slider with a minimum value of 0, a maximum value of 1, and an initial value of 0.-->
  <p>
    Direction:
    <input id="dir" type="range" min="0" max="1" step="1" value="0">
    <span id="dval">0</span>    <!-- Show current direction value -->
  </p>

<script>
  function send(u){
  var x = new XMLHttpRequest(); // create request object(AJAX)
  x.open("GET", u, true);       // send keyword(URL) via HTTP to ESP32 without full page load
  x.send();                     //send with no request body
  }

  const s = document.getElementById('speed'); // speed slider
  const d = document.getElementById('dir');   // direction slider
  const sval = document.getElementById('sval');  // speed text display
  const dval = document.getElementById('dval');  // direction text display
 
  s.oninput = () => {
  sval.textContent = s.value + "%";   // display the value of the speed slider 
  send("/speed?val=" + s.value);    // send the speed value to ESP32, "?" meams a query string to follow   
  };

  d.oninput = () => {
    dval.textContent = d.value;        // display "0" or "1"(0 = reverse, 1 = forward)
    send("/dir?val=" + d.value);     // send the direction value to ESP32, "?" meams a query string to follow 
  };
</script>
</body>
</html>
)HTML";






