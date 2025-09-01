//Samuel Pérez Vos

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

void resuelve(const vector<int>& vec, int& nValles, int& nPicos) {

    for (int i = 1; i < vec.size() - 1; i++) {

        if (vec[i - 1] < vec[i]) {
            if (vec[i + 1] < vec[i]) {

                nPicos++;
            }
        }
        else if (vec[i - 1] > vec[i]) {
            if (vec[i + 1] > vec[i]) {

                nValles++;
            }
        }
    }
}

void resuelveCaso() {
    
    int nTemp, nPicos = 0, nValles = 0;

    cin >> nTemp;

    vector<int> temps(nTemp);

    for (int i = 0; i < nTemp; i++) {

        cin >> temps[i];
    }

    resuelve(temps, nValles, nPicos);

    cout << nPicos << " " << nValles << "\n";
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