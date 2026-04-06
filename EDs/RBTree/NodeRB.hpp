// NodeRB.hpp - VERSÃO FINAL E CORRIGIDA
#ifndef NODERB_HPP
#define NODERB_HPP

#include <utility> // Para std::pair

// Define a cor do nó na árvore Rubro-Negra
enum Color { RED, BLACK };

template <typename T, typename Value>
struct NodeRB {
    // O par foi nomeado como 'data' para clareza e consistência.
    std::pair<T, Value> data;
    
    NodeRB *parent; // Ponteiro para o nó pai
    NodeRB *left;   // Ponteiro para o nó filho esquerdo
    NodeRB *right;  // Ponteiro para o nó filho direito
    Color color;    // Cor do
    // O membro 'height' foi removido, pois não pertence a Árvores Rubro-Negras.

     NodeRB()
        : data(), parent(nullptr), left(nullptr), right(nullptr), color(BLACK) {}

    // Construtor completo para nós de dados.
    NodeRB(T key, Value val, NodeRB* p, NodeRB* l, NodeRB* r, Color c) :
        data(std::make_pair(key, val)),
        parent(p),
        left(l),
        right(r),
        color(c) {}

    // Construtor simples para o nó sentinela (_nil).
    NodeRB(T key, Value val) :
        data(std::make_pair(key, val)),
        parent(nullptr),
        left(nullptr),
        right(nullptr),
        color(BLACK) {}
};

#endif // NODERB_HPP