// Uno stabilimento balneare possiede 4 file di postazioni con 15 ombrelloni per ciascuna fila. 
// ll costo dell'affitto giornaliero di una postazione varia a seconda della fila: 
// 20 euro in prima fila, 15 in seconda,12 in terza e 10 in quarta. 
// Ogni postazione ha due lettini, ma si può chiedere l'aggiunta di ulteriori lettini al prezzo di 5 euro l'uno.
// Realizza un programma per gestire le postazioni del lido, inserendo le funzioni per:
// > prenotare una postazione, specificando la fila e il numero totale di lettini richiesti; 
// > liberare tutte le postazioni a fine giornata; 
// > visualizzare a video il numero di postazioni libere in ciascuna fila; 
// > calcolare il totale in euro guadagnato dal gestore del lido;

#include <iostream>
#define F 4
#define P 15
#define P1 20
#define P2 15
#define P3 12
#define P4 10
using namespace std;

void prenotare(int omb[][F][P]);
void pulire(int omb[][F][P]);
void visualizzare(int omb[][F][P]);
void guadagno(int omb[][F][P]);

int main() {
    int omb[2][F][P] = {0};
    int scelta = 0;
    do{
        cout << "\n--- GESTIONE POSTAZIONI ---\n\t1. Prenotare una postazione\n\t2. Liberare tutte le postazioni\n\t3. Visualizzare il numero di postazioni libere in ciascuna fila\n\t4. Calcolare il totale guadagnato dal gestore del lido\n\t0. Esci\n\nScelta: ";
        cin >> scelta;
        switch (scelta)
        {
        case 1:
            prenotare(omb); 
            break;
        case 2:
            pulire(omb);
            break;
        case 3:
            visualizzare(omb);
            break;
        case 4:
            guadagno(omb);
            break;
        case 0:
            cout << "Uscita in corso... Arrivederci!" << endl;
            break;
        default:
            break;
        }
    }while (scelta != 0);
    return 0;
}

void prenotare(int omb[][F][P]){
    int fila = 0, posizione = 0, lettini = 0, costo = 0;
    do{
        do{
            cout<< "Inserisci la fila (1-4): ";
            cin >> fila;
            cout << "Inserisci la posizione (1-15): ";
            cin >> posizione;
        } while (fila < 1 || fila > F || posizione < 1 || posizione > P);
        while (omb[0][fila - 1][posizione - 1] == 1){
            cout << "Postazione gia' prenotata. Scegli un'altra." << endl;
            cout<< "Inserisci la fila (1-4): ";
            cin >> fila;
            cout << "Inserisci la posizione (1-15): ";
            cin >> posizione;
        }
        omb[0][fila - 1][posizione - 1] = 1;
        cout << "Vuoi dei lettini aggiuntivi ai 2 base inclusi nell'ombrellone?: ";
        cin >> lettini;
        switch (fila) {
            case 1:
                costo = P1 + (lettini * 5);
                break;
            case 2:
                costo = P2 + (lettini * 5);
                break;
            case 3:
                costo = P3 + (lettini * 5);
                break;
            case 4:
                costo = P4 + (lettini * 5);
                break;
        }
        cout << "Il costo totale per la prenotazione e': " << costo << " euro." << endl;
        omb[1][fila - 1][posizione - 1] = costo;
    }while (costo == 0);
}

void pulire(int omb[][F][P]){
    for (int i = 0; i < F; i++) {
        for (int j = 0; j < P; j++) {
            omb[0][i][j] = 0;
            omb[1][i][j] = 0;
        }
    }
    cout << "Il bagnino ha cacciato tutti" << endl;
}

void visualizzare(int omb[][F][P]){
    int libere[F] = {0};
    for (int i = 0; i < F; i++) {
        for (int j = 0; j < P; j++) {
            if (omb[0][i][j] == 0) {
                libere[i]++;
            }
        }
    }
    cout << "Postazioni libere:\n";
    cout << "\t\t\t\t~ ~ ~ ~ ~ ~ ~ ~ ~ MARE ~ ~ ~ ~ ~ ~ ~ ~ ~\n";
    for (int i = 0; i < F; i++) {
        cout << endl << "Fila " << i + 1 << " libere " << libere[i] << " postazioni: ";
        for (int j = 0; j < P; j++) {
            if (omb[0][i][j] == 0) {
                cout << "[ ]";
            } else {
                cout << "[x]";
            }
        }
    }
    cout << endl;
}

void guadagno(int omb[][F][P]){
    int totale = 0;
    for (int i = 0; i < F; i++) {
        for (int j = 0; j < P; j++) {
            totale += omb[1][i][j];
        }
    }
    cout << "Il guadagno totale del lido e': " << totale << " euro." << endl;
}
