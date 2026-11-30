// ============================================================
//  SISTEMA DE GESTION DE PEDIDOS DE UN RESTAURANTE
//  Estructuras de datos dinamicas lineales hechas desde cero:
//
//    LISTA ENLAZADA  -> Registro de todos los pedidos del dia
//    COLA PRIORIDAD  -> Cocina: se preparan primero los pedidos
//                       mas urgentes (a igual prioridad, el que
//                       llego primero)
//    PILA            -> Despensa: cajas de ingredientes apiladas.
//                       La ultima caja que se coloca es la primera
//                       que se saca (LIFO)
//
//  Compatible con Dev C++
// ============================================================
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int CAPACIDAD_DESPENSA = 100;       // porciones que caben en la despensa
const char* ARCHIVO = "restaurante.txt";  // archivo de persistencia
const int PRIORIDAD_MAX = 3;             // prioridades validas: 1 a 3

// ------------------------------------------------------------
//  NODOS
// ------------------------------------------------------------

// Lista enlazada: todos los pedidos registrados
struct Pedido {
    int id;
    string cliente;
    int prioridad;      // 1 = urgente (delivery/VIP), 2 = mesa, 3 = para llevar...
    int porciones;      // porciones de ingredientes que necesita el pedido
    bool preparado;     // true cuando la cocina ya lo preparo
    Pedido* sig;
};

// Cola de prioridad: pedidos que estan esperando en la cocina
struct NodoCola {
    int id;
    string cliente;
    int prioridad;
    NodoCola* sig;
};

// Pila: cajas de ingredientes reservadas para un pedido
struct NodoPila {
    int idPedido;
    int porciones;
    NodoPila* sig;
};

// Punteros de inicio de cada estructura
Pedido*   listaPedidos = NULL;   // cabeza de la lista
NodoCola* frente       = NULL;   // frente de la cola
NodoPila* cima         = NULL;   // cima de la pila

// ------------------------------------------------------------
//  ENTRADA DE DATOS SEGURA
// ------------------------------------------------------------
int leerEntero(const char* mensaje) {
    int x;
    cout << mensaje;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Entrada invalida. " << mensaje;
    }
    return x;
}

// ============================================================
//  1) LISTA ENLAZADA - REGISTRO DE PEDIDOS
// ============================================================

// Busqueda por ID de pedido
Pedido* buscarPedidoPorId(int id) {
    Pedido* aux = listaPedidos;
    while (aux != NULL) {
        if (aux->id == id) return aux;
        aux = aux->sig;
    }
    return NULL;
}

// Busqueda por nombre del cliente
Pedido* buscarPedidoPorCliente(string cliente) {
    Pedido* aux = listaPedidos;
    while (aux != NULL) {
        if (aux->cliente == cliente) return aux;
        aux = aux->sig;
    }
    return NULL;
}

// Insercion al final de la lista
bool registrarPedido(int id, string cliente, int prioridad, int porciones) {
    if (buscarPedidoPorId(id) != NULL) return false;   // ID repetido

    Pedido* nuevo = new Pedido;
    nuevo->id = id;
    nuevo->cliente = cliente;
    nuevo->prioridad = prioridad;
    nuevo->porciones = porciones;
    nuevo->preparado = false;
    nuevo->sig = NULL;

    if (listaPedidos == NULL) {
        listaPedidos = nuevo;
    } else {
        Pedido* aux = listaPedidos;
        while (aux->sig != NULL) aux = aux->sig;
        aux->sig = nuevo;
    }
    return true;
}

// Eliminacion (cancelar un pedido) por ID
bool eliminarPedido(int id) {
    Pedido* actual = listaPedidos;
    Pedido* anterior = NULL;

    while (actual != NULL && actual->id != id) {
        anterior = actual;
        actual = actual->sig;
    }
    if (actual == NULL) return false;   // no existe

    if (anterior == NULL) listaPedidos = actual->sig;   // era el primero
    else anterior->sig = actual->sig;

    delete actual;
    return true;
}

