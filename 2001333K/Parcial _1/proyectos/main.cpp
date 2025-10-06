#include <iostream>
#include <cstdlib>
#include <cstring>
using namespace std;

// ESTRUCTURA CLIENTES //
struct Cliente {
    int id;                 
    string nombreCompleto;  
    string telefono;        
    string correo;          
    string direccion;       
};

struct ClienteNodo {
    Cliente cliente;         
    ClienteNodo* next;       
};

// DATOS DE LOS CLIENTES //

ClienteNodo* alta_cliente_manual() {
    ClienteNodo* nuevo = new ClienteNodo;
    if (!nuevo) {
        cout << "No se pudo reservar memoria\n";
        exit(1);
    }

    cout << "\n=== Alta de cliente ===\n";
    cout << "Ingrese ID del cliente: ";
    cin >> nuevo->cliente.id;
    cin.ignore(); // limpiar buffer
    cout << "Ingrese nombre completo (ej. Juan Carlos Pérez Gómez): ";
    getline(cin, nuevo->cliente.nombreCompleto);
    cout << "Ingrese numero de telefono: ";
    getline(cin, nuevo->cliente.telefono);
    cout << "Ingrese correo electronico: ";
    getline(cin, nuevo->cliente.correo);
    cout << "Ingrese direccion: ";
    getline(cin, nuevo->cliente.direccion);

    nuevo->next = nullptr;
    return nuevo;
}

void mostrar_cliente(ClienteNodo* nodo) {
    if (nodo) {
        cout << "\n--- Datos del cliente ---\n";
        cout << "ID: " << nodo->cliente.id << endl;
        cout << "Nombre completo: " << nodo->cliente.nombreCompleto << endl;
        cout << "Telefono: " << nodo->cliente.telefono << endl;
        cout << "Correo: " << nodo->cliente.correo << endl;
        cout << "Direccion: " << nodo->cliente.direccion << endl;
    }
}

void mostrar_clientes(ClienteNodo* lista) {
    ClienteNodo* temp = lista;
    while (temp != nullptr) {
        mostrar_cliente(temp);
        temp = temp->next;
    }
}

ClienteNodo* buscar_cliente(ClienteNodo* lista, int idBuscado) {
    ClienteNodo* temp = lista;
    while (temp != nullptr) {
        if (temp->cliente.id == idBuscado)
            return temp;
        temp = temp->next;
    }
    return nullptr; 
}

void eliminar_cliente(ClienteNodo** lista, int idEliminar) {
    ClienteNodo* temp = *lista;
    ClienteNodo* anterior = nullptr;

    while (temp != nullptr && temp->cliente.id != idEliminar) {
        anterior = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Cliente con ID " << idEliminar << " no encontrado.\n";
        return;
    }

    if (anterior == nullptr)
        *lista = temp->next;
    else
        anterior->next = temp->next;

    cout << "Cliente con ID " << idEliminar << " eliminado.\n";
    delete temp;
}

// LISTA DE CLIENTES //
void lista_clientes_demo() {
    cout << "\n=== Lista de Clientes ===\n";
    ClienteNodo* lista = nullptr;
    int n;
    cout << "¿Cuántos clientes desea agregar? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        ClienteNodo* nuevo = alta_cliente_manual();
        if (lista == nullptr)
            lista = nuevo;
        else {
            ClienteNodo* temp = lista;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = nuevo;
        }
    }

    int opcion;
    do {
        cout << "\n--- MENU CLIENTES ---\n";
        cout << "1. Ver lista de clientes\n";
        cout << "2. Buscar cliente por ID\n";
        cout << "3. Eliminar cliente por ID\n";
        cout << "0. Volver al menú principal\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            mostrar_clientes(lista);
        } else if (opcion == 2) {
            int id;
            cout << "Ingrese ID a buscar: ";
            cin >> id;
            ClienteNodo* res = buscar_cliente(lista, id);
            if (res)
                mostrar_cliente(res);
            else
                cout << "Cliente no encontrado.\n";
        } else if (opcion == 3) {
            int id;
            cout << "Ingrese ID a eliminar: ";
            cin >> id;
            eliminar_cliente(&lista, id);
        }

    } while (opcion != 0);
}

