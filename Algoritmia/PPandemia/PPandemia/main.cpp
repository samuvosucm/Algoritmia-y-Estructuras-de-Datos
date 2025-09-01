//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

bool esValida(vector<vector<int>> proyectos, vector<int>& res, int suma, int proyecto, int k) {

    bool b = true;
    if (suma > proyectos[proyecto][1])
        b = false;
    else if (res[k] != -1)
        b = false;

    return b;
}

void sol(vector<vector<int>>& proyectos, vector<int> personas, vector<int>& res, vector<int> sueldos, const int& e, const int& p, int k, int suma, int& min, int sueldo) {

    for (int proyecto = 0; proyecto < p; proyecto++) {

        suma += personas[k];

        if (esValida(proyectos, res, suma, proyecto, k)) {

            res[k] = proyecto;
            sueldo += sueldos[proyecto] * personas[k];

            if ()

        }


    }
}



void resuelveCaso() {
    
    int e, p;
    int min = -1;

    cin >> e >> p;

    vector<int> personas(e);
    vector<vector<int>> necesidades(p, vector<int>(2));
    vector<int> sueldos(p);
    vector<int> res(e, -1);

    for (int i = 0; i < e; i++)
        cin >> personas[i];

    for (int i = 0; i < p; i++) {
        for (int j = 0; j < 2; j++)
            cin >> necesidades[i][j];
    }

    for (int i = 0; i < p; i++)
        cin >> sueldos[i];

    sol(necesidades, personas, res, sueldos, e, p, 0, 0, min, 0);

    cout << min << "\n";

}

int main() {
    // Para la entrada por fichero.
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif


    unsigned int numCasos;
    std::cin >> numCasos;
    // Resolvemos
    for (int i = 0; i < numCasos; ++i) {
        resuelveCaso();
    }


#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}