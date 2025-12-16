//#include "ArbolBinario.h"

template <typename T>
ArbolBinario<T>::Nodo::Nodo(T nData){
    data = nData;
    left = nullptr;
    right = nullptr;
}

template <typename T>
ArbolBinario<T>::ArbolBinario() {
    root = nullptr;
}

template <typename T>
ArbolBinario<T>::~ArbolBinario() {
    borrarArbol();
}


template <typename T>
T* ArbolBinario<T>::buscaElenento(T nData) {
    Nodo *actual = root;

    while (actual) {
        if (nData == actual->data) {
            return &actual->data;
        }
        else if (nData < actual->data) {
            actual = actual->left;
        }
        else {
            actual = actual->right;
        }
    }

    return nullptr;
}

template <typename T>
bool ArbolBinario<T>::inserta(T nData) {
    if (!root) {
        root = new (std::nothrow) Nodo(nData);
        return true;
    }

    Nodo* actual = root;
    while (true) {
        if (nData < actual->data) {
            if (!actual->left) {
                actual->left = new(std::nothrow)Nodo(nData);
                return true;
            }
            actual = actual->left;
        } else {
            if (!actual->right) {
                actual->right = new (std::nothrow) Nodo(nData);
                return true;
            }
            actual = actual->right;
        }
    }
}

template <typename T>
typename ArbolBinario<T>::Nodo* ArbolBinario<T>::BorrarArbolRecursivo(Nodo* actual) {
    if(!actual){
        return nullptr;
    }

    actual->left = BorrarArbolRecursivo(actual->left);
    actual->right = BorrarArbolRecursivo(actual->right);

    delete actual;
    return nullptr;
}

template <typename T>
typename ArbolBinario<T>::Nodo* ArbolBinario<T>::getRaiz() {
    return root;
}

template <typename T>
bool ArbolBinario<T>::borrarArbol(){
    if (!root) {
        return false;
    }

    root = BorrarArbolRecursivo(root);
    return true;
}

