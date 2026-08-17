/**
 * @file dashboard_html.h
 * @brief Embedded dark-mode web dashboard UI for ByteBites stored in PROGMEM.
 * 
 * @author Gabriel Martin G. Guillergan (@gmguillergan)
 * @date August 3, 2026
 * @see https://github.com/gmguillergan/ByteBites
 */

#ifndef DASHBOARD_HTML_H
#define DASHBOARD_HTML_H

#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en" data-theme="dark">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>BYTEBITES // CANTEEN MANAGEMENT SYSTEM</title>
  <style>
    :root {
      --bg-color: #ffffff;
      --text-color: #000000;
      --border-color: #000000;
      --border-faint: #cccccc;
      --border-fainter: #e5e5e5;
      --text-muted: #555555;
      --modal-bg: rgba(255, 255, 255, 0.92);
      --danger-color: #e74c3c;
      --success-color: #27ae60;
      --theme-accent: #000000;
      --card-bg: #ffffff;
    }
    [data-theme="dark"] {
      --bg-color: #121212;
      --text-color: #ffffff;
      --border-color: #ffffff;
      --border-faint: #444444;
      --border-fainter: #222222;
      --text-muted: #aaaaaa;
      --modal-bg: rgba(18, 18, 18, 0.92);
      --danger-color: #fc5c65;
      --success-color: #2ecc71;
      --theme-accent: #ffffff;
      --card-bg: #1a1a1a;
    }
    html {
      font-size: 90%;
      background-color: var(--bg-color);
    }
    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
    }
    body {
      font-family: ui-monospace, SFMono-Regular, Menlo, Monaco, Consolas, "Liberation Mono", "Courier New", monospace;
      background-color: var(--bg-color);
      color: var(--text-color);
      min-height: 100vh;
      padding: 1.5rem;
      transition: background-color 0.3s, color 0.3s;
      display: flex;
      flex-direction: column;
      justify-content: space-between;
    }
    .container {
      max-width: 68rem;
      margin: 0 auto;
      width: 100%;
    }
    .card {
      background-color: var(--card-bg);
      border: 2px solid var(--border-color);
      padding: 1.5rem;
      position: relative;
    }
    .card-shadow {
      box-shadow: 4px 4px 0px var(--border-color);
    }
    .header-card {
      border: 2px solid var(--border-color);
      padding: 1.5rem;
      margin-bottom: 1.5rem;
      display: flex;
      flex-wrap: wrap;
      justify-content: space-between;
      align-items: center;
      gap: 1rem;
      box-shadow: 4px 4px 0px var(--border-color);
    }
    .logo-title {
      font-size: 1.4rem;
      font-weight: bold;
      letter-spacing: -0.5px;
      text-transform: uppercase;
    }
    .subtitle {
      font-size: 0.8rem;
      color: var(--text-muted);
      margin-top: 0.25rem;
    }
    .controls-group {
      display: flex;
      align-items: center;
      gap: 0.75rem;
      flex-wrap: wrap;
    }
    .btn {
      background: none;
      border: 2px solid var(--border-color);
      color: var(--text-color);
      cursor: pointer;
      padding: 0.4rem 0.8rem;
      font-family: inherit;
      font-size: 0.85rem;
      font-weight: bold;
      border-radius: 4px;
      transition: all 0.2s;
      display: inline-flex;
      align-items: center;
      gap: 0.4rem;
      text-transform: uppercase;
    }
    .btn:hover {
      background-color: var(--text-color);
      color: var(--bg-color);
    }
    .btn-filled {
      background-color: var(--text-color);
      color: var(--bg-color);
    }
    .btn-filled:hover {
      background-color: var(--bg-color);
      color: var(--text-color);
    }
    .btn-danger {
      border-color: var(--danger-color);
      color: var(--danger-color);
    }
    .btn-danger:hover {
      background-color: var(--danger-color);
      color: #ffffff;
    }
    .btn-success {
      border-color: var(--success-color);
      color: var(--success-color);
    }
    .btn-success:hover {
      background-color: var(--success-color);
      color: #ffffff;
    }
    .status-badge {
      font-size: 0.75rem;
      font-weight: bold;
      padding: 0.15rem 0.5rem;
      border: 1px solid var(--border-color);
      border-radius: 4px;
      text-transform: uppercase;
    }
    .badge-vacant {
      border-color: var(--success-color);
      color: var(--success-color);
    }
    .badge-occupied {
      border-color: var(--danger-color);
      color: var(--danger-color);
    }
    .section-title {
      font-size: 1.1rem;
      font-weight: bold;
      text-transform: uppercase;
      margin-bottom: 1rem;
      display: flex;
      justify-content: space-between;
      align-items: center;
      border-bottom: 1px dashed var(--border-color);
      padding-bottom: 0.5rem;
    }
    .grid-8 {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(230px, 1fr));
      gap: 1rem;
      margin-bottom: 2rem;
    }
    .table-card {
      display: flex;
      flex-direction: column;
      justify-content: space-between;
      min-height: 140px;
    }
    .table-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 0.75rem;
    }
    .table-title {
      font-weight: bold;
      font-size: 1rem;
    }
    .info-row {
      display: flex;
      justify-content: space-between;
      margin-bottom: 0.4rem;
      font-size: 0.85rem;
    }
    .label {
      color: var(--text-muted);
    }
    .value {
      font-weight: bold;
    }
    .divider {
      border-top: 1px dashed var(--border-color);
      margin: 0.75rem 0;
    }
    .controls-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));
      gap: 1.5rem;
      margin-bottom: 2rem;
    }
    .control-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 0.75rem;
    }
    .angle-control-group {
      margin-top: 0.5rem;
      display: flex;
      flex-direction: column;
      gap: 0.5rem;
    }
    .slider-row {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 0.5rem;
      font-size: 0.8rem;
    }
    .slider-row label {
      min-width: 100px;
      color: var(--text-muted);
    }
    .slider-row input[type="range"] {
      flex: 1;
      accent-color: var(--theme-accent);
      cursor: pointer;
    }
    .slider-val {
      min-width: 40px;
      text-align: right;
      font-weight: bold;
    }
    
    /* Modal */
    .modal {
      display: none;
      position: fixed;
      z-index: 100;
      left: 0;
      top: 0;
      width: 100%;
      height: 100%;
      background-color: var(--modal-bg);
      backdrop-filter: blur(4px);
      align-items: center;
      justify-content: center;
    }
    .modal-content {
      background-color: var(--bg-color);
      padding: 2rem;
      border: 2px solid var(--border-color);
      width: 90%;
      max-width: 420px;
      position: relative;
      box-shadow: 8px 8px 0px var(--border-color);
    }
    .close-modal {
      position: absolute;
      top: 0.75rem;
      right: 1rem;
      font-size: 1.4rem;
      font-weight: bold;
      cursor: pointer;
      color: var(--text-color);
      background: none;
      border: none;
      font-family: inherit;
    }
    .close-modal:hover {
      color: var(--danger-color);
    }
    .pax-grid {
      display: grid;
      grid-template-columns: repeat(4, 1fr);
      gap: 0.5rem;
      margin: 1.25rem 0;
    }
    .pax-btn {
      padding: 0.75rem;
      text-align: center;
      border: 2px solid var(--border-color);
      background: none;
      color: var(--text-color);
      font-family: inherit;
      font-weight: bold;
      font-size: 1.1rem;
      cursor: pointer;
      border-radius: 4px;
      transition: all 0.2s;
    }
    .pax-btn.active, .pax-btn:hover {
      background-color: var(--text-color);
      color: var(--bg-color);
    }
    .btn-group {
      display: flex;
      justify-content: flex-end;
      gap: 0.75rem;
      margin-top: 1.5rem;
    }

    /* Toast */
    .toast {
      position: fixed;
      bottom: 1.5rem;
      right: 1.5rem;
      z-index: 200;
      background-color: var(--bg-color);
      border: 2px solid var(--border-color);
      padding: 0.8rem 1.2rem;
      font-weight: bold;
      font-size: 0.85rem;
      box-shadow: 4px 4px 0px var(--border-color);
      display: none;
      transition: opacity 0.3s;
    }

    footer {
      text-align: center;
      font-size: 0.8rem;
      color: var(--text-muted);
      margin-top: 2rem;
      padding-top: 1rem;
      border-top: 1px dashed var(--border-color);
    }
  </style>
