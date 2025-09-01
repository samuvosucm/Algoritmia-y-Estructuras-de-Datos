//Samuel Pérez Vos

#include <iostream>
#include <fstream>
using namespace std;


void resuelveCaso() {
    
    int max, sigNum, numMax;

    cin >> sigNum;
    numMax = 1, max = sigNum;
    while (sigNum != 0) {

        cin >> sigNum;
        if (sigNum > max) {
            max = sigNum;
            numMax = 1;
        }
        else if (sigNum == max) {
            numMax++;
        }
    }

    cout << max << " " << numMax << "\n";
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