import { initializeApp } from "https://www.gstatic.com/firebasejs/10.12.2/firebase-app.js";
import {
  getDatabase,
  ref,
  onValue,
  set,
  update,
  remove,
  get
} from "https://www.gstatic.com/firebasejs/10.12.2/firebase-database.js";
import { firebaseConfig } from "./firebase-config.js";

const MAX_DEVICES = 10;
const ALLOWED_PINS = [2, 3, 4, 5, 6, 7, 8, 9, 10, 11];
const ADMIN_USERNAME = "admin";
const APP_PASSWORD_PATH = "settings/appPassword";
const SESSION_KEY = "smart_home_logged_in";
const ICONS = {
  light: "💡",
  fan: "◌",
  tv: "▣",
  socket: "⌁",
  generic: "⏻"
};
const VOICE_ON_WORDS = [
  "turn on",
  "switch on",
  "power on",
  "start",
  "open",
  "on karo",
  "on kar do",
  "on kardo",
  "chalu karo",
  "chalu kar do",
  "chalu kardo",
  "jala do",
  "jalao",
  "lagao",
  "chalado",
  "chala do",
  "chalao"
];
const VOICE_OFF_WORDS = [
  "turn off",
  "switch off",
  "power off",
  "stop",
  "close",
  "shut down",
  "off karo",
  "off kar do",
  "off kardo",
  "band karo",
  "band kar do",
  "band kardo",
  "bujha do",
  "bujhao",
  "hata do",
  "rok do"
];
const VOICE_ALL_WORDS = ["all", "everything", "sab", "sare", "saare", "poora", "pura"];

const app = initializeApp(firebaseConfig);
const db = getDatabase(app);
const devicesRef = ref(db, "devices");

let devices = {};
let loggedIn = false;
let lastScheduleMinute = "";

const loginView = document.querySelector("#loginView");
const dashboardView = document.querySelector("#dashboardView");
const loginForm = document.querySelector("#loginForm");
const loginMessage = document.querySelector("#loginMessage");
const usernameInput = document.querySelector("#usernameInput");
const passwordInput = document.querySelector("#passwordInput");
const deviceGrid = document.querySelector("#deviceGrid");
const connectionStatus = document.querySelector("#connectionStatus");
const deviceCounter = document.querySelector("#deviceCounter");
const addButton = document.querySelector("#addButton");
const logoutButton = document.querySelector("#logoutButton");
const voiceButton = document.querySelector("#voiceButton");
const settingsButton = document.querySelector("#settingsButton");

const deviceDialog = document.querySelector("#deviceDialog");
const deviceForm = document.querySelector("#deviceForm");
const deviceDialogTitle = document.querySelector("#deviceDialogTitle");
const deviceIdInput = document.querySelector("#deviceIdInput");
const deviceNameInput = document.querySelector("#deviceNameInput");
const deviceTypeInput = document.querySelector("#deviceTypeInput");
const devicePinInput = document.querySelector("#devicePinInput");
const cancelDeviceButton = document.querySelector("#cancelDeviceButton");

const timerDialog = document.querySelector("#timerDialog");
const timerForm = document.querySelector("#timerForm");
const timerDeviceIdInput = document.querySelector("#timerDeviceIdInput");
const timerMinutesInput = document.querySelector("#timerMinutesInput");
const scheduleOnInput = document.querySelector("#scheduleOnInput");
const scheduleOffInput = document.querySelector("#scheduleOffInput");
const clearTimerButton = document.querySelector("#clearTimerButton");

const passwordDialog = document.querySelector("#passwordDialog");
const passwordForm = document.querySelector("#passwordForm");
const oldPasswordInput = document.querySelector("#oldPasswordInput");
const newPasswordInput = document.querySelector("#newPasswordInput");
const cancelPasswordButton = document.querySelector("#cancelPasswordButton");

function showDashboard() {
  loginView.hidden = true;
  dashboardView.hidden = false;
}

function showLogin() {
  loginView.hidden = false;
  dashboardView.hidden = true;
}

