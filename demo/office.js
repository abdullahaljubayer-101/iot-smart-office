// A pretend office for the live demo. The times and limits are the same as in
// access-control.ino, garage-door.ino and car.ino.

const find = (id) => document.getElementById(id);

function say(text, mood = "") {
  find("message").textContent = text;
  find("message").className = mood;
}

// Locks: each one closes by itself.
const timers = {};
function openLock(door, room, seconds, text) {
  find(door).classList.add("open");
  if (room) find(room).classList.add("open");
  say(text, "welcome");
  clearTimeout(timers[door]);
  timers[door] = setTimeout(() => {
    find(door).classList.remove("open");
    if (room) find(room).classList.remove("open");
    say("Locked again.");
  }, seconds * 1000);
}

document.querySelectorAll("[data-card]").forEach((button) => {
  button.addEventListener("click", () => {
    const office = button.dataset.card;
    if (office === "0") say("Access denied. Beep, beep, beep!", "denied");
    else openLock("door" + office, "room" + office, 3, `Office ${office} is open for 3 seconds.`);
  });
});

document.querySelectorAll("[data-finger]").forEach((button) => {
  button.addEventListener("click", () => {
    if (button.dataset.finger === "known") openLock("door3", null, 2, "Finger found. The lock is open for 2 seconds.");
    else say("Access denied. Beep, beep, beep!", "denied");
  });
});

// Garage door: 0 to 180 degrees in small steps, so it can turn back halfway.
let angle = 0;
let target = 0;
document.querySelectorAll("[data-garage]").forEach((button) => {
  button.addEventListener("click", () => {
    target = button.dataset.garage === "open" ? 180 : 0;
    if (angle !== target) say(target ? "The garage door is opening." : "The garage door is closing.");
  });
});
setInterval(() => {
  if (angle === target) return;
  if (target === 0 && carInDoorway()) {
    say("The car is in the way of the garage door.", "denied");
    target = angle;
    return;
  }
  angle += angle < target ? 5 : -5;
  find("garageDoor").setAttribute("d", `M${540 + (angle / 180) * 318} 235H870`);
  if (angle === target) say(angle ? "The garage door is open." : "The garage door is closed.");
}, 100);

find("temperature").addEventListener("input", (event) => {
  const temperature = Number(event.target.value);
  find("temperatureValue").textContent = temperature + " °C";
  find("plan").classList.toggle("cooling", temperature >= 26);
});

// Car: to turn, only the wheels on the other side move.
const wheels = { F: [1, 1], B: [-1, -1], L: [0, 1], R: [1, 0], T: [0, 0] };
const car = { x: 705, y: 140, heading: Math.PI / 2, left: 0, right: 0 };

function drive(command) {
  [car.left, car.right] = wheels[command];
}

function carInDoorway() {
  return Math.abs(car.y - 235) < 42;
}

function canStandAt(x, y) {
  const room = 32;
  const inYard = y > 235 + room && y < 520 - room && x > 510 + room && x < 900 - room;
  const inFrontOfOffice = y > 355 + room && y < 520 - room && x > room && x < 900 - room;
  const inGarage = y > 30 + room && y <= 235 + room && x > 545 + room && x < 865 - room;
  const throughDoor = Math.abs(y - 235) > room || angle === 180;
  return (inYard || inFrontOfOffice || inGarage) && throughDoor;
}

let before = performance.now();
function moveCar(now) {
  const seconds = Math.min(0.05, (now - before) / 1000);
  before = now;
  if (car.left || car.right) {
    car.heading += (car.left - car.right) * 1.5 * seconds;
    const distance = ((car.left + car.right) / 2) * 120 * seconds;
    const x = car.x + Math.cos(car.heading) * distance;
    const y = car.y + Math.sin(car.heading) * distance;
    if (canStandAt(x, y)) {
      car.x = x;
      car.y = y;
    } else {
      drive("T");
      say(angle === 180 || car.y > 235 ? "Bump! Turn or go back." : "Open the garage door first.", "denied");
    }
  }
  find("car").setAttribute("transform", `translate(${car.x} ${car.y}) rotate(${(car.heading * 180) / Math.PI})`);
  requestAnimationFrame(moveCar);
}
requestAnimationFrame(moveCar);

document.querySelectorAll("[data-drive]").forEach((button) => {
  button.addEventListener("click", () => drive(button.dataset.drive));
});

const keys = { ArrowUp: "F", ArrowDown: "B", ArrowLeft: "L", ArrowRight: "R", " ": "T" };
addEventListener("keydown", (event) => {
  const usesKeys = event.target.closest("input, a") || (event.key === " " && event.target.closest("button"));
  if (usesKeys || !keys[event.key]) return;
  event.preventDefault();
  drive(keys[event.key]);
});

find("light").addEventListener("click", () => {
  const on = find("dark").classList.toggle("lit");
  find("light").textContent = on ? "Light off" : "Light on";
  find("light").setAttribute("aria-pressed", on);
});

function showTime() {
  find("clock").textContent = new Date().toLocaleTimeString();
}
showTime();
setInterval(showTime, 1000);
