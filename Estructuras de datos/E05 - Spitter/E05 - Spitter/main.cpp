/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 *    Evaluación continua: Ejercicio "Spitter"
 * ---------------------------------------------------
 */


 /*
   Nombre y apellidos: _______________________________________
 */


 /*
   Utiliza las librerías de la STL en esta práctica.

   No te olvides del coste de las operaciones
 */


 // Añade los include que necesites
#include <iostream>
#include <cassert>
#include <fstream>
#include <string>
#include <utility>
#include <stdexcept>
#include <sstream>
#include <vector>


using namespace std;

#include <unordered_map>
#include <set>

class Spitter {
public:

    Spitter() { }

    // O(h log h)
    void nueva_publicacion(int id, const string& texto, const vector<string>& hashtags) {

        if (publicaciones.count(id)) // O (1)
            throw domain_error("Identificador duplicado");

        cronologia.push_front(id); // O(1)
        tSpitter spitter(texto, cronologia.begin()); //O(1)
        for (const string& h : hashtags) { // O(h)
            spitter.hashtags.insert(h); // O(log h)
            pop[h]++; // O(1)
        }

        publicaciones.insert({id, spitter});
    }
    
    // O(h)
    void borrar_publicacion(int id) {

        if (!publicaciones.count(id)) { // O(1)

            for (string h : publicaciones.at(id).hashtags) { // O(h)
                pop[h]--; // O(1)

                if (pop[h] == 0) // O(1)
                    pop.erase(h); // O(1)
            }

            cronologia.erase(publicaciones.at(id).pos); // O(1)
            publicaciones.erase(id); // O(1)
        }
    }

    
    // O(min(n, cronologia.size())
    vector<string> mas_recientes(int n) const {

        vector<string> result;
        auto it = cronologia.begin(); // O(1)
        int i = 0;

        while (i < n && it != cronologia.end()) { // O(min(n, cronologia.size())
            result.push_back(publicaciones.at(*it).texto); // O(1)
            it++;
            i++;
        }
        return result;
    }

    // O(h)
    vector<string> hashtags(int id) const {

        if (!publicaciones.count(id))
            throw domain_error("Publicacion no existente");

        vector<string> result;
        for (const string& h : publicaciones.at(id).hashtags) // O(h)
            result.push_back(h); // O(1)

        return result;
    }

    // O(log h)
    void anyadir_hashtag(int id, const string& hashtag) {

        if (!publicaciones.count(id))
            throw domain_error("Publicacion no existente");
        
        if (!publicaciones.at(id).hashtags.count(hashtag)) { // O(log h)
            publicaciones.at(id).hashtags.insert(hashtag); // O(log h)
            pop[hashtag]++; // O(1)
        }
    }

    // O(1)
    int popularidad(const string& hashtag) const {

        int n;

        if (!pop.count(hashtag))
            n = 0;
        else
            n = pop.at(hashtag);

        return n;
    }


private:
    
    struct tSpitter {

        string texto;
        set<string> hashtags;
        list<int>::iterator pos;

        tSpitter(string texto, list<int>::iterator pos) : texto(texto), pos(pos) {}
    };

    unordered_map<int, tSpitter> publicaciones;
    list<int> cronologia;
    unordered_map<string, int> pop;
};


// Función para tratar un caso de prueba
// Devuelve true si se ha procesado el caso de prueba
// o false si no se ha procesado porque se ha encontrado el
// fin de fichero
bool tratar_caso() {
    string instr;
    cin >> instr;

    if (cin.eof()) return false;

    Spitter spitter;

    while (instr != "FIN") {
        try {
            if (instr == "nueva_publicacion") {
                int id;
                string texto;
                vector<string> hts;
                string hts_text;
                cin >> id;
                cin.ignore(1);
                getline(cin, texto);
                getline(cin, hts_text);
                stringstream str(hts_text);
                string ht;
                while (str >> ht) {
                    hts.push_back(ht);
                }
                spitter.nueva_publicacion(id, texto, hts);
            }
            else if (instr == "borrar_publicacion") {
                int id; cin >> id;
                spitter.borrar_publicacion(id);
            }
            else if (instr == "mas_recientes") {
                int n; cin >> n;
                vector<string> pubs = spitter.mas_recientes(n);
                cout << "Las " << pubs.size() << " publicaciones mas recientes:\n";
                for (const string& p : spitter.mas_recientes(n)) {
                    cout << "   " << p << "\n";
                }
            }
            else if (instr == "hashtags") {
                int id; cin >> id;
                vector<string> hts = spitter.hashtags(id);
                bool primero = true;
                for (const string& ht : hts) {
                    cout << (!primero ? " " : "") << ht;
                    primero = false;
                }
                cout << "\n";
            }
            else if (instr == "anyadir_hashtag") {
                int id; string ht;
                cin >> id >> ht;
                spitter.anyadir_hashtag(id, ht);
            }
            else if (instr == "popularidad") {
                string ht; cin >> ht;
                cout << spitter.popularidad(ht) << "\n";
            }
            else {
                cout << "NO IMPLEMENTADO\n";
            }
        }
        catch (std::exception& e) {
            cout << "ERROR: " << e.what() << "\n";
        }


        cin >> instr;
    }

    cout << "---\n";

    return true;
}


int main() {
#ifndef DOMJUDGE
    std::ifstream in("sample.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (tratar_caso()) {}

#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
#endif
    return 0;
}