function deviceList() {
  return Object.values(devices).sort((a, b) => String(a.name).localeCompare(String(b.name)));
}

function usedPins(exceptId = "") {
  return new Set(deviceList().filter(device => device.id !== exceptId).map(device => Number(device.pin)));
}

function renderPinOptions(selectedPin, exceptId = "") {
  const assignedPins = usedPins(exceptId);
  devicePinInput.innerHTML = "";
  ALLOWED_PINS.forEach(pin => {
    if (assignedPins.has(pin) && pin !== Number(selectedPin)) {
      return;
    }
    const option = document.createElement("option");
    option.value = pin;
    option.textContent = `D${pin}`;
    option.selected = Number(selectedPin) === pin;
    devicePinInput.append(option);
  });
}

function renderDevices() {
  const list = deviceList();
  deviceCounter.textContent = `${list.length} / ${MAX_DEVICES} devices`;
  addButton.disabled = list.length >= MAX_DEVICES;

  if (!list.length) {
    deviceGrid.innerHTML = `<div class="empty-state">No devices added yet.</div>`;
    return;
  }

  deviceGrid.innerHTML = list.map(device => {
    const icon = ICONS[device.type] || ICONS.generic;
    const stateText = device.state ? "ON" : "OFF";
    const timerText = device.timerEndsAt && device.timerEndsAt > Date.now()
      ? `Timer off at ${new Date(device.timerEndsAt).toLocaleTimeString([], { hour: "2-digit", minute: "2-digit" })}`
      : "No active timer";

    return `
      <article class="device-card">
        <div class="device-head">
          <div class="device-icon">${icon}</div>
          <div>
            <h2 class="device-name">${escapeHtml(device.name)}</h2>
            <p class="device-meta">Relay D${device.pin} · ${timerText}</p>
          </div>
        </div>
        <div class="switch-row">
          <strong>${stateText}</strong>
          <button class="toggle ${device.state ? "is-on" : ""}" data-action="toggle" data-id="${device.id}" title="Toggle ${escapeHtml(device.name)}">
            <span></span>
          </button>
        </div>
        <div class="card-actions">
          <button class="chip-button" data-action="timer" data-id="${device.id}">Timer</button>
          <button class="chip-button" data-action="edit" data-id="${device.id}">Rename</button>
          <button class="chip-button danger" data-action="delete" data-id="${device.id}">Delete</button>
        </div>
      </article>
    `;
  }).join("");
}

function escapeHtml(value) {
  return String(value)
    .replaceAll("&", "&amp;")
    .replaceAll("<", "&lt;")
    .replaceAll(">", "&gt;")
    .replaceAll('"', "&quot;");
}

function openDeviceDialog(device = null) {
  const editing = Boolean(device);
  deviceDialogTitle.textContent = editing ? "Edit Device" : "Add Device";
  deviceIdInput.value = editing ? device.id : "";
  deviceNameInput.value = editing ? device.name : "";
  deviceTypeInput.value = editing ? device.type : "light";
  renderPinOptions(editing ? device.pin : "", editing ? device.id : "");
  deviceDialog.showModal();
}

function openTimerDialog(device) {
  timerDeviceIdInput.value = device.id;
  timerMinutesInput.value = "";
  scheduleOnInput.value = device.scheduleOn || "";
  scheduleOffInput.value = device.scheduleOff || "";
  timerDialog.showModal();
}

async function toggleDevice(id, state) {
  await update(ref(db, `devices/${id}`), {
    state,
    updatedAt: Date.now()
  });
}

async function login(username, password) {
  if (username !== ADMIN_USERNAME) {
    return false;
  }
  const passwordSnapshot = await get(ref(db, APP_PASSWORD_PATH));
  if (!passwordSnapshot.exists()) {
    throw new Error("app-password-missing");
  }
  return String(passwordSnapshot.val()) === String(password);
}

