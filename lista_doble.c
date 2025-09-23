#include <stdio.h>
#include <stdlib.h>

typedef struct Nodo {
    int dato;
    struct Nodo* siguiente;
    struct Nodo* anterior;
} Nodo;

Nodo* crearNodo(int valor) {
    Nodo* nuevo = (Nodo*)malloc(sizeof(Nodo));
    if (!nuevo) {
        printf("Error al asignar memoria\n");
        exit(1);
    }
    nuevo->dato = valor;
    nuevo->siguiente = NULL;
    nuevo->anterior = NULL;
    return nuevo;
}

void insertarInicio(Nodo** cabeza, int valor) {
    Nodo* nuevo = crearNodo(valor);
    if (*cabeza != NULL) {
        nuevo->siguiente = *cabeza;
        (*cabeza)->anterior = nuevo;
    }
    *cabeza = nuevo;
}

void insertarFinal(Nodo** cabeza, int valor) {
    Nodo* nuevo = crearNodo(valor);
    if (*cabeza == NULL) {
        *cabeza = nuevo;
        return;
    }
    Nodo* actual = *cabeza;
    while (actual->siguiente != NULL) {
        actual = actual->siguiente;
    }
    actual->siguiente = nuevo;
    nuevo->anterior = actual;
}

void imprimirLista(Nodo* cabeza) {
    Nodo* actual = cabeza;
    while (actual != NULL) {
        printf("%d <-> ", actual->dato);
        actual = actual->siguiente;
    }
    printf("NULL\n");
}

void imprimirListaInversa(Nodo* cabeza) {
    if (cabeza == NULL) return;
    Nodo* actual = cabeza;
    while (actual->siguiente != NULL) {
        actual = actual->siguiente;
    }
    while (actual != NULL) {
        printf("%d <-> ", actual->dato);
        actual = actual->anterior;
    }
    printf("NULL\n");
}

void liberarLista(Nodo* cabeza) {
    Nodo* actual = cabeza;
    while (actual != NULL) {
        Nodo* temp = actual;
        actual = actual->siguiente;
        free(temp);
    }
}

int main() {
    Nodo* lista = NULL;

    insertarInicio(&lista, 10);
    insertarInicio(&lista, 20);
    insertarFinal(&lista, 30);
    insertarFinal(&lista, 40);

    printf("Lista doble (inicio a fin):\n");
    imprimirLista(lista);

    printf("Lista doble (fin a inicio):\n");
    imprimirListaInversa(lista);

    liberarLista(lista);
    return 0;
}
