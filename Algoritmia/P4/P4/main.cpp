// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;


int resuelve(const vector<string>& vec, int n, string nacionalidad) {

    bool encontrado = false;
    int i = n - 1;

    while (!encontrado && i >= 0) {

        if (nacionalidad == vec[i])
            encontrado = true;
        else
            i--;
    }

    return n - i;
}

bool resuelveCaso() {

    int n;
    string nacionalidad;

    cin >> n;
    if (n == 0)
        return false;

    cin >> nacionalidad;
    vector<string> vec(n);

    for (int i = 0; i < n; i++)
        cin >> vec[i];

    int sol = resuelve(vec, n, nacionalidad);

    if (sol == n + 1)
        cout << "NUNCA\n";
    else
        cout << sol << "\n";

    return true;
}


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