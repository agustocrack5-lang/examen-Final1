#include <iostream>
#include <cstdlib>
using namespace std;

class TresEnRaya {
private:
    char tablero[9];
    string jugador1;
    string jugador2;
    char simboloActual;

public:
    TresEnRaya(string j1, string j2) {
        jugador1 = j1;
        jugador2 = j2;

        for (int i = 0; i < 9; i++) {
            tablero[i] = ' ';
        }

        simboloActual = 'X';
    }
     void mostrarTablero() {
        for (int i = 0; i < 9; i++) {

            if (tablero[i] == ' ')
                cout << i + 1;
            else
                cout << tablero[i];

            if ((i + 1) % 3 != 0)
                cout << " | ";
            else if (i != 8)
                cout << "\n---------\n";
        }

        cout << endl;
    }
    bool colocarFicha(int posicion) {

        if (posicion < 1 || posicion > 9) {
            cout << "Error: posicion fuera de rango." << endl;
            return false;
        }

        if (tablero[posicion - 1] != ' ') {
            cout << "Error: posicion ocupada." << endl;
            return false;
        }

        tablero[posicion - 1] = simboloActual;

        if (simboloActual == 'X')
            simboloActual = 'O';
        else
            simboloActual = 'X';

        return true;
    }
    char verificarGanador() {

        int combinaciones[8][3] = {
            {0,1,2},
            {3,4,5},
            {6,7,8},
            {0,3,6},
            {1,4,7},
            {2,5,8},
            {0,4,8},
            {2,4,6}
        };

        for (int i = 0; i < 8; i++) {

            int a = combinaciones[i][0];
            int b = combinaciones[i][1];
            int c = combinaciones[i][2];

            if (tablero[a] != ' ' 
                &&tablero[a] == tablero[b] 
                &&tablero[b] == tablero[c]) {

                return tablero[a];
            }
        }

        return ' ';
    }

    bool tableroLleno() {

        for (int i = 0; i < 9; i++) {
            if (tablero[i] == ' ')
                return false;
        }

        return true;
    }

    void reiniciar() {

        for (int i = 0; i < 9; i++) {
            tablero[i] = ' ';
        }
    }

    void setSimboloActual(char simbolo) {
        simboloActual = simbolo;
    }

    char getSimboloActual() {
        return simboloActual;
    }

    string getJugador1() {
        return jugador1;
    }

    string getJugador2() {
        return jugador2;
    }
};

void actualizarPuntaje(int* ptrPuntaje) {
    (*ptrPuntaje)++;
}

int main() {
    
    srand(time(0));

    int puntaje1 = 0;
    int puntaje2 = 0;

    int opcion;

    string jugador1;
    string jugador2;

    cout << "Jugador 1: ";
    getline(cin, jugador1);

    cout << "Jugador 2: ";
    getline(cin, jugador2);

    TresEnRaya juego(jugador1, jugador2);

    do {

        cout << "\n=== TRES EN RAYA ===" << endl;
        cout << "1. Jugar" << endl;
        cout << "2. Ver puntajes" << endl;
        cout << "3. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {

            juego.reiniciar();

            int turno = rand() % 2;

            char simboloInicio;

            if (turno == 0) {
                simboloInicio = 'X';
                cout << jugador1 << " comienza." << endl;
            } else {
                simboloInicio = 'O';
                cout << jugador2 << " comienza." << endl;
            }

            juego.setSimboloActual(simboloInicio);

            char ganador = ' ';
            while (ganador == ' ' && !juego.tableroLleno()) {

                juego.mostrarTablero();

                int posicion;

                char simboloTurno = juego.getSimboloActual();

                if (simboloTurno == 'X')
                    cout << jugador1;
                else
                    cout << jugador2;

                cout << " (" << simboloTurno << ") elige posicion (1-9): ";
                cin >> posicion;

                bool valido = juego.colocarFicha(posicion);

                if (valido) {
                    ganador = juego.verificarGanador();
                }
            }
            
            juego.mostrarTablero();

            if (ganador == 'X') {

                cout << jugador1 << " GANA!" << endl;
                actualizarPuntaje(&puntaje1);

            } else if (ganador == 'O') {

                cout << jugador2 << " GANA!" << endl;
                actualizarPuntaje(&puntaje2);

            } else {

                cout << "Empate!" << endl;
            }

        } else if (opcion == 2) {
            cout << "\nPuntajes" << endl;
            cout << jugador1 << ": " << puntaje1 << endl;
            cout << jugador2 << ": " << puntaje2 << endl;

        } else if (opcion == 3) {

            cout << "Hasta luego!" << endl;

        } else {

            cout << "Opcion invalida." << endl;
        }

    } while (opcion != 3);

    return 0;
}