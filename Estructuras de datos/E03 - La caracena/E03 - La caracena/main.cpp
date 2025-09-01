/*
 * ---------------------------------------------------------------
 *                 ESTRUCTURAS DE DATOS - EXAMEN FINAL
 *                   CONVOCATORIA EXTRAORDINARIA
 * ---------------------------------------------------------------
 *                            Ejercicio 3
 * ---------------------------------------------------------------
 */


 // Nombre y apellidos: ________________________________________  

#include <iostream>
#include <fstream>
#include <cassert>
#include <vector>
#include <utility>
// Añade los #include que necesites
#include <queue>
#include <unordered_map>
#include <map>

using namespace std;


class Restaurante {
private:

    queue<pair<int, string>> pedidos;
    unordered_map<int, map<string, int>> mesas;
    
public:
    // ¡No olvides el coste de las operaciones!

    void nueva_mesa(int num) {

        if (mesas.count(num))
            throw domain_error("Mesa ocupada");

        mesas[num] = map<string, int>();
    }

    void nuevo_pedido(int mesa, string plato) {

        if (!mesas.count(mesa))
            throw domain_error("Mesa vacia");

        pedidos.push({ mesa, plato });
        mesas.at(mesa)[plato]++;
    }

    pair<int, string> servir() {

        bool servido = false;
        int i = 0;
        pair<int, string> pedido;
        while (!servido && i < pedidos.size()) {

            pedido = pedidos.front();

            if (mesas.at(pedido.first).count(pedido.second))
                servido = true;
            pedidos.pop();
            i++;

            mesas.at(pedido.first)[pedido.second]--;

            if (mesas.at(pedido.first)[pedido.second] == 0)
                mesas.at(pedido.first).erase(pedido.second);
        }
        return pedido;
    }

    vector<string> que_falta(int mesa) const {

        vector<string> result;

        auto it = mesas.at(mesa).begin();

        while (it != mesas.at(mesa).end()) {
            result.push_back(it->first);
            it++;
        }

        return result;
    }

    void cancelar_pedido(int mesa, const string& plato) {

        if (!mesas.count(mesa))
            throw domain_error("Mesa vacia");

        if (!mesas.at(mesa).count(plato))
            throw domain_error("No hay pedidos pendientes");

        mesas.at(mesa)[plato]--;

        if (mesas.at(mesa)[plato] == 0)
            mesas.at(mesa).erase(plato);
    }
};


//---------------------------------------------------------------
// No modificar nada por debajo de esta línea
// -------------------------------------------------------------


// Función que trata un caso de prueba.
bool tratar_caso() {
    Restaurante r;

    string operacion;
    cin >> operacion;

    if (cin.eof()) return false;

    while (operacion != "FIN") {
        try {
            if (operacion == "nueva_mesa") {
                int n; cin >> n;
                r.nueva_mesa(n);
            }
            else if (operacion == "nuevo_pedido") {
                int n; cin >> n;
                string p; cin >> p;
                r.nuevo_pedido(n, p);
            }
            else if (operacion == "cancelar_pedido") {
                int n; cin >> n;
                string p; cin >> p;
                r.cancelar_pedido(n, p);
            }
            else if (operacion == "servir") {
                pair<int, string> par = r.servir();
                cout << par.second << " " << par.first << "\n";
            }
            else if (operacion == "que_falta") {
                int n; cin >> n;
                vector<string> platos = r.que_falta(n);
                cout << "En la mesa " << n << " falta:\n";
                for (const string& p : platos) {
                    cout << "  " << p << "\n";
                }
            }
        }
        catch (exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }

        cin >> operacion;
    }

    cout << "---\n";

    return true;
} // tratar_caso

int main() {
#ifndef DOMJUDGE
    std::ifstream in("sample3.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (tratar_caso()) {}

#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
#endif

    return 0;
}