function startVoiceRecognition() {
  const SpeechRecognition = window.SpeechRecognition || window.webkitSpeechRecognition;
  if (!SpeechRecognition) {
    alert("Speech recognition is not supported in this browser. Use Chrome for voice commands.");
    return;
  }

  const recognition = new SpeechRecognition();
  recognition.lang = "en-IN";
  recognition.interimResults = false;
  recognition.onresult = event => handleVoiceCommand(event.results[0][0].transcript);
  recognition.start();
  connectionStatus.textContent = "Listening for voice command...";
}

function normalizeVoiceText(value) {
  return String(value)
    .toLowerCase()
    .replaceAll(/[^\w\s]/g, " ")
    .replaceAll(/\s+/g, " ")
    .trim();
}

function includesAny(command, phrases) {
  return phrases.some(phrase => command.includes(phrase));
}

function getVoiceAction(command) {
  if (includesAny(command, VOICE_OFF_WORDS)) {
    return false;
  }
  if (includesAny(command, VOICE_ON_WORDS)) {
    return true;
  }
  if (/\boff\b/.test(command)) {
    return false;
  }
  if (/\bon\b/.test(command)) {
    return true;
  }
  return null;
}

function getDeviceSearchTerms(device) {
  const terms = [
    device.name
  ];
  return terms.map(normalizeVoiceText).filter(Boolean);
}

function commandTargetsDevice(command, device) {
  return getDeviceSearchTerms(device).some(term => command.includes(term));
}

function getVoiceTargets(command) {
  const list = deviceList();
  return list.filter(device => commandTargetsDevice(command, device));
}

function handleVoiceCommand(command) {
  const normalizedCommand = normalizeVoiceText(command);
  connectionStatus.textContent = `Voice: ${normalizedCommand}`;
  const action = getVoiceAction(normalizedCommand);

  if (action === null) {
    alert("Command not matched. Try: light on karo, fan band karo, or sab band karo.");
    return;
  }

  if (includesAny(normalizedCommand, VOICE_ALL_WORDS)) {
    deviceList().forEach(device => toggleDevice(device.id, action));
    return;
  }

  const targets = getVoiceTargets(normalizedCommand);
  if (!targets.length) {
    const examples = deviceList().slice(0, 2).map(device => `${device.name} on karo`);
    alert(`Device not matched. Use saved device name. Try: ${examples.join(" or ") || "Lobby Light on karo"}.`);
    return;
  }

  targets.forEach(device => toggleDevice(device.id, action));
}

function checkTimersAndSchedules() {
  const now = Date.now();
  const minute = new Date(now).toTimeString().slice(0, 5);

  deviceList().forEach(device => {
    if (device.timerEndsAt && device.timerEndsAt <= now && device.state) {
      update(ref(db, `devices/${device.id}`), { state: false, timerEndsAt: 0 });
    }
  });

  if (minute === lastScheduleMinute) {
    return;
  }
  lastScheduleMinute = minute;

  deviceList().forEach(device => {
    if (device.scheduleOn === minute) {
      toggleDevice(device.id, true);
    }
    if (device.scheduleOff === minute) {
      toggleDevice(device.id, false);
    }
  });
}

loginForm.addEventListener("submit", async event => {
  event.preventDefault();
  loginMessage.textContent = "Checking...";
  try {
    if (await login(usernameInput.value.trim(), passwordInput.value)) {
      loggedIn = true;
      localStorage.setItem(SESSION_KEY, "1");
      showDashboard();
      renderDevices();
      loginMessage.textContent = "";
      return;
    }
    loginMessage.textContent = "Wrong username or password.";
  } catch (error) {
    if (error.message === "app-password-missing") {
      loginMessage.textContent = "App password not set in Firebase.";
      return;
    }
    loginMessage.textContent = "Firebase connection failed. Check config.";
  }
});

logoutButton.addEventListener("click", () => {
  loggedIn = false;
  localStorage.removeItem(SESSION_KEY);
  showLogin();
});

addButton.addEventListener("click", () => {
  if (deviceList().length >= MAX_DEVICES) {
    alert("Maximum 10 devices are supported.");
    return;
  }
  openDeviceDialog();
});

