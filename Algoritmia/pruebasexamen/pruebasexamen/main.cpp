
// NOMBRE Y APELLIDOS

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

bool esSolucion(vector<int> const& jn, int const& n, int const& m) {

    bool b = true;

    for (int i = 0; i < n; i++) {

        if (jn[i] < m)
            b = false;
    }

    return b;
}

void resolver(vector<int> const& J, vector<int> const& N, vector<vector<int>> const& S, vector<int> jn, int const& n, int const& j, int const& m, int k, int& max, int sat)
{

    for (int niño = 0; niño < n; niño++) {

        jn[niño]++;
        sat += S[niño][k];

        if (N[niño] >= J[k]) {

            if (k == j - 1) {
                if (esSolucion(jn, n, m))
                    max = sat > max ? sat : max;
            }
            else
                resolver(J, N, S, jn, n, j, m, k + 1, max, sat);
        }

        jn[niño]--;
        sat -= S[niño][k];
    }
}


bool resuelveCaso() {

    int j, n, m;
    int max = 0;

    cin >> j >> n >> m;

    if (j == 0 && n == 0 && m == 0)
        return false;

    vector<int> J(j);
    for (int i = 0; i < j; i++)
        cin >> J[i];

    vector<int> N(n);
    for (int i = 0; i < n; i++)
        cin >> N[i];

    vector<vector<int>> S(n, vector<int>(j));
    for (int i = 0; i < n; i++) {
        for (int u = 0; u < j; u++)
            cin >> S[i][u];
    }

    vector<int> jn(n);

    resolver(J, N, S, jn, n, j, m, 0, max, 0);

    cout << max << "\n";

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