void mostrarPedidos() {
    if (listaPedidos == NULL) {
        cout << "  (No hay pedidos registrados)\n";
        return;
    }
    cout << "  ID\tCliente\t\tPrioridad\tPorciones\tEstado\n";
    cout << "  --------------------------------------------------------------\n";
    Pedido* aux = listaPedidos;
    while (aux != NULL) {
        cout << "  " << aux->id << "\t" << aux->cliente << "\t\t"
             << aux->prioridad << "\t\t" << aux->porciones << "\t\t"
             << (aux->preparado ? "Preparado" : "Pendiente") << endl;
        aux = aux->sig;
    }
}

// ============================================================
//  2) COLA DE PRIORIDAD - COCINA
//     Se inserta ordenado: menor numero = mas urgente.
//     A igual prioridad, el que llego primero sale primero.
// ============================================================

NodoCola* buscarEnCola(int id) {
    NodoCola* aux = frente;
    while (aux != NULL) {
        if (aux->id == id) return aux;
        aux = aux->sig;
    }
    return NULL;
}

// Encolar segun prioridad
void encolar(int id, string cliente, int prioridad) {
    NodoCola* nuevo = new NodoCola;
    nuevo->id = id;
    nuevo->cliente = cliente;
    nuevo->prioridad = prioridad;
    nuevo->sig = NULL;

    // Caso 1: cola vacia o el nuevo es mas urgente que el frente
    if (frente == NULL || prioridad < frente->prioridad) {
        nuevo->sig = frente;
        frente = nuevo;
        return;
    }
    // Caso 2: buscar la posicion correcta
    NodoCola* aux = frente;
    while (aux->sig != NULL && aux->sig->prioridad <= prioridad) {
        aux = aux->sig;
    }
    nuevo->sig = aux->sig;
    aux->sig = nuevo;
}

// Desencolar: la cocina prepara el pedido del frente
bool desencolar() {
    if (frente == NULL) return false;

    NodoCola* eliminado = frente;
    cout << "  >> Preparando pedido [" << eliminado->id << "] de "
         << eliminado->cliente << " (prioridad " << eliminado->prioridad << ")\n";

    // Se marca el pedido como preparado en el registro (lista enlazada)
    Pedido* registro = buscarPedidoPorId(eliminado->id);
    if (registro != NULL) registro->preparado = true;

    frente = frente->sig;
    delete eliminado;
    return true;
}

// Sacar un pedido especifico de la cola (por ID)
bool eliminarDeCola(int id) {
    NodoCola* actual = frente;
    NodoCola* anterior = NULL;

    while (actual != NULL && actual->id != id) {
        anterior = actual;
        actual = actual->sig;
    }
    if (actual == NULL) return false;

    if (anterior == NULL) frente = actual->sig;
    else anterior->sig = actual->sig;

    delete actual;
    return true;
}

void mostrarCola() {
    if (frente == NULL) {
        cout << "  (No hay pedidos esperando en la cocina)\n";
        return;
    }
    cout << "  SIGUIENTE -> ";
    NodoCola* aux = frente;
    while (aux != NULL) {
        cout << "[" << aux->id << " " << aux->cliente << " P" << aux->prioridad << "]";
        if (aux->sig != NULL) cout << " -> ";
        aux = aux->sig;
    }
    cout << " <- ULTIMO\n";
}

// ============================================================
//  3) PILA - DESPENSA (cajas de ingredientes)
// ============================================================

// Reservar ingredientes para un pedido (push)
void push(int idPedido, int porciones) {
    NodoPila* nuevo = new NodoPila;
    nuevo->idPedido = idPedido;
    nuevo->porciones = porciones;
    nuevo->sig = cima;
    cima = nuevo;
}

// Liberar la ultima reserva (pop)
bool pop() {
    if (cima == NULL) return false;

    NodoPila* eliminado = cima;
    cout << "  >> Se libero la reserva de " << eliminado->porciones
         << " porciones del pedido " << eliminado->idPedido << endl;
    cima = cima->sig;
    delete eliminado;
    return true;
}

// Buscar la reserva de un pedido
NodoPila* buscarEnPila(int idPedido) {
    NodoPila* aux = cima;
    while (aux != NULL) {
        if (aux->idPedido == idPedido) return aux;
        aux = aux->sig;
    }
    return NULL;
}

