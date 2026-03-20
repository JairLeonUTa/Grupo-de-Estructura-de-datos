#include <iostream>
#include <string>

// estructura de nodos

template <typename T>
struct NodoS {
    T info;
    NodoS<T>* sig;
    NodoS(T valor) : info(valor), sig(NULL) {}
};

template <typename T>
struct NodoD {
    T info;
    NodoD<T> *sig, *ant;
    NodoD(T valor) : info(valor), sig(NULL), ant(NULL) {}
};

// lista enlazada simple

template <typename T>
class ListaSimple {
private:
    NodoS<T> *primero, *ultimo;

public:
    ListaSimple() : primero(NULL), ultimo(NULL) {}

    ~ListaSimple() {
        while (primero) {
            NodoS<T>* aux = primero;
            primero = primero->sig;
            delete aux;
        }
    }

    void insertarInicio(T valor) {
        NodoS<T>* nuevo = new NodoS<T>(valor);
        if (!primero) primero = ultimo = nuevo;
        else {
            nuevo->sig = primero;
            primero = nuevo;
        }
    }

    void insertarFinal(T valor) {
        NodoS<T>* nuevo = new NodoS<T>(valor);
        if (!primero) primero = ultimo = nuevo;
        else {
            ultimo->sig = nuevo;
            ultimo = nuevo;
        }
    }

    bool buscar(T valor) {
        NodoS<T>* aux = primero;
        while (aux) {
            if (aux->info == valor) return true;
            aux = aux->sig;
        }
        return false;
    }

    bool eliminar(T valor) {
        NodoS<T> *act = primero, *ant = NULL;
        while (act && act->info != valor) {
            ant = act;
            act = act->sig;
        }
        if (!act) return false;
        if (act == primero) primero = primero->sig;
        else ant->sig = act->sig;
        if (act == ultimo) ultimo = ant;
        delete act;
        return true;
    }

    void mostrar() {
        NodoS<T>* aux = primero;
        if (!aux) { std::cout << "Lista vacia." << std::endl; return; }
        while (aux) {
            std::cout << "[" << aux->info << "] -> ";
            aux = aux->sig;
        }
        std::cout << "NULL" << std::endl;
    }

    void consultarExtremos() {
        if (!primero) std::cout << "No hay elementos." << std::endl;
        else std::cout << "PRIMERO: " << primero->info << " | ULTIMO: " << ultimo->info << std::endl;
    }
};

// lista doblemente enlazada

template <typename T>
class ListaDoble {
private:
    NodoD<T> *primero, *ultimo;

public:
    ListaDoble() : primero(NULL), ultimo(NULL) {}

    ~ListaDoble() {
        while (primero) {
            NodoD<T>* aux = primero;
            primero = primero->sig;
            delete aux;
        }
    }

    void insertarInicio(T valor) {
        NodoD<T>* nuevo = new NodoD<T>(valor);
        if (!primero) primero = ultimo = nuevo;
        else {
            nuevo->sig = primero;
            primero->ant = nuevo;
            primero = nuevo;
        }
    }

    void insertarFinal(T valor) {
        NodoD<T>* nuevo = new NodoD<T>(valor);
        if (!primero) primero = ultimo = nuevo;
        else {
            ultimo->sig = nuevo;
            nuevo->ant = ultimo;
            ultimo = nuevo;
        }
    }

    bool buscar(T valor) {
        NodoD<T>* aux = primero;
        while (aux) {
            if (aux->info == valor) return true;
            aux = aux->sig;
        }
        return false;
    }

    bool eliminar(T valor) {
        NodoD<T>* act = primero;
        while (act && act->info != valor) act = act->sig;
        if (!act) return false;

        if (act == primero) {
            primero = primero->sig;
            if (primero) primero->ant = NULL;
            else ultimo = NULL;
        } else if (act == ultimo) {
            ultimo = ultimo->ant;
            ultimo->sig = NULL;
        } else {
            act->ant->sig = act->sig;
            act->sig->ant = act->ant;
        }
        delete act;
        return true;
    }

    void mostrarInicioFin() {
        NodoD<T>* aux = primero;
        if (!aux) { std::cout << "Lista vacia." << std::endl; return; }
        std::cout << "Adelante: ";
        while (aux) {
            std::cout << "[" << aux->info << "] <-> ";
            aux = aux->sig;
        }
        std::cout << "FIN" << std::endl;
    }

    void mostrarFinInicio() {
        NodoD<T>* aux = ultimo;
        if (!aux) { std::cout << "Lista vacia." << std::endl; return; }
        std::cout << "Atras:    ";
        while (aux) {
            std::cout << "[" << aux->info << "] <-> ";
            aux = aux->ant;
        }
        std::cout << "INICIO" << std::endl;
    }

    void consultarExtremos() {
        if (!primero) std::cout << "No hay elementos." << std::endl;
        else std::cout << "PRIMERO: " << primero->info << " | ULTIMO: " << ultimo->info << std::endl;
    }
};

// programa principal menu main

int main() {
    int tipoEstructura;
    std::cout << "SELECCIONE ESTRUCTURA:\n1. Lista Simple\n2. Lista Doble\nOpcion: ";
    std::cin >> tipoEstructura;

    ListaSimple<std::string> listaS;
    ListaDoble<std::string> listaD;
    int opcion;
    std::string dato;

    do {
        std::cout << "\n--- MENU (" << (tipoEstructura == 1 ? "SIMPLE" : "DOBLE") << ") ---" << std::endl;
        std::cout << "1. Insertar Inicio\n2. Insertar Final\n3. Buscar\n4. Eliminar\n5. Mostrar\n";
        if (tipoEstructura == 2) std::cout << "6. Mostrar Fin a Inicio\n";
        std::cout << "7. Consultar Primero y Ultimo\n0. Salir\nSeleccione: ";
        std::cin >> opcion;

        if (opcion == 0) break;

        switch (opcion) {
            case 1:
                std::cout << "Dato: "; std::cin >> dato;
                if (tipoEstructura == 1) listaS.insertarInicio(dato); else listaD.insertarInicio(dato);
                break;
            case 2:
                std::cout << "Dato: "; std::cin >> dato;
                if (tipoEstructura == 1) listaS.insertarFinal(dato); else listaD.insertarFinal(dato);
                break;
            case 3:
                std::cout << "Buscar: "; std::cin >> dato;
                if (tipoEstructura == 1) std::cout << (listaS.buscar(dato) ? "Existe" : "No existe") << "\n";
                else std::cout << (listaD.buscar(dato) ? "Existe" : "No existe") << "\n";
                break;
            case 4:
                std::cout << "Eliminar: "; std::cin >> dato;
                if (tipoEstructura == 1) std::cout << (listaS.eliminar(dato) ? "Borrado" : "Error") << "\n";
                else std::cout << (listaD.eliminar(dato) ? "Borrado" : "Error") << "\n";
                break;
            case 5:
                if (tipoEstructura == 1) listaS.mostrar(); else listaD.mostrarInicioFin();
                break;
            case 6:
                if (tipoEstructura == 2) listaD.mostrarFinInicio();
                break;
            case 7:
                if (tipoEstructura == 1) listaS.consultarExtremos(); else listaD.consultarExtremos();
                break;
        }
    } while (opcion != 0);

    return 0;
}
