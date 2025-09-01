
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

void resolver(const vector<vector<int>>& vec, int n, int k, int suma) {

    for (int i = 0; i < n; i++) {

        suma += vec[i][k];

        if (k == n - 1)
            cout << suma << "\n";
        else
            resolver(vec, n, k + 1, suma);

        suma -= vec[i][k];

    }
}

bool resuelveCaso() {

    int n;

    cin >> n;
    
    if (n == 0)
        return false;

    vector<vector<int>> vec(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cin >> vec[i][j];
    }
    
    resolver(vec, n, 0, 0);

    cout << "\n";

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