// Porciones reservadas = suma de todas las cajas
int porcionesUsadas() {
    int total = 0;
    NodoPila* aux = cima;
    while (aux != NULL) {
        total += aux->porciones;
        aux = aux->sig;
    }
    return total;
}

void mostrarDespensa() {
    int usadas = porcionesUsadas();
    cout << "  Capacidad: " << CAPACIDAD_DESPENSA << " porciones | Reservadas: " << usadas
         << " | Libres: " << CAPACIDAD_DESPENSA - usadas << "\n";
    if (cima == NULL) {
        cout << "  (La despensa no tiene reservas)\n";
        return;
    }
    cout << "  CIMA (ultima caja)\n";
    NodoPila* aux = cima;
    while (aux != NULL) {
        cout << "   | Pedido " << aux->idPedido << " - " << aux->porciones << " porciones |\n";
        aux = aux->sig;
    }
    cout << "  BASE\n";
}

// ============================================================
//  LIBERAR TODO (evita fugas de memoria)
// ============================================================
void liberarTodo() {
    while (listaPedidos != NULL) {
        Pedido* aux = listaPedidos;
        listaPedidos = listaPedidos->sig;
        delete aux;
    }
    while (frente != NULL) {
        NodoCola* aux = frente;
        frente = frente->sig;
        delete aux;
    }
    while (cima != NULL) {
        NodoPila* aux = cima;
        cima = cima->sig;
        delete aux;
    }
}

// ============================================================
//  PERSISTENCIA (guardar y cargar)
//  Formato del archivo:
//    n  y luego n lineas:  id cliente prioridad porciones preparado (lista)
//    n  y luego n lineas:  id cliente prioridad             (cola, de frente a ultimo)
//    n  y luego n lineas:  idPedido porciones               (pila, de cima a base)
// ============================================================
void guardarDatos() {
    ofstream archivo(ARCHIVO);
    if (!archivo) {
        cout << "  Error: no se pudo crear el archivo.\n";
        return;
    }

    // Lista
    int n = 0;
    Pedido* p = listaPedidos;
    while (p != NULL) { n++; p = p->sig; }
    archivo << n << endl;
    p = listaPedidos;
    while (p != NULL) {
        archivo << p->id << " " << p->cliente << " " << p->prioridad << " "
                << p->porciones << " " << p->preparado << endl;
        p = p->sig;
    }

    // Cola
    n = 0;
    NodoCola* c = frente;
    while (c != NULL) { n++; c = c->sig; }
    archivo << n << endl;
    c = frente;
    while (c != NULL) {
        archivo << c->id << " " << c->cliente << " " << c->prioridad << endl;
        c = c->sig;
    }

    // Pila
    n = 0;
    NodoPila* b = cima;
    while (b != NULL) { n++; b = b->sig; }
    archivo << n << endl;
    b = cima;
    while (b != NULL) {
        archivo << b->idPedido << " " << b->porciones << endl;
        b = b->sig;
    }

    archivo.close();
    cout << "  Datos guardados en " << ARCHIVO << endl;
}

void cargarDatos() {
    ifstream archivo(ARCHIVO);
    if (!archivo) {
        cout << "  No existe el archivo " << ARCHIVO << " (guarda primero).\n";
        return;
    }

    liberarTodo();   // se limpia el estado actual antes de cargar

    int n, id, prioridad, porciones, prep;
    string cliente;

    // Lista
    archivo >> n;
    for (int i = 0; i < n; i++) {
        archivo >> id >> cliente >> prioridad >> porciones >> prep;
        registrarPedido(id, cliente, prioridad, porciones);
        buscarPedidoPorId(id)->preparado = (prep == 1);
    }

    // Cola (se reencola respetando prioridad)
    archivo >> n;
    for (int i = 0; i < n; i++) {
        archivo >> id >> cliente >> prioridad;
        encolar(id, cliente, prioridad);
    }

    // Pila: se guardo de cima a base, asi que se apila al reves
    archivo >> n;
    if (n > 0) {
        int* ids = new int[n];
        int* pors = new int[n];
        for (int i = 0; i < n; i++) {
            archivo >> ids[i] >> pors[i];
        }
        for (int i = n - 1; i >= 0; i--) {
            push(ids[i], pors[i]);
        }
        delete[] ids;
        delete[] pors;
    }

    archivo.close();
    cout << "  Datos cargados correctamente.\n";
}

