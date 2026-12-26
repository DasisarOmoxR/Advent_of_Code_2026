#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>

using namespace std;

struct Punto { // contiene las coordenadas x e y de un punto
    int x;
    int y;
};

struct Nodo { // contiene la información de cada nodo con su nombre, tipo, coordenadas y dependencias
    string nombre;
    string tipo;

    Punto coordenadas;

    string dependencia1;
    string dependencia2;

    Punto desplazamiento;

    bool calculado = false;
};

int buscarNodo(const vector<Nodo>& nodos, const string& nombre) { // busca un nodo por su nombre
    for (int i = 0; i < nodos.size(); i++) {
        if (nodos[i].nombre == nombre) {
            return i;
        }
    }

    return -1;
}

Punto coords(int x, int y) { // calcula un punto a partir de sus coordenadas iniciales

    return {x, y};
}

Punto coords_desde(const Punto& punto, const Punto& desplazamiento) { // calcula un punto a partir de otro y un desplazamiento

    return {punto.x + desplazamiento.x, punto.y + desplazamiento.y};
}

Punto coords_entre(const Punto& a, const Punto& b) { // calcula el punto medio entre dos puntos

        return {(a.x + b.x) / 2,(a.y + b.y) / 2};
}

int main() {

    ifstream archivo("input.txt");

    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo." << endl;
        return 1;
    }

    vector<Nodo> nodos;
    string linea;

    while (getline(archivo, linea)) {  // fase 1 --> leer todas las instrucciones


        stringstream ss(linea);

        Nodo nuevo;

        string palabra1, palabra2, palabra3;

        ss >> nuevo.nombre >> palabra1;

        if (palabra1 == "is") {
            ss >> palabra2;

            if (palabra2 == "at") { // cuando el punto esta en una coordenada especifica
                nuevo.tipo = "at";

                char coma;
                ss >> nuevo.coordenadas.x >> coma >> nuevo.coordenadas.y;

                nuevo.calculado = true;
            }
            else if (palabra2 == "between") { // cuando el punto esta entre dos puntos
                nuevo.tipo = "between";

                ss >> nuevo.dependencia1 >> palabra3 >> nuevo.dependencia2;
            }
        }
        else {
            // En este caso palabra1 debería ser "is".
            // La lectura del desplazamiento se hace a continuación.
        }

        if (nuevo.tipo.empty()) { // reconocer las instrucciones "from"

            stringstream ss2(linea); // volvemos a leer la línea con un flujo nuevo


            string nombre, is, desplazamiento, from, referencia;

            ss2 >> nombre >> is >> desplazamiento >> from >> referencia;

            nuevo.nombre = nombre;
            nuevo.tipo = "from";
            nuevo.dependencia1 = referencia;

            char coma;
            stringstream desplazamientoSS(desplazamiento);

            desplazamientoSS >> nuevo.desplazamiento.x >> coma >> nuevo.desplazamiento.y;
        }

        nodos.push_back(nuevo);
    }

    archivo.close();

    bool progreso = true; // fase 2 --> resolver las dependencias


    while (progreso) {

        progreso = false;

        for (int i = 0; i < nodos.size(); i++) {

            if (nodos[i].calculado) {
                continue;
            }

            if (nodos[i].tipo == "from") {

                int pos = buscarNodo(nodos, nodos[i].dependencia1);

                if (pos != -1 && nodos[pos].calculado) {

                    nodos[i].coordenadas =
                        coords_desde(nodos[pos].coordenadas, nodos[i].desplazamiento);

                    nodos[i].calculado = true;
                    progreso = true;
                }
            }

            else if (nodos[i].tipo == "between") {

                int pos1 = buscarNodo(nodos, nodos[i].dependencia1);
                int pos2 = buscarNodo(nodos, nodos[i].dependencia2);

                if (pos1 != -1 && pos2 != -1 && nodos[pos1].calculado && nodos[pos2].calculado) {

                    nodos[i].coordenadas = coords_entre(nodos[pos1].coordenadas, nodos[pos2].coordenadas);

                    nodos[i].calculado = true;
                    progreso = true;
                }
            }
        }
    }

    int pala = buscarNodo(nodos, "SHOVEL");   // fase 3 --> buscar "SHOVEL" y mostrar sus coordenadas

    if (pala == -1) {
        cout << "No se ha encontrado SHOVEL." << endl;
    }
    else if (!nodos[pala].calculado) {
        cout << "No se han podido resolver sus coordenadas." << endl;
    }
    else {
        cout << "SHOVEL esta en: "<< nodos[pala].coordenadas.x << "," << nodos[pala].coordenadas.y << endl;
    }

    return 0;
}

