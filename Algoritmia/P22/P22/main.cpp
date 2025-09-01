
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

int minimo(vector<int>& v, int i, int n) {

    if (i == n - 1)
        return v[i];
    else {

        int m = (i + n) / 2;

        if (v[m - 1] < v[m])
            return minimo(v, i, m);
        else
            return minimo(v, m, n);
    }
}

bool resuelveCaso() {

    int n;

    cin >> n;

    if (!std::cin)
        return false;

    vector<int> v(n);

    for (int i = 0; i < n; i++)
        cin >> v[i];

    cout << minimo(v, 0, n) << "\n";
    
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