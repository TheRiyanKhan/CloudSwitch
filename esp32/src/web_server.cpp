#include "web_server.h"
#include <ArduinoJson.h>

static const char DASHBOARD_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Smart Home ESP32</title>
  <style>
    body{margin:0;font-family:Arial,Helvetica,sans-serif;background:#10141b;color:#f7fafc}
    main{max-width:720px;margin:auto;padding:24px}
    h1{font-size:28px;margin:0 0 14px}
    input,button{border:0;border-radius:8px;padding:12px;font-size:15px}
    input{background:#1d2430;color:white;margin:5px 0;width:100%;box-sizing:border-box}
    button{background:#2dd4bf;color:#06111a;font-weight:700;cursor:pointer}
    .device{display:flex;align-items:center;justify-content:space-between;background:#1d2430;margin:10px 0;padding:14px;border-radius:8px}
    .on{background:#34d399}.off{background:#f87171}
  </style>
</head>
<body>
<main>
  <h1>Smart Home ESP32</h1>
  <section id="login">
    <input id="u" placeholder="Username" value="admin">
    <input id="p" type="password" placeholder="Password" value="admin123">
    <button onclick="doLogin()">Login</button>
  </section>
  <section id="app" hidden>
    <div id="devices"></div>
  </section>
</main>
<script>
let ok=false;
const loginSection=document.getElementById('login');
async function doLogin(){
 const r=await fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({username:u.value,password:p.value})});
 ok=r.ok; loginSection.hidden=ok; app.hidden=!ok; if(ok) load();
}
async function load(){
 const r=await fetch('/api/devices'); const data=await r.json();
 devices.innerHTML=Object.values(data).map(d=>`<div class="device"><b>${d.name}</b><button class="${d.state?'on':'off'}" onclick="toggle('${d.id}',${!d.state})">${d.state?'ON':'OFF'}</button></div>`).join('');
}
async function toggle(id,state){
 await fetch('/api/toggle',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({id,state})});
 load();
}
setInterval(()=>{if(ok)load()},2000);
</script>
</body>
</html>
)HTML";

static const char WIFI_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Cloud Switch WiFi</title>
  <style>
    body{margin:0;font-family:Arial,Helvetica,sans-serif;background:#f7f7f7;color:#111}
    main{max-width:520px;margin:auto;padding:24px}
    input,button{width:100%;box-sizing:border-box;margin:8px 0;padding:12px;border-radius:8px;border:1px solid #cfcfcf;font-size:15px}
    button{background:#111;color:white;font-weight:700;cursor:pointer}
    .item{background:white;border:1px solid #ddd;border-radius:8px;padding:12px;margin:8px 0}
  </style>
</head>
<body>
<main>
  <h1>Cloud Switch WiFi</h1>
  <input id="ssid" placeholder="WiFi name / SSID">
  <input id="password" type="password" placeholder="WiFi password">
  <button onclick="saveWiFi()">Save WiFi</button>
  <p id="msg"></p>
  <h3>Saved extra networks</h3>
  <div id="list"></div>
</main>
<script>
async function loadWiFi(){
 const r=await fetch('/api/wifi'); const data=await r.json();
 list.innerHTML=(data.extra||[]).map(w=>`<div class="item">${w.ssid}</div>`).join('') || '<p>No extra WiFi saved.</p>';
}
async function saveWiFi(){
 const r=await fetch('/api/wifi',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ssid:ssid.value,password:password.value})});
 msg.textContent=r.ok?'Saved. Restart ESP32 to use this network.':'Could not save WiFi.';
 ssid.value=''; password.value=''; loadWiFi();
}
loadWiFi();
</script>
</body>
</html>
)HTML";

SmartHomeWebServer::SmartHomeWebServer(DeviceManager &devices,
                                       FirebaseManager &firebase,
                                       AuthManager &auth,
                                       PreferencesManager &preferences)
    : server(80), deviceManager(devices), firebaseManager(firebase),
      authManager(auth), preferencesManager(preferences) {}

void SmartHomeWebServer::begin() {
  routes();
  server.begin();
}

void SmartHomeWebServer::handleClient() {
  server.handleClient();
}

void SmartHomeWebServer::routes() {
  server.on("/", HTTP_GET, [this]() { handleRoot(); });
  server.on("/api/login", HTTP_POST, [this]() { handleLogin(); });
  server.on("/api/devices", HTTP_GET, [this]() { handleDevices(); });
  server.on("/api/toggle", HTTP_POST, [this]() { handleToggle(); });
  server.on("/api/password", HTTP_POST, [this]() { handlePassword(); });
  server.on("/wifi", HTTP_GET, [this]() { handleWiFiPage(); });
  server.on("/api/wifi", HTTP_GET, [this]() { handleWiFiList(); });
  server.on("/api/wifi", HTTP_POST, [this]() { handleWiFiAdd(); });
  server.onNotFound([this]() {
    if (server.method() == HTTP_OPTIONS) {
      sendCors();
      server.send(204);
      return;
    }
    server.send(404, "application/json", "{\"error\":\"not found\"}");
  });
}

void SmartHomeWebServer::sendCors() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET,POST,OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void SmartHomeWebServer::handleRoot() {
  server.send_P(200, "text/html", DASHBOARD_HTML);
}

void SmartHomeWebServer::handleWiFiPage() {
  server.send_P(200, "text/html", WIFI_HTML);
}

void SmartHomeWebServer::handleLogin() {
  sendCors();
  JsonDocument doc;
  deserializeJson(doc, server.arg("plain"));
  String username = doc["username"] | "";
  String password = doc["password"] | "";
  if (!authManager.login(username, password)) {
    server.send(401, "application/json", "{\"ok\":false}");
    return;
  }
  server.send(200, "application/json", "{\"ok\":true}");
}

void SmartHomeWebServer::handleDevices() {
  sendCors();
  server.send(200, "application/json", deviceManager.toJson());
}

void SmartHomeWebServer::handleToggle() {
  sendCors();
  JsonDocument doc;
  deserializeJson(doc, server.arg("plain"));
  String id = doc["id"] | "";
  bool state = doc["state"] | false;
  if (!deviceManager.updateState(id, state)) {
    server.send(404, "application/json", "{\"ok\":false}");
    return;
  }
  firebaseManager.setDeviceState(id, state);
  server.send(200, "application/json", "{\"ok\":true}");
}

void SmartHomeWebServer::handlePassword() {
  sendCors();
  JsonDocument doc;
  deserializeJson(doc, server.arg("plain"));
  String username = doc["username"] | "";
  String oldPassword = doc["oldPassword"] | "";
  String newPassword = doc["newPassword"] | "";
  if (!authManager.login(username, oldPassword) || newPassword.length() < 4) {
    server.send(401, "application/json", "{\"ok\":false}");
    return;
  }
  authManager.changePassword(newPassword);
  server.send(200, "application/json", "{\"ok\":true}");
}

void SmartHomeWebServer::handleWiFiList() {
  sendCors();
  JsonDocument root;
  JsonArray extra = root["extra"].to<JsonArray>();
  JsonDocument saved;
  deserializeJson(saved, preferencesManager.getWiFiJson());
  if (saved.is<JsonArray>()) {
    for (JsonObjectConst item : saved.as<JsonArrayConst>()) {
      JsonObject obj = extra.add<JsonObject>();
      obj["ssid"] = item["ssid"] | "";
    }
  }
  String out;
  serializeJson(root, out);
  server.send(200, "application/json", out);
}

void SmartHomeWebServer::handleWiFiAdd() {
  sendCors();
  JsonDocument request;
  if (deserializeJson(request, server.arg("plain"))) {
    server.send(400, "application/json", "{\"ok\":false}");
    return;
  }

  String ssid = request["ssid"] | "";
  String password = request["password"] | "";
  ssid.trim();
  if (ssid.length() == 0 || password.length() == 0) {
    server.send(400, "application/json", "{\"ok\":false}");
    return;
  }

  JsonDocument saved;
  deserializeJson(saved, preferencesManager.getWiFiJson());
  JsonArray networks = saved.is<JsonArray>() ? saved.as<JsonArray>() : saved.to<JsonArray>();

  bool updated = false;
  for (JsonObject item : networks) {
    String savedSsid = item["ssid"] | "";
    if (savedSsid == ssid) {
      item["password"] = password;
      updated = true;
      break;
    }
  }
  if (!updated) {
    JsonObject item = networks.add<JsonObject>();
    item["ssid"] = ssid;
    item["password"] = password;
  }

  String out;
  serializeJson(networks, out);
  preferencesManager.setWiFiJson(out);
  server.send(200, "application/json", "{\"ok\":true}");
}
