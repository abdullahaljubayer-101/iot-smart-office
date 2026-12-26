// The web page this sketch shows.
#pragma once

const char PAGE[] = R"html(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Security Camera</title>
<style>
body { max-width: 800px; margin: 0 auto; padding: 20px; background: #16181c; color: #eceef1; font: 17px system-ui, sans-serif; }
h1 { font-size: 24px; }
img { display: block; width: 100%; margin-bottom: 16px; border-radius: 8px; background: #000; }
button { min-height: 48px; padding: 0 20px; border: 1px solid #6b7280; border-radius: 8px; background: none; color: inherit; font: inherit; cursor: pointer; }
</style>
</head>
<body>
<h1>Security Camera</h1>
<img id="video" alt="Live video">
<button id="light">Light on</button>
<script>
document.getElementById("video").src = "http://" + location.hostname + ":81/video";
const button = document.getElementById("light");
let on = false;
button.onclick = async () => {
  const response = await fetch(on ? "/light/off" : "/light/on", { method: "POST" });
  if (!response.ok) return;
  on = !on;
  button.textContent = on ? "Light off" : "Light on";
};
</script>
</body>
</html>
)html";
