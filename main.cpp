#include <iostream>
using namespace std;

struct Cliente {
    string nom;
    int saldo;
};

struct Transaccion {
    string tipo;
    string cliente1;
    string cliente2;
    int monto;
    int saldoFinal;
};

typedef struct Cliente Cliente;
typedef struct Transaccion Transaccion;

void menu() {
    cout << "MENU MI BANCO" << endl;
    cout << "1. Agregar cliente" << endl;
    cout << "2. Listar clientes" << endl;
    cout << "3. Consignar" << endl;
    cout << "4. Retirar" << endl;
    cout << "5. Totales" << endl;
    cout << "6. Prestamo" << endl;
    cout << "7. Transferir" << endl;
    cout << "8. Ver historial" << endl;
    cout << "0. Salir" << endl;
    return;
}

int main() {
    int opc, n = 0, suma, t = 0;
    Cliente banco[100];
    Transaccion historial[500];
    do {
        string nom, destino;
        int monto;
        menu();
        cout << "opcion: "; cin >> opc;
        switch( opc ) {
        case 1:
            cout << "Nombre= ";
            cin >> banco[n].nom;
            banco[n++].saldo = 0;
            break;
        case 2:
            for (int i = 0; i < n; i++) {
                cout << banco[i].nom << " " << banco[i].saldo << endl;
            }
            break;
        case 3:
            cout << "Nombre= "; cin >> nom;
            for (int i = 0; i < n; i++) {
                if (banco[i].nom == nom) {
                    cout << "Monto a consignar="; cin >> monto;
                    banco[i].saldo += monto;
                    // historial
                    historial[t++] = {"Consignar", nom, "-", monto, banco[i].saldo};
                }
            }
            break;
        case 4:
            cout << "Nombre= "; cin >> nom;
            for (int i = 0; i < n; i++) {
                if (banco[i].nom == nom) {
                    cout << "Monto a retirar="; cin >> monto;
                    if (monto > banco[i].saldo) {
                        cout << "Fondos insuficientes." << endl;
                    } else {
                        banco[i].saldo -= monto;
                        historial[t++] = {"Retirar", nom, "-", monto, banco[i].saldo};
                    }
                }
            }
            break;
        case 5:
            suma = 0;
            for (int i = 0; i < n; i++) {
                suma += banco[i].saldo;
            }
            cout << "El total de los saldos es: " << suma << endl;
            break;
        case 6:
            cout << "Nombre= "; cin >> nom;
            for (int i = 0; i < n; i++) {
                if (banco[i].nom == nom) {
                    cout << "Monto del prestamo="; cin >> monto;
                    if (monto > 0) {
                        banco[i].saldo += monto;
                        cout << "Prestamo otorgado. Nuevo saldo: " << banco[i].saldo << endl;
                        historial[t++] = {"Prestamo", nom, "-", monto, banco[i].saldo};
                    } else {
                        cout << "monto invalido." << endl;
                    }
                }
            }
            break;
        case 7: //
            cout << "Cliente origen= "; cin >> nom;
            cout << "Cliente destino= "; cin >> destino;
            cout << "Monto= "; cin >> monto;
            {
                int idxO = -1, idxD = -1;
                for (int i = 0; i < n; i++) {
                    if (banco[i].nom == nom) idxO = i;
                    if (banco[i].nom == destino) idxD = i;
                }
                if (idxO == -1 || idxD == -1) {
                    cout << "Cliente no encontrado." << endl;
                } else if (banco[idxO].saldo < monto) {
                    cout << "Fondos insuficientes." << endl;
                } else {
                    banco[idxO].saldo -= monto;
                    banco[idxD].saldo += monto;
                    cout << "Transferencia realizada." << endl;
                    historial[t++] = {"Transferir", nom, destino, monto, banco[idxO].saldo};
                }
            }
            break;
        case 8:
            if (t == 0) {
                cout << "No hay transacciones registradas." << endl;
            } else {
                for (int i = 0; i < t; i++) {
                    cout << historial[i].tipo
                         << "Cliente1: " << historial[i].cliente1
                         << "Cliente2: " << historial[i].cliente2
                         << "Monto: " << historial[i].monto
                         << "Saldo final: " << historial[i].saldoFinal << endl;
                }
            }
            break;
        }
    } while (opc != 0);

    return 0;
}
