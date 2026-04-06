#ifndef NODEAVL_H
#define NODEAVL_H
#include <iostream>

/*
* Classe NodeAVL Genérica
* Implementa um nó de uma árvore AVL genérica.
*/

template <typename T, typename Value>



struct NodeAVL {

    std::pair<T, Value>  key;  // Par de chave e valor
    NodeAVL<T, Value>* left;   // Ponteiro para o filho esquerdo
    NodeAVL<T, Value>* right;  // Ponteiro para o filho direito
    int height;                // Altura do nó  


    // ---- CONSTRUTOR -------
    NodeAVL(T k, Value v) : key(k, v), left(nullptr), right(nullptr), height(1) {}
};


#endif