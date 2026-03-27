/*
 * Practica 1 - Arbol AVL 
 * >Debe subir el arvhivo dataset.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <list>

using namespace std;

//  LEER EL DATASET (UTF-16 LE)
vector<string> leerDataset(const string& nombreArchivo) {
    vector<string> todasLasPalabras;

    ifstream archivo(nombreArchivo, ios::binary);
    if (!archivo.is_open()) {
        cout << "[ERROR] No se pudo abrir: " << nombreArchivo << endl;
        return todasLasPalabras;
    }

    archivo.seekg(0, ios::end);
    size_t tamano = (size_t)archivo.tellg();
    archivo.seekg(0, ios::beg);

    vector<unsigned char> bytes(tamano);
    archivo.read(reinterpret_cast<char*>(bytes.data()), tamano);
    archivo.close();

    string palabraActual = "";
    bool esUTF16 = (tamano >= 2 && bytes[0] == 0xFF && bytes[1] == 0xFE);

    if (esUTF16) {
        for (size_t i = 2; i + 1 < tamano; i += 2) {
            unsigned char letra = bytes[i];
            if (letra == '\n' || letra == '\r') {
                if (!palabraActual.empty()) {
                    todasLasPalabras.push_back(palabraActual);
                    palabraActual = "";
                }
            } else if (letra != 0) {
                palabraActual += (char)letra;
            }
        }
    } else {
        for (size_t i = 0; i < tamano; i++) {
            char c = (char)bytes[i];
            if (c == '\n' || c == '\r') {
                if (!palabraActual.empty()) {
                    todasLasPalabras.push_back(palabraActual);
                    palabraActual = "";
                }
            } else {
                palabraActual += c;
            }
        }
    }

    if (!palabraActual.empty())
        todasLasPalabras.push_back(palabraActual);

    return todasLasPalabras;
}

//  ARBOL AVL
struct NodoAVL {
    string   palabra;
    NodoAVL* hijo_izquierdo;
    NodoAVL* hijo_derecho;
    int      altura;

    NodoAVL(string valor) {
        palabra          = valor;
        hijo_izquierdo   = nullptr;
        hijo_derecho     = nullptr;
        altura           = 1;
    }
};

int obtenerAltura(NodoAVL* nodo) {
    if (nodo == nullptr) return 0;
    return nodo->altura;
}

int factorBalance(NodoAVL* nodo) {
    if (nodo == nullptr) return 0;
    return obtenerAltura(nodo->hijo_izquierdo) - obtenerAltura(nodo->hijo_derecho);
}

void actualizarAltura(NodoAVL* nodo) {
    int altura_izq = obtenerAltura(nodo->hijo_izquierdo);
    int altura_der = obtenerAltura(nodo->hijo_derecho);
    nodo->altura   = 1 + max(altura_izq, altura_der);
}

NodoAVL* rotarDerecha(NodoAVL* raiz) {
    NodoAVL* nuevo_raiz  = raiz->hijo_izquierdo;
    NodoAVL* subArbol_T2 = nuevo_raiz->hijo_derecho;

    nuevo_raiz->hijo_derecho = raiz;
    raiz->hijo_izquierdo     = subArbol_T2;

    actualizarAltura(raiz);
    actualizarAltura(nuevo_raiz);
    return nuevo_raiz;
}

NodoAVL* rotarIzquierda(NodoAVL* raiz) {
    NodoAVL* nuevo_raiz  = raiz->hijo_derecho;
    NodoAVL* subArbol_T2 = nuevo_raiz->hijo_izquierdo;

    nuevo_raiz->hijo_izquierdo = raiz;
    raiz->hijo_derecho         = subArbol_T2;

    actualizarAltura(raiz);
    actualizarAltura(nuevo_raiz);
    return nuevo_raiz;
}

NodoAVL* insertarEnAVL(NodoAVL* nodo, const string& palabra) {
    if (nodo == nullptr)
        return new NodoAVL(palabra);

    if (palabra < nodo->palabra)
        nodo->hijo_izquierdo = insertarEnAVL(nodo->hijo_izquierdo, palabra);
    else if (palabra > nodo->palabra)
        nodo->hijo_derecho   = insertarEnAVL(nodo->hijo_derecho, palabra);
    else
        return nodo;

    actualizarAltura(nodo);
    int balance = factorBalance(nodo);

    // Caso 1: Izquierda-Izquierda
    if (balance > 1 && palabra < nodo->hijo_izquierdo->palabra)
        return rotarDerecha(nodo);

    // Caso 2: Derecha-Derecha
    if (balance < -1 && palabra > nodo->hijo_derecho->palabra)
        return rotarIzquierda(nodo);

    // Caso 3: Izquierda-Derecha
    if (balance > 1 && palabra > nodo->hijo_izquierdo->palabra) {
        nodo->hijo_izquierdo = rotarIzquierda(nodo->hijo_izquierdo);
        return rotarDerecha(nodo);
    }

    // Caso 4: Derecha-Izquierda
    if (balance < -1 && palabra < nodo->hijo_derecho->palabra) {
        nodo->hijo_derecho = rotarDerecha(nodo->hijo_derecho);
        return rotarIzquierda(nodo);
    }

    return nodo;
}

void recorridoInorden(NodoAVL* nodo, list<string>& resultado) {
    if (nodo == nullptr) return;
    recorridoInorden(nodo->hijo_izquierdo, resultado);
    resultado.push_back(nodo->palabra);
    recorridoInorden(nodo->hijo_derecho, resultado);
}

void liberarArbol(NodoAVL* nodo) {
    if (nodo == nullptr) return;
    liberarArbol(nodo->hijo_izquierdo);
    liberarArbol(nodo->hijo_derecho);
    delete nodo;
}

//  GUARDAR RESULTADO
void guardarResultadoLista(const list<string>& palabras, const string& nombreArchivo) {
    ofstream archivo(nombreArchivo);
    for (const string& pal : palabras)
        archivo << pal << "\n";
    archivo.close();
}

//  MAIN
int main() {
    cout << "-------------------------------------------" << endl;
    cout << " ARBOL AVL - Ordenamiento de 100.000 palabras" << endl;
    cout << "-------------------------------------------" << endl;

    // Leer dataset
    cout << "\n[INFO] Leyendo dataset.txt..." << endl;
    vector<string> palabrasOriginales = leerDataset("dataset.txt");

    if (palabrasOriginales.empty()) {
        cout << "[ERROR] No se cargaron palabras." << endl;
        return 1;
    }
    cout << "  -> " << palabrasOriginales.size() << " palabras cargadas." << endl;

    // Insertar y ordenar
    cout << "\n[INFO] Insertando palabras en el Arbol AVL..." << endl;
    cout << "  (Esto puede tardar un poco mas que los otros algoritmos...)" << endl;

    NodoAVL* raiz_avl = nullptr;

    auto inicio = chrono::high_resolution_clock::now();

    for (const string& pal : palabrasOriginales)
        raiz_avl = insertarEnAVL(raiz_avl, pal);

    list<string> resultado_avl;
    recorridoInorden(raiz_avl, resultado_avl);

    auto fin = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> duracion = fin - inicio;
    double tiempo_ms = duracion.count();

    // Resultados
    cout << "\n-------------------------------------------" << endl;
    cout << "  RESULTADOS" << endl;
    cout << "-------------------------------------------" << endl;
    cout << "  Tiempo de ejecucion : " << tiempo_ms << " ms" << endl;

    // Memoria
    long long bytesNodo    = sizeof(NodoAVL);
    long long cantidadNodos = (long long)resultado_avl.size();
    long long bytesStrings = 0;
    for (const string& pal : palabrasOriginales)
        bytesStrings += (long long)pal.capacity();
    long long bytesTotal = (bytesNodo * cantidadNodos) + bytesStrings;

    cout << "  sizeof(NodoAVL)     : " << bytesNodo << " bytes por nodo" << endl;
    cout << "  Nodos insertados    : " << cantidadNodos << endl;
    cout << "  Memoria estimada    : " << bytesTotal / 1024 << " KB (~"
         << bytesTotal / (1024 * 1024) << " MB)" << endl;
    cout << "  Complejidad         : O(n log n) insercion + O(n) inorden" << endl;
    cout << "  Estructura extra    : list<string> para el resultado del inorden" << endl;

    // Muestra
    cout << "\n  Primeras 5 palabras: ";
    int cont = 0;
    for (const string& pal : resultado_avl) {
        if (cont >= 5) break;
        cout << pal << "  ";
        cont++;
    }
    cout << endl;

    // Guardar
    guardarResultadoLista(resultado_avl, "resultado_avl.txt");
    cout << "\n  -> Resultado guardado en 'resultado_avl.txt'" << endl;
    cout << "-------------------------------------------" << endl;

    liberarArbol(raiz_avl);
    return 0;
}
