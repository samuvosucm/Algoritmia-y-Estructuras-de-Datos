
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;


pair<bool, int> degradado(vector<int>& imagen, int ini, int fin) {

    if (ini == fin - 1)
        return { true, imagen[ini] };
    else
    {
        int m = (ini + fin) / 2;

        pair<bool, int> izq = degradado(imagen, ini, m);
        pair<bool, int> der = degradado(imagen, m, fin);

        return { izq.first && der.first && izq.second < der.second, izq.second + der.second };
    }
}
    
bool resolver(vector<vector<int>>& imagen, int m) {

    bool b = true;
    int i = 0;
   
    while (b && i < imagen.size()) {

        b = degradado(imagen[i], 0, m).first;
        i++;
    }

    return b;
}

bool resuelveCaso() {

    int n, m;

    cin >> n;

    if (!std::cin)
        return false;

    cin >> m;

    vector<vector<int>> imagen(n, vector<int>(m));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            cin >> imagen[i][j];
    }

    cout << ((resolver(imagen, m)) ? "SI" : "NO") << "\n";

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