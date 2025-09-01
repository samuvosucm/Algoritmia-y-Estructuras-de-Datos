
// NOMBRE Y APELLIDOS

#include <iostream>
#include <fstream>
using namespace std;

struct tRes {
    bool b;
    int n;
    int nD;
};

tRes sumDivisible(int n) {

    if (n < 10)
        return { true, n, 2 };
    else {
        int c = n % 10;
        tRes r = sumDivisible(n / 10);

        if (r.b) {
            int suma = r.n + c;
            return { suma % r.nD == 0, suma, r.nD + 1 };
        }
        else
            return { 0, false, 0 };
    }
}

bool resuelveCaso() {

    int n;
    //Leer caso de prueba: cin>>...
    cin >> n;

    if (n == 0)
        return false;


    //Resolver problema
    if (sumDivisible(n).b)
        cout << "SI\n";
    else
        cout << "NO\n";


    //Escribir resultado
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