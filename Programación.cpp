#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

struct Videojuego {
    int id;
    string nombre;
    string plataforma;
    string genero;
    float precio;
};

void mostrarInventario(Videojuego inventario[], int cantidad);
void agregarJuego(Videojuego inventario[], int &cantidad);
void modificarJuego(Videojuego inventario[], int cantidad);
void borrarJuego(Videojuego inventario[], int &cantidad);

int main() {
    Videojuego inventario[MAX];
    int cantidad = 0;
    int opcion;

    do {
        cout << "\n=== INVENTARIO DE VIDEOJUEGOS ===\n";
        cout << "1. Mostrar todos los juegos\n";
        cout << "2. Agregar un nuevo juego\n";
        cout << "3. Modificar un juego\n";
        cout << "4. Borrar un juego\n";
        cout << "5. Salir\n";
        cout << "Elija una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                mostrarInventario(inventario, cantidad);
                break;
            case 2:
                agregarJuego(inventario, cantidad);
                break;
            case 3:
                modificarJuego(inventario, cantidad);
                break;
            case 4:
                borrarJuego(inventario, cantidad);
                break;
            case 5:
                cout << "\nSaliendo del programa.\n";
                break;
            default:
                cout << "\nOpcion invalida. Intente de nuevo.\n";
        }
    } while (opcion != 5);

    return 0;
}

void mostrarInventario(Videojuego inventario[], int cantidad) {
    if (cantidad == 0) {
        cout << "\nEl inventario esta vacio.\n";
        return;
    }

    cout << "\n--- LISTA DE VIDEOJUEGOS ---\n";
    for (int i = 0; i < cantidad; i++) {
        cout << "ID: " << inventario[i].id << "\n";
        cout << "Nombre: " << inventario[i].nombre << "\n";
        cout << "Plataforma: " << inventario[i].plataforma << "\n";
        cout << "Genero: " << inventario[i].genero << "\n";
        cout << "Precio: $" << inventario[i].precio << "\n";
        cout << "---------------------------\n";
    }
}

void agregarJuego(Videojuego inventario[], int &cantidad) {
    if (cantidad == MAX) {
        cout << "\nEl inventario esta lleno.\n";
        return;
    }

    cout << "\n--- AGREGAR NUEVO JUEGO ---\n";
    cout << "Ingrese ID numerico: ";
    cin >> inventario[cantidad].id;
    cin.ignore();

    cout << "Ingrese nombre del juego: ";
    getline(cin, inventario[cantidad].nombre);

    cout << "Ingrese plataforma (ej: PC, PS5, Switch): ";
    getline(cin, inventario[cantidad].plataforma);

    cout << "Ingrese genero (ej: RPG, Shooter): ";
    getline(cin, inventario[cantidad].genero);

    cout << "Ingrese precio: $";
    cin >> inventario[cantidad].precio;

    cantidad++;
    cout << "\nJuego agregado con exito.\n";
}

void modificarJuego(Videojuego inventario[], int cantidad) {
    if (cantidad == 0) {
        cout << "\nNo hay juegos para modificar.\n";
        return;
    }

    int idBuscado;
    cout << "\n--- MODIFICAR JUEGO ---\n";
    cout << "Ingrese el ID del juego que desea modificar: ";
    cin >> idBuscado;
    cin.ignore();

    bool encontrado = false;
    for (int i = 0; i < cantidad; i++) {
        if (inventario[i].id == idBuscado) {
            cout << "Juego encontrado: " << inventario[i].nombre << "\n";

            cout << "Ingrese nuevo nombre: ";
            getline(cin, inventario[i].nombre);

            cout << "Ingrese nueva plataforma: ";
            getline(cin, inventario[i].plataforma);

            cout << "Ingrese nuevo genero: ";
            getline(cin, inventario[i].genero);

            cout << "Ingrese nuevo precio: $";
            cin >> inventario[i].precio;

            cout << "\nJuego modificado con exito.\n";
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "\nNo se encontro ningun juego con el ID " << idBuscado << ".\n";
    }
}

void borrarJuego(Videojuego inventario[], int &cantidad) {
    if (cantidad == 0) {
        cout << "\nNo hay juegos para borrar.\n";
        return;
    }

    int idBuscado;
    cout << "\n--- BORRAR JUEGO ---\n";
    cout << "Ingrese el ID del juego que desea eliminar: ";
    cin >> idBuscado;

    bool encontrado = false;
    for (int i = 0; i < cantidad; i++) {
        if (inventario[i].id == idBuscado) {
            cout << "Eliminando a: " << inventario[i].nombre << "...\n";

            for (int j = i; j < cantidad - 1; j++) {
                inventario[j] = inventario[j + 1];
            }

            cantidad--;
            cout << "\nJuego borrado con exito.\n";
            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "\nNo se encontro ningun juego con el ID " << idBuscado << ".\n";
    }
}
