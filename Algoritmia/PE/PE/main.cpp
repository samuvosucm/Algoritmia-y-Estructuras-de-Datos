// NOMBRE Y APELLIDOS 
// 

// Comentario general sobre la solucion,
// explicando como se resuelve el problema

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

struct sol {

	int sp, si, pp, pi;
	bool estrano;

};


sol estrano(const vector<int>& v, int i, int n) {
	//Caso Base
	if (i == n - 1) {
		int c = v[i];
		//Si par devuelve 1 en producto inpar y 0 en suma inpar y cifra en los demas
		if (c % 2 == 0)
			return { c, c, 0, 1, true };
		else
			return { 0, 1, c, c, true };
	}
	else {
		sol li, ld;
		int m = (i + n) / 2;
		li = estrano(v, i, m);
		ld = estrano(v, m, n);
		int sp, pp, si, pi;
		bool estrano = (li.sp + li.pi <= ld.pp + ld.si) && (li.estrano || ld.estrano);
		sp = li.sp + ld.sp;
		si = li.si + ld.si;
		pp = li.pp * ld.pp;
		pi = li.pi * ld.pi;
		return { sp, pp, si, pi, estrano };
	}

}

void resuelveCaso() {
	int n = 0;
	cin >> n;
	vector<int> v(n);
	for (int i = 0; i < n; i++)
		cin >> v[i];
	if (estrano(v, 0, n).estrano)
		cout << "SI\n";
	else
		cout << "NO\n";
}

int main() {
	// Para la entrada por fichero
#ifndef DOMJUDGE
	ifstream in("casos.txt");
	auto cinbuf = cin.rdbuf(in.rdbuf());
#endif

	int numCasos;
	cin >> numCasos;
	for (int i = 0; i < numCasos; ++i)
		resuelveCaso();

#ifndef DOMJUDGE 
	cin.rdbuf(cinbuf);
	system("PAUSE");
#endif

	return 0;
}