// ESTRUCTURA PAQUETES //
typedef struct {
    int folio;
    int idCliente;
    double pesoKg;
    char origen[64];
    char destino[64];
    char fechaEnvio[11];
    char estado[16];
} Paquete;

typedef struct PagStackNode {
    Paquete value;
    PagStackNode* next;
} PagStackNode;

typedef struct {
    PagStackNode* top;
} PagStack;

// FUNCIONES PARA PAQUETES ENVIADOS//
PagStack* pila_nueva() {
    PagStack* s = new PagStack;
    s->top = nullptr;
    return s;
}

int pila_push(PagStack* s, Paquete p) {
    PagStackNode* nuevo = new PagStackNode;
    if (!nuevo) return 0;
    nuevo->value = p;
    nuevo->next = s->top;
    s->top = nuevo;
    return 1;
}

int pila_pop(PagStack* s, Paquete* out) {
    if (s->top == nullptr) return 0;
    PagStackNode* temp = s->top;
    *out = temp->value;
    s->top = temp->next;
    delete temp;
    return 1;
}

int pila_vacia(PagStack* s) {
    return (s->top == nullptr);
}

void pila_free(PagStack* s) {
    Paquete temp;
    while (pila_pop(s, &temp));
    delete s;
}

// ESTRUCTURA REGISTRO DE ENVIADOS //
void paquetes_enviados_demo() {
    PagStack* pila = pila_nueva();
    int opcion;

    do {
        cout << "\n--- MENU PAQUETES ENVIADOS ---\n";
        cout << "1. Registrar envío\n";
        cout << "2. Cancelar envío\n";
        cout << "3. Rastreo de envíos\n";
        cout << "0. Volver al menú principal\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            Paquete p;
            cout << "\n=== Registrar Envío ===\n";
            cout << "Folio: "; cin >> p.folio;
            cout << "ID Cliente: "; cin >> p.idCliente;
            cout << "Peso (Kg): "; cin >> p.pesoKg;
            cout << "Origen: "; cin.ignore(); cin.getline(p.origen, 64);
            cout << "Destino: "; cin.getline(p.destino, 64);
            cout << "Fecha de Envio (dd/mm/aaaa): "; cin.getline(p.fechaEnvio, 11);
            cout << "Estado: "; cin.getline(p.estado, 16);
            if (pila_push(pila, p))
                cout << "Envío registrado correctamente.\n";
            else
                cout << "Error al registrar envío.\n";
        } 
        else if (opcion == 2) {
            Paquete p;
            if (pila_pop(pila, &p)) {
                cout << "\n--- Envío Cancelado ---\n";
                cout << "Folio: " << p.folio << endl;
                cout << "Cliente ID: " << p.idCliente << endl;
                cout << "Peso: " << p.pesoKg << " Kg" << endl;
                cout << "Origen: " << p.origen << endl;
                cout << "Destino: " << p.destino << endl;
                cout << "Fecha Envio: " << p.fechaEnvio << endl;
                cout << "Estado: " << p.estado << endl;
            } else {
                cout << "No hay envíos registrados.\n";
            }
        } 
        else if (opcion == 3) {
            if (pila_vacia(pila))
                cout << "No hay envíos registrados actualmente.\n";
            else
                cout << "Existen envíos en curso o entregados.\n";
        }

    } while (opcion != 0);

    pila_free(pila);
}

// MENÚ PRINCIPAL//
int main() {
    int opcion;
    do {
        cout << "\n===== MENU PRINCIPAL =====\n";
        cout << "1. Lista de clientes\n";
        cout << "2. Paquetes Enviados\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: lista_clientes_demo(); break;
            case 2: paquetes_enviados_demo(); break;
            case 0: cout << "Saliendo...\n"; break;
            default: cout << "Opcion invalida\n"; break;
        }
    } while (opcion != 0);

    return 0;
}
