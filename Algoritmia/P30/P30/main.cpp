
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

bool esValida(vector<int>& res, int k, int h, int a, int r, int v, int na, int nr, int nv) {

    bool b = true;

    if (na > a || nr > r || nv > v)
        b = false;
    if ((res[k] == res[k - 1]) == 2)
        b = false;
    if (nv > na)
        b = false;

    return b;
}

void escribirSol(vector<int>& res) {

    for (int i = 0; i < res.size(); i++) {

        switch (res[i]) {           
        case 0: cout << "azul "; break;
        case 1: cout << "rojo "; break;
        case 2: cout << "verde "; break;
        }
    }
    cout << "\n";
}

void resolver(vector<int>& res, int h, int a, int r, int v, int k, int na, int nr, int nv, bool& existe) {

    for (int i = 0; i <= 2; i++) {

        res[k] = i;

        switch (res[k]) {
        case 0: na++; break;
        case 1: nr++; break;
        case 2: nv++; break;
        }

        if (esValida(res, k, h, a, r, v, na, nr, nv)) {
            if (k == h - 1) {
                if (nr > nv + na) {
                    escribirSol(res); 
                    existe = true;
                }
            }
            else {
                if (h - k - 1 > na + nv - nr && r > na + nv) {
                    resolver(res, h, a, r, v, k + 1, na, nr, nv, existe);
                }
            }
        }
            switch (res[k]) {
            case 0: na--; break;
            case 1: nr--; break;
            case 2: nv--; break;

        }
    }
}       

bool resuelveCaso() {

    int altura, a, r, v;
    bool sol = false;

    cin >> altura >> a >> r >> v;
    if (altura == 0 && a == 0 && r == 0 && v == 0)
        return false;

    //Azul = 0, rojo = 1, verde = 2
    vector<int> res(altura);
    res[0] = 1;
    
    if (altura == 1) {
        cout << "rojo\n";
        sol = true;
    }
    else if (a + r + v < altura)
        cout << "SIN SOLUCION\n";
    else
        resolver(res, altura, a, r, v, 1, 0, 1, 0, sol);

    if (!sol)
        cout << "SIN SOLUCION\n\n";
    else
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