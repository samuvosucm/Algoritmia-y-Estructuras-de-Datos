/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */

 /*
   Indica el nombre y apellidos de los componentes del grupo
   ---------------------------------------------------------
   Componente 1:
   Componente 2:
 */


 // Añade los #include que necesites
#include <iostream>
#include <fstream>
#include <cassert>
#include <string>
#include <map>

using namespace std;

// En este ejercicio utilizamos la clase `map` de la librería estándar de C++, 
// en lugar de la clase MapTree vista en clase. La interfaz de `map` es casi
// la misma que la de `MapTree`. Consulta el FAQ de la práctica para ver las
// diferencias principales.

// También puedes ver la documentación de la clase `map` en:
// https://en.cppreference.com/w/cpp/container/map

struct instruccion {
	string tipo;
	string argumento;
};

// Define un tipo para representar los programas

using programa = map<int, instruccion>;

// Define un tipo para almacenar el valor de cada variable del programa

using memoria = map<string, int>;


// Función para ejecutar un programa.
//
// Recibe:
//    - El programa `p` a ejecutar
//    - Máximo número de instrucciones a ejecutar. Si se intenta ejecutar un número mayor
//      de instrucciones, se detiene la ejecución y se devuelve la memoria correspondiente
//      al estado del programa en el momento de detenerse.
//
// Devuelve un par con dos componentes:
//    - El estado de la memoria tras la ejecución del programa, bien sea porque se haya
//      ejecutado la última instrucción, o bien porque se haya alcanzado el límite de
//      instrucciones ejecutadas indicado por el parámetro `max_pasos`.  
//    - Un booleano que indique si se ha producido un error en la ejecución del programa
//      Devuelve `true` si se ha encontrado ejecutar una instrucción "GOTO n", donde n
//      es un número de instrucción que no se encuentra en el programa. Devuelve `false`
//      en caso contrario. Si el valor de esta componente es `true`, la primera componente
//      del par es irrelevante.

// Indica el coste, en el caso peor, de la función `ejecutar`, en función del tamaño
// del programa `p` y de `num_pasos`
pair<memoria, bool> ejecutar(const programa& p, int max_pasos) {
	
	memoria result;

	auto it = p.begin();
	int contador = 0;
	bool error = false;

	while (!error && contador < max_pasos && it != p.end()) {

		if (it->second.tipo == "GOTO") {

			auto destit = p.find(stoi(it->second.argumento));

			if (destit == p.end())
				error = true;
			else
				it = destit;
		}
		else {

			string var = it->second.argumento;
			result[var]++;
			it++;
		}
		contador++;
	}

	return { result, error };

}


// Introduce el código para tratar un caso de prueba. Devuelve true
// si se ha encontrado un caso de prueba en la entrada, o false si,
// en su lugar, se ha encontrado la marca de fin de fichero (EOF).
bool tratar_caso() {
	
	string cmd;
	cin >> cmd;

	while (!cin)
		return false;

	programa p;
	while (cmd != "BYE") {

		if (cmd == "RUN") {
			int n; 
			cin >> n;
			auto [m, e] = ejecutar(p, n);

			if (e)
				cout << "ERROR\n";
			else {
				for (auto& [n, v] : m)
					cout << n << " = " << v << "\n";
				cout << "OK\n";
			}
		}
		else {
			string ins, par;
			cin >> ins >> par;
			p[stoi(cmd)] = { ins, par };
		}

		cin >> cmd;
	}
	cout << "---\n";


	return true;
}


int main() {
	// Si estás ejecutando el programa en tu ordenador, las siguientes líneas
	// redirigiran cualquier lectura de cin al fichero 'sample.in'. Esto es
	// útil para no tener que teclear los casos de prueba por teclado cada vez
	// que ejecutas el programa.
	//
	// Si prefieres teclear los casos de prueba por teclado en tu ordenador,
	// comenta las líneas comprendidas entre los #ifndef y #endif
#ifndef DOMJUDGE
	std::ifstream in("sample.in");
	auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

	// Llamamos a `tratar_caso` hasta que se agoten los casos de prueba
	while (tratar_caso()) {}

	// Comenta esto también si has comentado lo anterior.
#ifndef DOMJUDGE
	std::cin.rdbuf(cinbuf);
#endif
	return 0;
}
