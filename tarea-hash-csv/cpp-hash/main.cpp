#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct Estudiante {
    int student_id;
    string full_name;
    string career;
    int semester;
    double gpa;
    int skill_score;
};

struct Nodo {
    Estudiante estudiante;
    Nodo* siguiente;
};

class HashTable {
private:
    static const int SIZE = 10;
    Nodo* tabla[SIZE];
    int totalElementos;
    int totalColisiones;

    int funcionHash(int id) {
        return id % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            tabla[i] = nullptr;
        }

        totalElementos = 0;
        totalColisiones = 0;
    }

    bool insertar(Estudiante e) {
        int indice = funcionHash(e.student_id);

        // Validar ID duplicado
        if (buscar(e.student_id) != nullptr) {
            cout << "Error: ya existe un estudiante con ese ID.\n";
            return false;
        }

        Nodo* nuevo = new Nodo;
        nuevo->estudiante = e;
        nuevo->siguiente = nullptr;

        // Si ya hay algo en el bucket, hay colision
        if (tabla[indice] != nullptr) {
            totalColisiones++;
        }

        // Insertar al inicio de la lista enlazada
        nuevo->siguiente = tabla[indice];
        tabla[indice] = nuevo;

        totalElementos++;

        cout << "Estudiante insertado correctamente en bucket " << indice << ".\n";
        return true;
    }

    Estudiante* buscar(int id) {
        int indice = funcionHash(id);
        Nodo* actual = tabla[indice];

        while (actual != nullptr) {
            if (actual->estudiante.student_id == id) {
                return &actual->estudiante;
            }

            actual = actual->siguiente;
        }

        return nullptr;
    }

    bool eliminar(int id) {
        int indice = funcionHash(id);
        Nodo* actual = tabla[indice];
        Nodo* anterior = nullptr;

        while (actual != nullptr) {
            if (actual->estudiante.student_id == id) {
                if (anterior == nullptr) {
                    tabla[indice] = actual->siguiente;
                } else {
                    anterior->siguiente = actual->siguiente;
                }

                delete actual;
                totalElementos--;

                cout << "Estudiante eliminado correctamente.\n";
                return true;
            }

            anterior = actual;
            actual = actual->siguiente;
        }

        cout << "No se encontro estudiante con ese ID.\n";
        return false;
    }

    void mostrarTabla() {
        cout << "\n--- CONTENIDO DE LA HASH TABLE ---\n";

        for (int i = 0; i < SIZE; i++) {
            cout << "Bucket [" << i << "]: ";

            Nodo* actual = tabla[i];

            if (actual == nullptr) {
                cout << "vacio";
            }

            while (actual != nullptr) {
                cout << "(" << actual->estudiante.student_id << ", "
                     << actual->estudiante.full_name << ") -> ";
                actual = actual->siguiente;
            }

            cout << "NULL\n";
        }
    }

    void mostrarEstadisticas() {
        cout << "\n--- ESTADISTICAS HASH ---\n";
        cout << "Total de estudiantes: " << totalElementos << endl;
        cout << "Total de buckets: " << SIZE << endl;
        cout << "Total de colisiones: " << totalColisiones << endl;
        cout << "Factor de carga: " << calcularFactorCarga() << endl;
    }

    float calcularFactorCarga() {
        return (float) totalElementos / SIZE;
    }

    // NUEVO: carga masiva desde archivo CSV
    void cargarDesdeCSV(const string& archivo) {
        ifstream file(archivo);

        if (!file.is_open()) {
            cout << "Error: no se pudo abrir el archivo " << archivo << ".\n";
            return;
        }

        string linea;
        getline(file, linea); // saltar encabezado

        int cargados = 0;

        while (getline(file, linea)) {
            if (linea.empty()) continue;

            stringstream ss(linea);
            string token;
            Estudiante e;

            getline(ss, token, ','); e.student_id  = stoi(token);
            getline(ss, e.full_name, ',');
            getline(ss, e.career, ',');
            getline(ss, token, ','); e.semester    = stoi(token);
            getline(ss, token, ','); e.gpa         = stod(token);
            getline(ss, token, ','); e.skill_score = stoi(token);

            if (insertar(e)) {
                cargados++;
            }
        }

        file.close();
        cout << "\nCarga completada: " << cargados << " estudiantes insertados desde CSV.\n";
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Nodo* actual = tabla[i];

            while (actual != nullptr) {
                Nodo* temp = actual;
                actual = actual->siguiente;
                delete temp;
            }
        }
    }
};

int main() {

    HashTable hash;

    // Carga masiva desde CSV
    cout << "\n--- Cargando estudiantes desde CSV ---\n";
    hash.cargarDesdeCSV("estudiantes.csv");

    hash.mostrarTabla();
    hash.mostrarEstadisticas();

    int opcion;

    do {
        cout << "\n========== MENU HASH TABLE ==========\n";
        cout << "  Nombre : Mynor Arias\n";
        cout << "  Carne  : 9941-24-18934 \n";
        cout << "1. Buscar estudiante por ID\n";
        cout << "2. Eliminar estudiante\n";
        cout << "3. Mostrar tabla hash\n";
        cout << "4. Mostrar estadisticas\n";
        cout << "5. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            int id;
            cout << "Ingrese ID: ";
            cin >> id;

            Estudiante* encontrado = hash.buscar(id);

            if (encontrado != nullptr) {
                cout << "Estudiante encontrado:\n";
                cout << "  ID          : " << encontrado->student_id << "\n";
                cout << "  Nombre      : " << encontrado->full_name << "\n";
                cout << "  Carrera     : " << encontrado->career << "\n";
                cout << "  Semestre    : " << encontrado->semester << "\n";
                cout << "  GPA         : " << encontrado->gpa << "\n";
                cout << "  Skill Score : " << encontrado->skill_score << "\n";
            } else {
                cout << "Estudiante no encontrado.\n";
            }
        }

        else if (opcion == 2) {
            int id;
            cout << "Ingrese ID a eliminar: ";
            cin >> id;
            hash.eliminar(id);
        }

        else if (opcion == 3) {
            hash.mostrarTabla();
        }

        else if (opcion == 4) {
            hash.mostrarEstadisticas();
        }

        else if (opcion == 5) {
            cout << "Saliendo del programa...\n";
        }

        else {
            cout << "Opcion invalida.\n";
        }

    } while (opcion != 5);

    return 0;
}
