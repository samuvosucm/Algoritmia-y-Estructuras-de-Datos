//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

pair<bool, int> equidiagonal(vector<vector<int>>& v, int nx, int mx, int ny, int my){

    if (nx == mx - 1 && ny == my - 1)
        return  { true, v[ny][nx] };
    else {

        pair<bool, int> m1, m2, m3, m4;

        int mitadnx = nx / 2, mitadmx = mx / 2, mitadny = ny / 2, mitadmy = my / 2;

        m1 = equidiagonal(v, nx, mitadnx + mitadmx, ny, mitadny + mitadmy);
        m2 = equidiagonal(v, mitadnx + mitadmx, mx, ny, mitadny + mitadmy);
        m3 = equidiagonal(v, nx, mitadnx + mitadmx, mitadny + mitadmy, my);
        m4 = equidiagonal(v, mitadnx + mitadmx, mx, mitadny + mitadmy, my);

        int mitad1 = m1.second * m4.second, mitad2 = m2.second * m3.second;
        bool b = m1.first && m2.first && m3.first && m4.first && mitad1 == mitad2;

        return { b, mitad1};
    }


}

void resuelveCaso() {
   
    int n;

    cin >> n;

    vector<vector<int>> v(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cin >> v[i][j];
    }

    pair<bool, int> sol = equidiagonal(v, 0, n, 0, n);

    if (sol.first)
        cout << "SI " << sol.second << "\n";
    else
        cout << "NO\n";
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