</head>
<body>

  <div class="container">
    <!-- Header -->
    <header class="header-card">
      <div>
        <div class="logo-title">BYTEBITES // CANTEEN</div>
        <div class="subtitle">GROUP #5 • ICT 12-01 CANTEEN AUTOMATION</div>
      </div>
      <div class="controls-group">
        <span class="status-badge" style="border-style: dashed;">IP: 10.12.1.5</span>
        <button class="btn" id="themeToggle" onclick="toggleTheme()">[THEME: DARK]</button>
        <button class="btn btn-filled" onclick="openReserveModal()">+ RESERVE TABLE</button>
      </div>
    </header>

    <!-- Table Occupancy Overview -->
    <section>
      <div class="section-title">
        <span>// TABLE OCCUPANCY STATUS</span>
        <div style="font-size: 0.8rem; font-weight: normal; display: flex; gap: 1rem;">
          <span style="color: var(--success-color);">[● AVAILABLE]</span>
          <span style="color: var(--danger-color);">[● OCCUPIED]</span>
        </div>
      </div>

      <div id="tableGrid" class="grid-8">
        <div class="card card-shadow" style="grid-column: 1 / -1; text-align: center; color: var(--text-muted);">
          Connecting to ByteBites ESP32 hardware...
        </div>
      </div>
    </section>

    <!-- Actuators Control Panel -->
    <section>
      <div class="section-title">// HARDWARE ACTUATORS</div>
      <div class="controls-grid">
        
        <!-- Waste Bin Control -->
        <div class="card card-shadow">
          <div class="control-header">
            <span style="font-weight: bold; text-transform: uppercase;">SMART WASTE BIN</span>
            <span id="binStatusBadge" class="status-badge">CLOSED</span>
          </div>
          <p style="font-size: 0.85rem; color: var(--text-muted); margin-bottom: 0.75rem;">
            Triggers Servo cover open window for 3s auto-close, or configure custom angles.
          </p>
          <div style="display: flex; gap: 0.5rem; justify-content: flex-end; margin-bottom: 0.75rem;">
            <button class="btn btn-success" onclick="triggerActuator('open_bin')">TRIGGER BIN</button>
            <button class="btn btn-danger" onclick="triggerActuator('close_bin')">CLOSE BIN</button>
          </div>

          <div class="divider"></div>

          <div style="font-size: 0.8rem; font-weight: bold; text-transform: uppercase; margin-bottom: 0.5rem;">
            // HC-SR04 ULTRASONIC SENSOR
          </div>

          <div class="angle-control-group">
            <div class="slider-row">
              <label>DISTANCE:</label>
              <span id="ultrasonicDistVal" class="value">-- cm</span>
              <span id="ultrasonicTriggerBadge" class="status-badge" style="font-size: 0.65rem; margin-left: auto;">STANDBY</span>
            </div>
          </div>
        </div>

        </div>

      </div>
    </section>

    <!-- Footer -->
    <footer>
      BYTEBITES CANTEEN SYSTEM // ESP32 STANDALONE ACCESS POINT // GROUP #5 ICT 12-01
    </footer>
  </div>

  <!-- Reservation Modal -->
  <div id="reserveModal" class="modal">
    <div class="modal-content">
      <button class="close-modal" onclick="closeReserveModal()">&times;</button>
      <div style="font-weight: bold; font-size: 1.1rem; text-transform: uppercase; border-bottom: 1px dashed var(--border-color); padding-bottom: 0.5rem; margin-bottom: 1rem;">
        // RESERVE A TABLE
      </div>
      <p style="font-size: 0.85rem; color: var(--text-muted);">Select group size (pax):</p>
      
      <div class="pax-grid">
        <button class="pax-btn active" data-pax="1" onclick="selectPax(1)">1</button>
        <button class="pax-btn" data-pax="2" onclick="selectPax(2)">2</button>
        <button class="pax-btn" data-pax="3" onclick="selectPax(3)">3</button>
        <button class="pax-btn" data-pax="4" onclick="selectPax(4)">4</button>
      </div>

      <div class="btn-group">
        <button class="btn" onclick="closeReserveModal()">CANCEL</button>
        <button class="btn btn-filled" onclick="submitReservation()">CONFIRM</button>
      </div>
    </div>
  </div>

  <!-- Toast Notification -->
  <div id="toast" class="toast">
    <span id="toastMsg">NOTIF MESSAGE</span>
  </div>

  <script>
    let selectedPax = 1;

    // Theme Switcher Logic
    function toggleTheme() {
      const htmlEl = document.documentElement;
      const currentTheme = htmlEl.getAttribute('data-theme') || 'dark';
      const newTheme = currentTheme === 'dark' ? 'light' : 'dark';
      htmlEl.setAttribute('data-theme', newTheme);
      document.getElementById('themeToggle').innerText = `[THEME: ${newTheme.toUpperCase()}]`;
      localStorage.setItem('theme', newTheme);
    }

    // Restore saved theme on load
    const savedTheme = localStorage.getItem('theme') || 'dark';
    document.documentElement.setAttribute('data-theme', savedTheme);
    document.getElementById('themeToggle').innerText = `[THEME: ${savedTheme.toUpperCase()}]`;

    // Toast Handler
    function showToast(msg, isError = false) {
      const toast = document.getElementById('toast');
      const toastMsg = document.getElementById('toastMsg');
      toastMsg.innerText = (isError ? '[!] ERROR: ' : '[✓] ') + msg;
      toast.style.borderColor = isError ? 'var(--danger-color)' : 'var(--border-color)';
      toast.style.display = 'block';
      setTimeout(() => {
        toast.style.display = 'none';
      }, 3000);
    }

    // Modal Control
    function openReserveModal() {
      selectPax(1);
      document.getElementById('reserveModal').style.display = 'flex';
    }

    function closeReserveModal() {
      document.getElementById('reserveModal').style.display = 'none';
    }

    function selectPax(val) {
      selectedPax = val;
      document.querySelectorAll('.pax-btn').forEach(btn => {
        if (parseInt(btn.getAttribute('data-pax')) === val) {
          btn.classList.add('active');
        } else {
          btn.classList.remove('active');
        }
      });
    }

    async function submitReservation() {
      closeReserveModal();
      try {
        const res = await fetch(`/api/reserve?pax=${selectedPax}`);
        const data = await res.json();
        if (data.status === 'success') {
          showToast(`Table ${data.assigned_table} Reserved for ${selectedPax} Pax!`);
          fetchStatus();
        } else {
          showToast(data.message || 'Reservation failed', true);
        }
      } catch (err) {
        showToast('Connection error to ESP32', true);
      }
    }

    async function clearTable(tableId) {
      try {
        const res = await fetch(`/api/clear?table=${tableId}`);
        const data = await res.json();
        if (data.status === 'success') {
          showToast(`Table ${tableId} is now Vacant.`);
          fetchStatus();
        } else {
          showToast('Failed to clear table', true);
        }
      } catch (err) {
        showToast('Error communicating with ESP32', true);
      }
    }

    async function triggerActuator(action) {
      try {
        const res = await fetch(`/api/actuator?action=${action}`);
        const data = await res.json();
        if (data.status === 'success') {
          if (action === 'open_bin') showToast('Waste Bin triggered (3s auto-close)');
          if (action === 'close_bin') showToast('Waste Bin closed');
          fetchStatus();
        }
      } catch (err) {
        showToast('Actuator trigger failed', true);
      }
    }

    // Dynamic Status Polling
    async function fetchStatus() {
      try {
        const res = await fetch('/api/status');
        const data = await res.json();
        renderTables(data.tables || []);
        
        // Update Bin Status
        const binBadge = document.getElementById('binStatusBadge');
        if (data.bin_open) {
          binBadge.className = 'status-badge badge-occupied';
          binBadge.innerText = 'OPEN';
        } else {
          binBadge.className = 'status-badge';
          binBadge.innerText = 'CLOSED';
        }

        // Sync Ultrasonic Sensor Distance
        if (data.ultrasonic_distance_cm !== undefined) {
          const distVal = document.getElementById('ultrasonicDistVal');
          const triggerBadge = document.getElementById('ultrasonicTriggerBadge');

          if (data.ultrasonic_distance_cm < 0) {
            distVal.innerText = 'Out of Range';
            triggerBadge.className = 'status-badge';
            triggerBadge.innerText = 'STANDBY';
          } else {
            const dist = data.ultrasonic_distance_cm.toFixed(1);
            distVal.innerText = `${dist} cm`;

            const thresh = data.ultrasonic_threshold_cm || 5;
            if (data.ultrasonic_distance_cm <= thresh) {
              triggerBadge.className = 'status-badge badge-occupied';
              triggerBadge.innerText = 'OBJECT DETECTED';
            } else {
              triggerBadge.className = 'status-badge badge-vacant';
              triggerBadge.innerText = 'CLEAR';
            }
          }
        }

      } catch (err) {
        console.error('Failed to poll status:', err);
      }
    }

    function renderTables(tables) {
      const grid = document.getElementById('tableGrid');
      const ledPins = [14, 18, 27, 26, 25, 32, 33, 17];
      
      grid.innerHTML = tables.map(t => {
        const isOccupied = t.status === 'occupied';
        const badgeClass = isOccupied ? 'badge-occupied' : 'badge-vacant';
        const statusText = isOccupied ? 'OCCUPIED' : 'AVAILABLE';

        return `
          <div class="card table-card card-shadow">
            <div>
              <div class="table-header">
                <span class="table-title">TABLE ${t.id}</span>
                <span class="status-badge ${badgeClass}">${statusText}</span>
              </div>
              
              <div class="info-row">
                <span class="label">CAPACITY:</span>
                <span class="value">${t.capacity} SEATS</span>
              </div>
              <div class="info-row">
                <span class="label">SEATED:</span>
                <span class="value">${isOccupied ? t.pax + ' PAX' : '0 PAX'}</span>
              </div>
              <div class="info-row">
                <span class="label">LED PIN:</span>
                <span class="value">GPIO ${ledPins[t.id - 1]}</span>
              </div>
            </div>

            <div class="divider"></div>

            <div style="display: flex; justify-content: flex-end;">
              ${isOccupied ? `
                <button class="btn btn-danger" onclick="clearTable(${t.id})">VACATE</button>
              ` : `
                <button class="btn btn-success" onclick="openReserveModal()">BOOK</button>
              `}
            </div>
          </div>
        `;
      }).join('');
    }

    // Poll status every 2 seconds
    fetchStatus();
    setInterval(fetchStatus, 2000);
  </script>
</body>
</html>
)rawliteral";

#endif // DASHBOARD_HTML_H
