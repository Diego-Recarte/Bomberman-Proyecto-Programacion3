#include "pilaitem.h"

PilaItem::PilaItem(){
    cima = nullptr;
    cantidad = 0;
}

PilaItem::~PilaItem(){
    vaciar();
}

bool PilaItem::estaVacia() const{
    return cima == nullptr;
}

int PilaItem::obtenerCantidad() const{
    return cantidad;
}

void PilaItem::apilar(TipoItem item){
    NodoItem* nuevo = new NodoItem(item);
    nuevo->siguiente = cima;
    cima = nuevo;
    cantidad++;
}

TipoItem PilaItem::desapilar(){
    if (estaVacia()){
        return TipoItem::Ninguno;
    }

    NodoItem* eliminado = cima;
    TipoItem item = eliminado->item;

    cima = cima->siguiente;
    delete eliminado;
    cantidad--;

    return item;
}

void PilaItem::vaciar(){
    while (!estaVacia()){
        desapilar();
    }
}

TipoItem PilaItem::obtenerItemEn(int indice) const {
    if (indice < 0 || indice >= cantidad || cima == nullptr) {
        return TipoItem::Ninguno;
    }
     NodoItem* actual = cima;
    int pasos = cantidad - 1 - indice;
    for (int i = 0; i < pasos; ++i) {
        actual = actual->siguiente;
    }
    return actual->item;
}