cancelDeviceButton.addEventListener("click", () => deviceDialog.close());
cancelPasswordButton.addEventListener("click", () => passwordDialog.close());
settingsButton.addEventListener("click", () => passwordDialog.showModal());
voiceButton.addEventListener("click", startVoiceRecognition);

deviceGrid.addEventListener("click", async event => {
  const button = event.target.closest("button[data-action]");
  if (!button) {
    return;
  }
  const id = button.dataset.id;
  const device = devices[id];
  if (!device) {
    return;
  }

  if (button.dataset.action === "toggle") {
    await toggleDevice(id, !device.state);
  }
  if (button.dataset.action === "edit") {
    openDeviceDialog(device);
  }
  if (button.dataset.action === "timer") {
    openTimerDialog(device);
  }
  if (button.dataset.action === "delete" && confirm(`Delete ${device.name}?`)) {
    await remove(ref(db, `devices/${id}`));
  }
});

deviceForm.addEventListener("submit", async event => {
  event.preventDefault();
  const existingId = deviceIdInput.value;
  const id = existingId || `device_${Date.now()}`;
  const device = {
    id,
    name: deviceNameInput.value.trim(),
    type: deviceTypeInput.value,
    icon: deviceTypeInput.value,
    pin: Number(devicePinInput.value),
    state: existingId ? Boolean(devices[existingId]?.state) : false,
    timerEndsAt: existingId ? Number(devices[existingId]?.timerEndsAt || 0) : 0,
    scheduleOn: existingId ? devices[existingId]?.scheduleOn || "" : "",
    scheduleOff: existingId ? devices[existingId]?.scheduleOff || "" : "",
    updatedAt: Date.now()
  };
  await set(ref(db, `devices/${id}`), device);
  deviceDialog.close();
});

timerForm.addEventListener("submit", async event => {
  event.preventDefault();
  const id = timerDeviceIdInput.value;
  const minutes = Number(timerMinutesInput.value || 0);
  await update(ref(db, `devices/${id}`), {
    timerEndsAt: minutes > 0 ? Date.now() + minutes * 60_000 : Number(devices[id]?.timerEndsAt || 0),
    scheduleOn: scheduleOnInput.value,
    scheduleOff: scheduleOffInput.value,
    updatedAt: Date.now()
  });
  timerDialog.close();
});

clearTimerButton.addEventListener("click", async () => {
  const id = timerDeviceIdInput.value;
  await update(ref(db, `devices/${id}`), {
    timerEndsAt: 0,
    scheduleOn: "",
    scheduleOff: "",
    updatedAt: Date.now()
  });
  timerDialog.close();
});

passwordForm.addEventListener("submit", async event => {
  event.preventDefault();
  if (!loggedIn) {
    alert("Please login again before changing password.");
    return;
  }

  const oldPassword = oldPasswordInput.value;
  const newPassword = newPasswordInput.value;
  if (newPassword.length < 4) {
    alert("New password should be at least 4 characters.");
    return;
  }

  try {
    const passwordSnapshot = await get(ref(db, APP_PASSWORD_PATH));
    const currentPassword = String(passwordSnapshot.val() || "");
    if (currentPassword !== String(oldPassword)) {
      alert("Current password is incorrect.");
      return;
    }

    await set(ref(db, APP_PASSWORD_PATH), newPassword);
    oldPasswordInput.value = "";
    newPasswordInput.value = "";
    passwordDialog.close();
    alert("Dashboard password changed.");
  } catch (error) {
    alert("Password change failed. Try again.");
  }
});

onValue(devicesRef, snapshot => {
  devices = snapshot.val() || {};
  connectionStatus.textContent = "Connected to Firebase";
  if (loggedIn) {
    renderDevices();
  }
}, error => {
  connectionStatus.textContent = `Firebase error: ${error.message}`;
});

setInterval(checkTimersAndSchedules, 1000);

if (localStorage.getItem(SESSION_KEY) === "1") {
  loggedIn = true;
  showDashboard();
  renderDevices();
} else {
  showLogin();
}
