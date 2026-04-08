// Configurazione
const FILE = 4;
const POSTAZIONI = 15;
const COSTI_BASE = [20, 15, 12, 10]; // fila 1-4

// Stato
const occupata = Array(FILE).fill(null).map(() => Array(POSTAZIONI).fill(false));
const costi = Array(FILE).fill(null).map(() => Array(POSTAZIONI).fill(0));

// DOM
const grigliaEl = document.getElementById('griglia');
const libereEl = document.getElementById('libere');
const guadagnoEl = document.getElementById('guadagno');
const form = document.getElementById('formPrenota');
const btnPulisci = document.getElementById('btnPulisci');

// Inizializza griglia
function initGriglia() {
  grigliaEl.innerHTML = '';
  for (let f = 0; f < FILE; f++) {
    // Etichetta fila
    const label = document.createElement('div');
    label.className = 'fila-label';
    label.textContent = `FILA ${f+1}`;
    grigliaEl.appendChild(label);

    // 15 postazioni
    for (let p = 0; p < POSTAZIONI; p++) {
      const cella = document.createElement('div');
      cella.className = 'ombrellone free';
      cella.dataset.fila = f;
      cella.dataset.pos = p;
      cella.textContent = `[${f+1}-${p+1}]`;
      grigliaEl.appendChild(cella);
    }
  }
}

// Aggiorna statistiche e colori
function aggiornaUI() {
  let libere = 0;
  let totale = 0;
  const celle = grigliaEl.querySelectorAll('.ombrellone');
  celle.forEach(cella => {
    const f = parseInt(cella.dataset.fila);
    const p = parseInt(cella.dataset.pos);
    if (occupata[f][p]) {
      cella.classList.remove('free');
      cella.classList.add('occupied');
      cella.title = `Occupato - Costo: €${costi[f][p]}`;
      totale += costi[f][p];
    } else {
      cella.classList.remove('occupied');
      cella.classList.add('free');
      cella.title = 'Libero';
      libere++;
    }
  });
  libereEl.textContent = libere;
  guadagnoEl.textContent = `${totale} €`;
}

// Prenotazione
form.addEventListener('submit', e => {
  e.preventDefault();
  const fila = parseInt(document.getElementById('fila').value) - 1;
  const pos = parseInt(document.getElementById('posizione').value) - 1;
  const lettini = parseInt(document.getElementById('lettini').value) || 0;

  if (fila < 0 || fila >= FILE || pos < 0 || pos >= POSTAZIONI) {
    alert('Fila o posizione non valida.');
    return;
  }

  if (occupata[fila][pos]) {
    alert('Postazione già prenotata! Scegli un\'altra.');
    return;
  }

  const costoBase = COSTI_BASE[fila];
  const totale = costoBase + lettini * 5;
  occupata[fila][pos] = true;
  costi[fila][pos] = totale;

  document.getElementById('formPrenota').reset();
  aggiornaUI();

  alert(`Prenotazione confermata! Costo: €${totale}`);
});

// Pulisci tutto
btnPulisci.addEventListener('click', () => {
  if (confirm('Sei sicuro di voler liberare TUTTE le postazioni? Questa azione cancella tutti i dati.')) {
    for (let f = 0; f < FILE; f++) {
      for (let p = 0; p < POSTAZIONI; p++) {
        occupata[f][p] = false;
        costi[f][p] = 0;
      }
    }
    aggiornaUI();
    alert('Tutte le postazioni sono state liberate.');
  }
});

// Start
initGriglia();
aggiornaUI();
