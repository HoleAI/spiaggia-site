# 🏖️ Spiaggia Site

Software di gestione per stabilimento balneare: prenotazione postazioni, calcolo guadagni, visualizzazione mappa interattiva.

---

## 📋 Indice

- [Panoramica](#panoramica)
- [Struttura del progetto](#struttura-del-progetto)
- [File e funzionalità](#file-e-funzionalità)
- [Come usare](#come-usare)
- [Requisiti](#requisiti)
- [Sviluppo futuro](#sviluppo-futuro)

---

## 🎯 Panoramica

Questo progetto permette di gestire le postazioni di uno stabilimento balneare con:
- **4 file** di 15 ombrelloni ciascuna (60 postazioni totali)
- **Prenotazione** online o via terminale
- **Calcolo automatico** del costo in base alla fila e ai lettini aggiuntivi
- **Visualizzazione in tempo reale** delle postazioni libere/occupate
- **Interfaccia web responsive** + **applicazione C++** per la gestione offline

---

## 📁 Struttura del progetto

```
spiaggia_site/
├── index.html       # Interfaccia web principale
├── style.css        # Stile grafico a tema mare
├── script.js        # Logica interattiva frontend
├── Spiaggia.cpp     # Programma C++ per gestione terminale
└── Spiaggia.exe     # Binario compilato per Windows
```

---

## 📄 File e funzionalità

### 1. `index.html`

**Funzione:** Pagina HTML principale dell'applicazione web.

**Contenuto:**
- Titolo e descrizione
- Riquadro statistiche (postazioni libere, guadagno totale)
- Form per prenotare una postazione (fila, posizione, lettini aggiuntivi)
- Griglia visuale delle 60 postazioni (organizzate in 4 file da 15)
- Pulsante per liberare tutte le postazioni

**Tecnologie:** HTML5,viewport meta per responsività.

---

### 2. `style.css`

**Funzione:** Fogli di stile per l'interfaccia web.

**Caratteristiche:**
- Palette colori tema spiaggia: sabbia, mare, cielo, ombrellone
- Design pulito con CSS Grid per la griglia ombrelloni
- Responsive: su mobile la griglia diventa 5 colonne
- Effetti hover sugli ombrelloni liberi
- Variabili CSS (`--sand`, `--sea`, `--free`, `--occupied`) per Personalizzazione

**Elementi principali:**
- `.container` – contenitore centrato con ombra
- `.stat-box` – riquadri statistiche
- `.ombrellone` – cella singola ombrellone (libera/occupata)
- `.btn-danger` – pulsante rosso per reset

---

### 3. `script.js`

**Funzione:** Logica JavaScript per rendere interattiva la pagina web.

**Funzioni principali:**

| Funzione | Descrizione |
|----------|-------------|
| `initGriglia()` | Crea la griglia 4×15 di ombrelloni nella DOM |
| `aggiornaUI()` | Aggiorna colori, conteggi libere e guadagno totale in tempo reale |
| Prenotazione (`form.addEventListener`) | Valida input, segna postazione occupata, calcola costo (base + lettini), aggiorna UI |
| Pulisci tutto (`btnPulisci`) | Resetta tutti i dati (con conferma) |

**Stato in memoria:**
- `occupata[fila][pos]` – booleano (libera/occupata)
- `costi[fila][pos]` – intero (costo totale per quella postazione)

**Prezzi base:** Fila1=20€, Fila2=15€, Fila3=12€, Fila4=10€ + 5€/lettino extra.

---

### 4. `Spiaggia.cpp`

**Funzione:** Programma C++ per la gestione da terminale (senza interfaccia grafica).

**Struttura:**
```cpp
#define F 4           // file
#define P 15          // posizioni per fila
#define P1 20, P2 15, P3 12, P4 10  // prezzi per fila
```

**Array principale:**
```cpp
int omb[2][F][P] = {0};
// omb[0] – stato (0=libero, 1=occupato)
// omb[1] – costo accumulato per postazione
```

**Funzioni:**
| Funzione | Azione |
|----------|--------|
| `prenotare()` | Chiede fila+posizione+lettini, segna occupato, calcola costo |
| `pulire()` | Resetta tutto lo `[]` a 0 (libero) |
| `visualizzare()` | Stampa a video la mappa con `[ ]` liberi e `[x]` occupati |
| `guadagno()` | Somma tutti i costi e stampa il totale |

**Menu principale:** Ciclo `do-while` con scelta 1-4 o 0 per uscire.

---

### 5. `Spiaggia.exe`

**Funzione:** Binario compilato di `Spiaggia.cpp` per Windows (o Linux se compilato con `g++`).

**Compilazione (se necessario):**
```bash
g++ Spiaggia.cpp -o Spiaggia.exe
```
Oppure su Windows con MinGW/MSVC.

**Utilizzo:**  
Doppio click (Windows) o da terminale:
```bash
Spiaggia.exe
```

---

## 🚀 Come usare

### Interfaccia Web (consigliato)

1. Apri `index.html` nel browser
2. La griglia si carica automaticamente
3. Usa il form per prenotare:
   - Scegli fila (1-4)
   - Inserisci posizione (1-15)
   - Aggiungi lettini extra (opzionale, 5€ ciascuno)
4. Clicca "Prenota" → la postazione diventa rossa, aggiorna statistiche
5. Per resettare: "Libera tutte le postazioni"

**Nota:** I dati sono mantenuti solo in memoria (JavaScript). Ricaricando la pagina si perde lo stato.

---

### Programma C++ (terminale)

```bash
./Spiaggia.exe
```

Menu:
```
1 – Prenotare una postazione
2 – Liberare tutte le postazioni
3 – Visualizzare postazioni libere per fila
4 – Calcolare guadagno totale
0 – Esci
```

---

## ⚙️ Requisiti

### Per la versione web
- Browser moderno (Chrome, Firefox, Safari, Edge)
- Non serve server, è statico (apri il file direttamente)

### Per la versione C++
- Compilatore C++ (g++, clang, MSVC)
- Sistema operativo: Windows/Linux/macOS

---

## 🔮 Sviluppo futuro

**Possibili estensioni:**
- [ ] Salvataggio dati su file (JSON/CSV) per persistenza
- [ ] Login utenti e prenotazioni nominate
- [ ] Calendario Giorno/Mese/Anno
- [ ] Notifiche email/SMS per conferma prenotazione
- [ ] Backend Node.js/Python per gestire più stabilimenti
- [ ] Mobile app (React Native/Flutter)

---

## 📝 License

Progetto di esempio didattico. Liberamente modificabile.

---

*Creato da Giovanni Buco — 2026*
