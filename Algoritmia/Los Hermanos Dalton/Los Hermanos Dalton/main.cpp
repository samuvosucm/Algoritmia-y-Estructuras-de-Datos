//Samuel Pérez Vos

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

bool resuelve(const vector<int>& personas, int n);
bool resuelveCaso();

int main() {

    // ajuste para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (resuelveCaso());

    // restablecimiento de cin
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("pause");
#endif
    return 0;
}

bool resuelve(const vector<int>& personas, int n) {

    bool DALTON = true;
    bool asciende;

    if (personas[0] < personas[1]) {
        asciende = true;
    }
    else if (personas[0] > personas[1]) {
        asciende = false;
    }
    else {
        DALTON = false;
    }

    for (int i = 1; i < n - 1 && DALTON; i++) {

        if ((asciende && personas[i] >= personas[i + 1]) || (!asciende && personas[i] <= personas[i + 1])) {

            DALTON = false;
        }
    }

    return DALTON;
}


bool resuelveCaso() {

    int numPersonas;
    bool DALTON = true;

    cin >> numPersonas;

    if (numPersonas == 0)
        return false;

    vector<int> personas(numPersonas);

    for (int i = 0; i < numPersonas; i++) {

        cin >> personas[i];
    }

    if (resuelve(personas, numPersonas)) {
        cout << "DALTON\n";
    }
    else {
        cout << "DESCONOCIDOS\n";
    }

    return true;
}