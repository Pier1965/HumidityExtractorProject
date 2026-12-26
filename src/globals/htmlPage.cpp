#include "project.h" 
#include <pgmspace.h>
#include "globals/htmlPage.h"
//
const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="it">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP32 - Gestore Ventilazione Garage</title>
<style>
body {
  font-family: sans-serif;
  max-width: 420px;
  margin: 30px auto;
  padding: 0 15px;
  background: #f2f2f2;
}
section {
  background: white;
  padding: 20px;
  margin-bottom: 16px;
  border-radius: 12px;
}
button, input {
  font-size: 17px;
  padding: 10px;
  margin-top: 8px;
  width: 100%;
  box-sizing: border-box;
}
#clock { font-size: 25px; font-weight: bold; }
</style>
</head>
<body>

<h2>ESP32 - Garage Ventilation Manager</h2>

<section>
  <h3>Orologio DS3231</h3>
  <div id="clock">Lettura...</div>

  <form action="/settime" method="POST">
    <label>Data e ora da impostare:</label>
    <input type="datetime-local" name="dt" step="1" required>
    <button type="submit">Imposta orologio</button>
  </form>
</section>

<section>
  <h3>Relè</h3>
  <p>Stato: <strong id="relay">...</strong></p>
</section>
<section>
  <h3>Umidità Assoluta 24h (g/kg)</h3>
  <canvas id="chart" width="380" height="200" style="width:100%; border:1px solid #ddd; background:#fff;"></canvas>
  <div style="font-size:12px; margin-top:5px; text-align:center;">
    <span style="color:red;">— Interna</span> &nbsp;&nbsp;
    <span style="color:blue;">— Esterna</span> &nbsp;&nbsp;
    <span style="background:rgba(0,180,0,0.3); padding:2px 5px;">Ventola ON</span>
  </div>
</section>
<section>
  <h3>Aggiornamento Firmware OTA</h3>
	<form method="POST" action="/update" enctype="multipart/form-data">
		<input type="file" name="update" accept=".bin" required>
		<button type="submit">Aggiorna Firmware</button>
	</form>
</section>
<!-- --------------------------------------------------- -->
<script>
async function refresh() {
  try {
    const r = await fetch('/status');
    const s = await r.json();
    document.getElementById('clock').textContent = s.datetime;
    document.getElementById('relay').textContent =
      s.relay ? 'ACCESO' : 'SPENTO';
  } catch(e) {}
}

async function loadChart() {
  try {
    const res = await fetch('/history');
    const json = await res.json();
    const data = json.data || [];
    //if (!data || data.length === 0) return;

    const cvs = document.getElementById('chart');
    const ctx = cvs.getContext('2d');
    const W = cvs.width, H = cvs.height;
    const pL = 30, pB = 25, pT = 15, pR = 10;
    const drawW = W - pL - pR;
    const drawH = H - pT - pB;

    ctx.clearRect(0, 0, W, H);

    // Scala Y: da 5 a 25 g/kg (oppure calcolata dai dati)
    const yMin = 5, yMax = 25;
    const toX = (idx) => pL + (idx / 143) * drawW;
    const toY = (val) => pT + ((yMax - val) / (yMax - yMin)) * drawH;

    // 1. Linee guida orizzontali (griglia)
    ctx.strokeStyle = '#eee';
    ctx.fillStyle = '#888';
    ctx.font = '10px sans-serif';
    for (let v = 5; v <= 25; v += 5) {
      const y = toY(v);
      ctx.beginPath(); ctx.moveTo(pL, y); ctx.lineTo(W - pR, y); ctx.stroke();
      ctx.fillText(v, 5, y + 3);
    }
		// Se non ci sono ancora dati, mostra una scritta al centro ed esci
    if (data.length === 0) {
      ctx.fillStyle = '#aaa';
      ctx.textAlign = 'center';
      ctx.font = '14px sans-serif';
      ctx.fillText('In attesa della prima lettura...', W / 2, H / 2);
      ctx.textAlign = 'left';
      return;
    }
    
    // 2. Barre della VENTOLA (se F == true)
    ctx.fillStyle = 'rgba(0, 200, 0, 0.25)';
    const barW = Math.max(2, drawW / 144);
    for (let i = 0; i < data.length; i++) {
      if (data[i].F) {
        ctx.fillRect(toX(i) - barW/2, pT, barW, drawH);
      }
    }

    // 3. Linea UA INTERNA (Rosso)
    ctx.strokeStyle = 'red';
    ctx.lineWidth = 2;
    ctx.beginPath();
    for (let i = 0; i < data.length; i++) {
      const x = toX(i), y = toY(data[i].i);
      if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
    }
    ctx.stroke();
    // Disegna pallini sui punti
    for (let i = 0; i < data.length; i++) {
      ctx.beginPath();
      ctx.arc(toX(i), toY(data[i].i), 2.5, 0, 2 * Math.PI);
      ctx.fill();
    }

    // 4. Linea UA ESTERNA (Blu)
    ctx.strokeStyle = 'blue';
    ctx.lineWidth = 2;
    ctx.beginPath();
    for (let i = 0; i < data.length; i++) {
      const x = toX(i), y = toY(data[i].e);
      if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
    }
    ctx.stroke();
    // Disegna pallini sui punti
    for (let i = 0; i < data.length; i++) {
      ctx.beginPath();
      ctx.arc(toX(i), toY(data[i].e), 2.5, 0, 2 * Math.PI);
      ctx.fill();
    }

    // 5. Etichette orarie ogni tanto sull'asse X
    ctx.fillStyle = '#666';
    ctx.font = '10px sans-serif';
    let lastX = -100; // Memorizza la posizione dell'ultima etichetta
    
    for (let i = 0; i < data.length; i++) {
      const x = toX(i);
      // Stampa solo se siamo distanti almeno 50 pixel dalla precedente
      if (x - lastX >= 50) {
        const txt = data[i].h + ':' + (data[i].m < 10 ? '0' : '') + data[i].m;
        ctx.fillText(txt, x - 12, H - 8);
        lastX = x; // Aggiorna l'ultima posizione
      }
    //const step = Math.max(1, Math.floor(data.length / 6)); // ~6 etichette
    //for (let i = 0; i < data.length; i += step) {
    //  const txt = data[i].h + ':' + (data[i].m < 10 ? '0' : '') + data[i].m;
    //  ctx.fillText(txt, toX(i) - 10, H - 8);
    //
    }
  } catch(e) {
    console.error(e);
  }
}

refresh();
setInterval(refresh, 1000);
loadChart();                   // <--- Avvia il primo disegno del grafico appena si apre la pagina
setInterval(loadChart, 60000); // <--- Ricarica il grafico ogni 60 secondi (1 minuto)
</script>

</body>
</html>
)rawliteral";