// ============================================================
//  MENUS (INTERFAZ DE CONSOLA)
// ============================================================

void menuPedidos() {
    int op;
    do {
        cout << "\n--- REGISTRO DE PEDIDOS ---\n";
        cout << "1. Registrar pedido\n";
        cout << "2. Cancelar pedido\n";
        cout << "3. Buscar por ID\n";
        cout << "4. Buscar por cliente\n";
        cout << "5. Cambiar prioridad de un pedido\n";
        cout << "6. Mostrar todos los pedidos\n";
        cout << "0. Volver\n";
        op = leerEntero("Opcion: ");

        if (op == 1) {
            int id = leerEntero("ID del pedido: ");
            string cliente;
            cout << "Cliente (sin espacios): ";
            cin >> cliente;
            int prio = leerEntero("Prioridad (1 = urgente, 2 = mesa, 3 = para llevar): ");
            int por = leerEntero("Porciones de ingredientes que necesita: ");
            if (prio < 1 || prio > PRIORIDAD_MAX || por < 1) {
                cout << "  Prioridad debe ser de 1 a 3 y porciones mayor a 0.\n";
            } else if (registrarPedido(id, cliente, prio, por)) {
                cout << "  Pedido registrado.\n";
            } else {
                cout << "  Error: ya existe un pedido con ese ID.\n";
            }
        }
        else if (op == 2) {
            int id = leerEntero("ID del pedido a cancelar: ");
            if (buscarPedidoPorId(id) == NULL) {
                cout << "  No existe ese pedido.\n";
            } else if (buscarEnPila(id) != NULL) {
                cout << "  No se puede cancelar: tiene ingredientes reservados. Libera la reserva primero.\n";
            } else {
                eliminarDeCola(id);   // si estaba en la cocina, tambien se saca
                eliminarPedido(id);
                cout << "  Pedido cancelado.\n";
            }
        }
        else if (op == 3) {
            int id = leerEntero("ID a buscar: ");
            Pedido* p = buscarPedidoPorId(id);
            if (p != NULL)
                cout << "  Encontrado: [" << p->id << "] " << p->cliente << " | Prioridad "
                     << p->prioridad << " | " << p->porciones << " porciones\n";
            else cout << "  No encontrado.\n";
        }
        else if (op == 4) {
            string cliente;
            cout << "Cliente a buscar: ";
            cin >> cliente;
            Pedido* p = buscarPedidoPorCliente(cliente);
            if (p != NULL)
                cout << "  Encontrado: [" << p->id << "] " << p->cliente << " | Prioridad "
                     << p->prioridad << " | " << p->porciones << " porciones\n";
            else cout << "  No encontrado.\n";
        }
        else if (op == 5) {
            int id = leerEntero("ID del pedido: ");
            Pedido* p = buscarPedidoPorId(id);
            if (p == NULL) {
                cout << "  No existe ese pedido.\n";
            } else {
                int nueva = leerEntero("Nueva prioridad (1 a 3, 1 = urgente): ");
                if (nueva < 1 || nueva > PRIORIDAD_MAX) {
                    cout << "  Prioridad invalida.\n";
                } else {
                    p->prioridad = nueva;
                    // Si esta esperando en la cocina, se reubica con su nueva prioridad
                    if (buscarEnCola(id) != NULL) {
                        eliminarDeCola(id);
                        encolar(p->id, p->cliente, p->prioridad);
                    }
                    cout << "  Prioridad modificada.\n";
                }
            }
        }
        else if (op == 6) {
            mostrarPedidos();
        }
        else if (op != 0) {
            cout << "  Opcion invalida.\n";
        }
    } while (op != 0);
}

