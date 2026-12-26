// The web page this sketch shows.
#pragma once

const char PAGE[] PROGMEM = R"html(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Garage Door</title>
<style>
body { display: grid; gap: 14px; max-width: 340px; margin: 12vh auto; padding: 0 20px; background: #f3f1ec; color: #22252b; font: 18px system-ui, sans-serif; }
h1 { margin: 0; font-size: 28px; }
button { min-height: 60px; border: 0; border-radius: 10px; background: #28405f; color: #fff; font: inherit; cursor: pointer; }
</style>
</head>
<body>
<h1>Garage Door</h1>
<p id="status" aria-live="polite">Connecting...</p>
<button data-action="open">Open</button>
<button data-action="close">Close</button>
<script>
const status = document.getElementById("status");
async function ask(path, options) {
  try {
    const response = await fetch(path, options);
    status.textContent = await response.text();
  } catch {
    status.textContent = "Can't reach the door";
  }
}
for (const button of document.querySelectorAll("button")) {
  button.onclick = () => ask(button.dataset.action, { method: "POST" });
}
ask("status");
setInterval(() => ask("status"), 1000);
</script>
</body>
</html>
)html";
