/*
 * ---------------------------------------------------------------
 *                 ESTRUCTURAS DE DATOS - EXAMEN FINAL
 * ---------------------------------------------------------------
 *                            Ejercicio 3
 * ---------------------------------------------------------------
 *
 * IMPORTANTE: Para realizar este ejercicio solo es necesario
 * modificar el código contenido entre las etiquetas <answer>
 * y </answer>. Toda modificación fuera de esas etiquetas no se
 * tendrá en cuenta para la corrección.
 *
 * ---------------------------------------------------------------
 */

 //@ <answer>

 // Nombre y apellidos: ________________________________________  

 //@ </answer>

 //@ <answer>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
// Añade los #include que necesites
//@ </answer>
#include <unordered_map>
#include <map>

using namespace std;

//@ <answer>

// Implementa los métodos pedidos dentro de la clase.
// No te olvides del coste de cada método.

class Ferrovistan {
public:

    // O(1)
    void nueva_linea(const string& nombre) {

        if (lineas.count(nombre))
            throw domain_error("Linea existente");

        lineas[nombre] = map<int, string>();
    }

    void nueva_estacion(const string& linea, const string& nombre, int posicion) {

        if (!lineas.count(linea))
            throw domain_error("Linea no existente");

        if (estaciones.count(nombre) && estaciones.at(nombre).count(linea))
            throw domain_error("Estacion duplicada en linea");

        if (lineas.count(linea) && lineas.at(linea).count(posicion))
            throw domain_error("Posicion ocupadada");

        lineas.at(linea).insert({ posicion, nombre });
        estaciones[nombre].insert({ linea, posicion });
    }

    void eliminar_estacion(const string& estacion) {

        for (pair<string, int> linea : estaciones.at(estacion)) {
            lineas[linea.first].erase(linea.second);
        }
        estaciones.erase(estacion);
    }

    vector<string> lineas_de(const string& estacion) const {

        vector<string> result;

        for (pair<string, int> linea : estaciones.at(estacion))
            result.push_back(linea.first);

        return result;
    }


    string proxima_estacion(const string& linea, const string& estacion) const {

        if (!lineas.count(linea))
            throw domain_error("Linea no existente");

        if (estaciones.count(estacion) && estaciones.at(estacion).count(linea))
            throw domain_error("Estacion duplicada en linea");

        int pos = estaciones.at(estacion).at(linea);
        auto it = lineas.at(linea).find(pos);
       
        return (it++)->second;

    }

private:
    
    unordered_map<string, map<int, string>> lineas;
    unordered_map<string, map<string, int>> estaciones;
};



//---------------------------------------------------------------
// No modificar nada por debajo de esta línea
// -------------------------------------------------------------
//@ </answer>

bool tratar_caso() {
    Ferrovistan f;
    string operacion;
    cin >> operacion;

    if (cin.eof()) return false;

    while (operacion != "FIN") {
        try {
            if (operacion == "nueva_linea") {
                string nombre; cin >> nombre;
                f.nueva_linea(nombre);
            }
            else if (operacion == "nueva_estacion") {
                string linea; cin >> linea;
                string nombre; cin >> nombre;
                int posicion; cin >> posicion;
                f.nueva_estacion(linea, nombre, posicion);
            }
            else if (operacion == "eliminar_estacion") {
                string estacion; cin >> estacion;
                f.eliminar_estacion(estacion);
            }
            else if (operacion == "lineas_de") {
                string estacion; cin >> estacion;
                vector<string> lineas = f.lineas_de(estacion);
                cout << "Lineas de " << estacion << ":";
                for (const string& linea : lineas) {
                    cout << " " << linea;
                }
                cout << "\n";
            }
            else if (operacion == "proxima_estacion") {
                string linea; cin >> linea;
                string estacion; cin >> estacion;
                string proxima = f.proxima_estacion(linea, estacion);
                cout << proxima << "\n";
            }
        }
        catch (exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }
        cin >> operacion;
    }
    cout << "---\n";
    return true;
}


int main() {
#ifndef DOMJUDGE
    std::ifstream in("sample.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (tratar_caso()) {}

#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    // Descomentar si se trabaja en Windows
    // system("PAUSE");
#endif
    return 0;
}