void menuCocina() {
    int op;
    do {
        cout << "\n--- COCINA (cola de prioridad) ---\n";
        cout << "1. Enviar pedido a cocina\n";
        cout << "2. Preparar siguiente pedido\n";
        cout << "3. Ver pedidos en espera\n";
        cout << "4. Buscar pedido en la cocina\n";
        cout << "0. Volver\n";
        op = leerEntero("Opcion: ");

        if (op == 1) {
            int id = leerEntero("ID del pedido a enviar: ");
            Pedido* p = buscarPedidoPorId(id);
            if (p == NULL) {
                cout << "  No existe ese pedido. Registralo primero.\n";
            } else if (p->preparado) {
                cout << "  Ese pedido ya fue preparado.\n";
            } else if (buscarEnCola(id) != NULL) {
                cout << "  Ese pedido ya esta en la cocina.\n";
            } else {
                encolar(p->id, p->cliente, p->prioridad);
                cout << "  Pedido enviado a cocina.\n";
            }
        }
        else if (op == 2) {
            if (!desencolar()) cout << "  No hay pedidos en espera.\n";
        }
        else if (op == 3) {
            mostrarCola();
        }
        else if (op == 4) {
            int id = leerEntero("ID del pedido a buscar en cocina: ");
            NodoCola* n = buscarEnCola(id);
            if (n != NULL)
                cout << "  Esta en cocina: [" << n->id << "] " << n->cliente
                     << " | Prioridad " << n->prioridad << "\n";
            else cout << "  Ese pedido no esta en la cocina.\n";
        }
        else if (op != 0) {
            cout << "  Opcion invalida.\n";
        }
    } while (op != 0);
}

void menuDespensa() {
    int op;
    do {
        cout << "\n--- DESPENSA (pila de cajas) ---\n";
        cout << "1. Reservar ingredientes para un pedido (push)\n";
        cout << "2. Liberar la ultima reserva (pop)\n";
        cout << "3. Buscar reserva de un pedido\n";
        cout << "4. Ver estado de la despensa\n";
        cout << "0. Volver\n";
        op = leerEntero("Opcion: ");

        if (op == 1) {
            int id = leerEntero("ID del pedido: ");
            Pedido* p = buscarPedidoPorId(id);
            if (p == NULL) {
                cout << "  No existe ese pedido.\n";
            } else if (buscarEnPila(id) != NULL) {
                cout << "  Ese pedido ya tiene ingredientes reservados.\n";
            } else if (porcionesUsadas() + p->porciones > CAPACIDAD_DESPENSA) {
                cout << "  Despensa sin espacio (necesita " << p->porciones << " porciones).\n";
            } else {
                push(p->id, p->porciones);
                cout << "  Ingredientes reservados: " << p->porciones << " porciones.\n";
            }
        }
        else if (op == 2) {
            if (!pop()) cout << "  No hay reservas para liberar.\n";
        }
        else if (op == 3) {
            int id = leerEntero("ID del pedido: ");
            NodoPila* b = buscarEnPila(id);
            if (b != NULL) cout << "  Reserva encontrada: " << b->porciones << " porciones.\n";
            else cout << "  Ese pedido no tiene reserva.\n";
        }
        else if (op == 4) {
            mostrarDespensa();
        }
        else if (op != 0) {
            cout << "  Opcion invalida.\n";
        }
    } while (op != 0);
}

// ============================================================
//  PROGRAMA PRINCIPAL
// ============================================================
int main() {
    int op;
    do {
        cout << "\n==============================\n";
        cout << "   RESTAURANTE - GESTION DE PEDIDOS\n";
        cout << "==============================\n";
        cout << "1. Registro de pedidos (lista enlazada)\n";
        cout << "2. Cocina (cola de prioridad)\n";
        cout << "3. Despensa (pila)\n";
        cout << "4. Guardar datos\n";
        cout << "5. Cargar datos\n";
        cout << "0. Salir\n";
        op = leerEntero("Opcion: ");

        switch (op) {
            case 1: menuPedidos(); break;
            case 2: menuCocina(); break;
            case 3: menuDespensa(); break;
            case 4: guardarDatos(); break;
            case 5: cargarDatos(); break;
            case 0: {
                int g = leerEntero("Guardar antes de salir? (1 = si, 0 = no): ");
                if (g == 1) guardarDatos();
                cout << "Hasta luego!\n";
                break;
            }
            default: cout << "  Opcion invalida.\n";
        }
    } while (op != 0);

    liberarTodo();
    return 0;
}
