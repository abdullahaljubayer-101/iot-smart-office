// The web page this sketch shows.
#pragma once

const char PAGE[] PROGMEM = R"html(<!DOCTYPE html>
<html lang="en">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>LED and servo</title>
<style>
body { max-width: 320px; margin: 40px auto; padding: 0 20px; font: 18px system-ui, sans-serif; }
form { display: grid; grid-template-columns: 1fr 1fr; gap: 12px; }
button { min-height: 52px; font: inherit; }
</style>
<h1>LED and servo</h1>
<form method="post">
<button formaction="/led/on">LED on</button>
<button formaction="/led/off">LED off</button>
<button formaction="/servo/left">Left</button>
<button formaction="/servo/right">Right</button>
</form>
</html>
)html";
