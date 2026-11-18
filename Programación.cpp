#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;
struct Videojuego {
    int id;
    string nombre;
    string plataforma;
    string genero;
    float precio;
};

const string ARCHIVO_DATOS = "inventario.txt";

void cargarDesdeArchivo(vector<Videojuego>& inventario);
void guardarEnArchivo(const vector<Videojuego>& inventario);
void mostrarInventario(const vector<Videojuego>& inventario);
void agregarJuego(vector<Videojuego>& inventario);
void modificarJuego(vector<Videojuego>& inventario);
void borrarJuego(vector<Videojuego>& inventario);

int main() {
    vector<Videojuego> inventario;
    cargarDesdeArchivo(inventario);

    int opcion;
    do {
        cout << "\n=========================================\n";
        cout << "       INVENTARIO DE VIDEOJUEGOS\n";
        cout << "=========================================\n";
        cout << "1. Mostrar todos los juegos\n";
        cout << "2. Agregar un nuevo juego\n";
        cout << "3. Modificar un juego existente\n";
        cout << "4. Borrar un juego\n";
        cout << "5. Salir y guardar\n";
        cout << "Elija una opcion: ";
        if (!(cin >> opcion)) {
    cin.clear();
    cin.ignore(10000, '\n');
    opcion = 0;
} else {
    cin.ignore(10000, '\n');
}

        switch (opcion) {
            case 1:
                mostrarInventario(inventario);
                break;
            case 2:
                agregarJuego(inventario);
                guardarEnArchivo(inventario);
                break;
            case 3:
                modificarJuego(inventario);
                guardarEnArchivo(inventario);
                break;
            case 4:
                borrarJuego(inventario);
                guardarEnArchivo(inventario);
                break;
            case 5:
                cout << "\nSaliendo del programa. Datos guardados correctamente.\n";
                break;
            default:
                cout << "\nOpcion invalida. Intente de nuevo.\n";
        }
    } while (opcion != 5);

    return 0;
}

void cargarDesdeArchivo(vector<Videojuego>& inventario) {
    ifstream archivo(ARCHIVO_DATOS);
    if (!archivo.is_open()) {
        return;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) {
            continue;
        }

        stringstream ss(linea);
        string idStr, nombre, plataforma, genero, precioStr;

        if (getline(ss, idStr, ';') &&
            getline(ss, nombre, ';') &&
            getline(ss, plataforma, ';') &&
            getline(ss, genero, ';') &&
            getline(ss, precioStr, ';')) {

            try {
                Videojuego j;
                j.id = stoi(idStr);
                j.nombre = nombre;
                j.plataforma = plataforma;
                j.genero = genero;
                j.precio = stof(precioStr);
                if (nombre.empty()) continue;
                inventario.push_back(j);
            } catch (...) {
                continue;
            }
        }
    }
    archivo.close();
}

void guardarEnArchivo(const vector<Videojuego>& inventario) {
    ofstream archivo(ARCHIVO_DATOS);
    if (!archivo.is_open()) {
        cout << "\nError al abrir el archivo para guardar.\n";
        return;
    }

    for (const auto& j : inventario) {
        archivo << j.id << ";"
                << j.nombre << ";"
                << j.plataforma << ";"
                << j.genero << ";"
                << j.precio << ";\n";
    }
    archivo.close();
}

void mostrarInventario(const vector<Videojuego>& inventario) {
    if (inventario.empty()) {
        cout << "\nEl inventario esta vacio.\n";
        return;
    }

    cout << "\n-----------------------------------------\n";
    cout << "          LISTA DE VIDEOJUEGOS\n";
    cout << "-----------------------------------------\n";
    for (const auto& j : inventario) {
        cout << "ID: " << j.id << "\n";
        cout << "Nombre: " << j.nombre << "\n";
        cout << "Plataforma: " << j.plataforma << "\n";
        cout << "Genero: " << j.genero << "\n";
        cout << "Precio: $" << j.precio << "\n";
        cout << "-----------------------------------------\n";
    }
}

void agregarJuego(vector<Videojuego>& inventario) {
    Videojuego nuevo;
    cout << "\n--- AGREGAR NUEVO JUEGO ---\n";
    cout << "Ingrese ID numerico: ";
    if (!(cin >> nuevo.id)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nID invalido. No se agrego el juego.\n";
    return;
}
cin.ignore(10000, '\n');

    cout << "Ingrese nombre del juego: ";
    getline(cin, nuevo.nombre);

    cout << "Ingrese plataforma (ej: PC, PS5, Switch): ";
    getline(cin, nuevo.plataforma);

    cout << "Ingrese genero (ej: RPG, Shooter): ";
    getline(cin, nuevo.genero);

    cout << "Ingrese precio: $";
  if (!(cin >> nuevo.precio)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nPrecio invalido. No se agrego el juego.\n";
    return;
}

    inventario.push_back(nuevo);
    cout << "\nJuego agregado con exito.\n";
}

void modificarJuego(vector<Videojuego>& inventario) {
    if (inventario.empty()) {
        cout << "\nNo hay juegos para modificar.\n";
        return;
    }

    int idBuscado;
    cout << "\n--- MODIFICAR JUEGO ---\n";
    cout << "Ingrese el ID del juego que desea modificar: ";
    cin >> idBuscado;
    cin.ignore();

    bool encontrado = false;
    for (auto& j : inventario) {
        if (j.id == idBuscado) {
            cout << "Juego encontrado: " << j.nombre << "\n";
            cout << "Ingrese nuevo nombre: ";
            getline(cin, j.nombre);
            cout << "Ingrese nueva plataforma: ";
            getline(cin, j.plataforma);
            cout << "Ingrese nuevo genero: ";
            getline(cin, j.genero);
            cout << "Ingrese nuevo precio: $";
            cin >> j.precio;

            cout << "\nJuego modificado con exito.\n";
            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "\nNo se encontro ningun juego con el ID " << idBuscado << ".\n";
    }
}

void borrarJuego(vector<Videojuego>& inventario) {
    if (inventario.empty()) {
        cout << "\nNo hay juegos para borrar.\n";
        return;
    }

    int idBuscado;
    cout << "\n--- BORRAR JUEGO ---\n";
    cout << "Ingrese el ID del juego que desea eliminar: ";
    cin >> idBuscado;

    bool encontrado = false;
    for (auto it = inventario.begin(); it != inventario.end(); ++it) {
        if (it->id == idBuscado) {
            cout << "Eliminando a: " << it->nombre << "...\n";
            inventario.erase(it);
            cout << "\nJuego borrado con exito.\n";
            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "\nNo se encontro ningun juego con el ID " << idBuscado << ".\n";
    }
}