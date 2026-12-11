#include <iostream> // cin cout cerr
#include <vector> // Arreglos dinámicos
#include <unordered_map> // Tablas hash de par clave valor
#include <algorithm> // Partial sort, greater
#include <utility> // Agrupación de pares

using namespace std;

int main() {

    /* PASO 0: Declaración de variables */
    unordered_map<long long, int> freq;
    long long id;
    vector<pair<int, long long>> ranking;
    long long resultado = 1;


    /* PASO 1: Leemos todos los ID's que lleguen desde la entrada estándar y contamos su frecuencia. */
    while (cin >> id) {
        freq[id]++; // Si no existia el valor [id], se crea con 0 y se le suma 1, si ya existia, se le suma 1.
    }

    /* PASO 2: Comprobamos que haya un mínimo de 3 IDs */
    if (freq.size() < 3) {
        cerr << "Error: la lista debe contener al menos 3 IDs.\n";
        return 1;
    }

    /* PASO 3: Invertimos cada par a (frecuencia, id) para ordenar directamente por frecuencia */
    for (const pair<const long long, int>& entrada : freq) {
        ranking.emplace_back(entrada.second, entrada.first);
    }

    /* PASO 4: Partial sort solo ordena los primeros 3 elementos del vector ranking, de mayor a menor frecuencia. Como lo queremos de mayor a menor, usamos greater<pair<int, long long>>() como comparador. */
    partial_sort(ranking.begin(), ranking.begin() + 3, ranking.end(), greater<pair<int, long long>>());

    /* PASO 5: Imprimimos los resultados */
    cout << "================================" << endl;
    cout << "Top 3 IDs mas frecuentes: " << endl;
    for (int i = 0; i < 3; i++) {
        cout << "  " << (i + 1) << ". ID " << ranking[i].second << " -> " << ranking[i].first << " apariciones" << endl;
        resultado *= ranking[i].second;
    }
    cout << "Producto final: " << resultado << endl;
    cout << "================================" << endl;


    return 0;
} 