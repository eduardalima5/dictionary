// Árvore Rybro-Negra 

#ifndef TreeRB_H
#define TreeRB_H

#include "NodeRB.hpp"
#include <iostream>
#include <string>
#include <stdexcept>

template <typename T, typename Value = int>
class TreeRB {
private:
    NodeRB<T, Value>* _root; // Raiz da árvore
    NodeRB<T, Value>* _nil;  // Nó sentinela (_nil)
    int _size;               // Tamanho da árvore
    mutable int _n_comp;    // Contador de comparações
    int _n_rot;              // Contador de rotações    


    // --------- Função auxiliar para limpar a árvore ----------
    void _clear(NodeRB<T, Value>* node) {
        if (node != _nil) {
            _clear(node->left);
            _clear(node->right);
            delete node;
        }
    }

    // --------- Função auxiliar para buscar um nó ----------
    NodeRB<T, Value>* _search(NodeRB<T, Value>* node, const T& key) const {

        // Inicia a busca a partir da raiz
        while (node != _nil && key != node->data.first) {
            _n_comp++;

            // Verifica se a chave atual é igual à chave procurada
            if (key < node->data.first) {
                node = node->left;
            } else {
                node = node->right;
            }
        }
        return node;
    }

    // --------- ROTAÇÕES ----------

    // Rotaciona o nó para a esquerda
    void _leftRotate(NodeRB<T, Value>* node) {
        _n_rot++;

        // A rotação para a esquerda envolve o nó atual e seu filho direito
        // O filho direito se torna o novo pai do nó atual
        NodeRB<T, Value>* y = node->right;
        node->right = y->left;
        if (y->left != _nil) {
            y->left->parent = node; // Corrige o ponteiro do filho esquerdo de y
        }
        y->parent = node->parent; // Corrige o ponteiro do pai de y
        if (node->parent == _nil) {
            _root = y;
        } else if (node == node->parent->left) {
            node->parent->left = y; // Corrige o ponteiro do pai do nó atual
        } else {
            node->parent->right = y; // Corrige o ponteiro do pai do nó atual
        }
        y->left = node; // O nó atual se torna o filho esquerdo de y
        node->parent = y; // Corrige o ponteiro do pai do nó atual
    }


    // Rotaciona o nó para a direita
    void _rightRotate(NodeRB<T, Value>* node) {
        _n_rot++;

        // A rotação para a direita envolve o nó atual e seu filho esquerdo
        // O filho esquerdo se torna o novo pai do nó atual
        NodeRB<T, Value>* y = node->left;
        node->left = y->right; // Corrige o ponteiro do filho direito do nó atual
        if (y->right != _nil) {
            y->right->parent = node; // Corrige o ponteiro do filho direito de y
        }
        y->parent = node->parent;
        if (node->parent == _nil) {
            _root = y;
        } else if (node == node->parent->right) {
            node->parent->right = y; // Corrige o ponteiro do pai do nó atual
        } else {
            node->parent->left = y; // Corrige o ponteiro do pai do nó atual
        }
        y->right = node; // O nó atual se torna o filho direito de y
        node->parent = y; // Corrige o ponteiro do pai do nó atual
    }


    // Corrige a árvore após a inserção
    void _fixUpInsert(NodeRB<T, Value>* node) {
        while (node != _root && node->parent->color == RED) {    
            
            // CASO A: O PAI DO NÓ É UM FILHO ESQUERDO 
            if (node->parent == node->parent->parent->left) {       
                NodeRB<T, Value>* tio = node->parent->parent->right;        // tio é o filho direito do avô

                // CASO 1: O tio do nó também é VERMELHO.
                // A solução é simples: recolorir o pai, o tio e o avô.
                if (tio->color == RED) {
                    node->parent->color = BLACK;
                    tio->color = BLACK;
                    node->parent->parent->color = RED;
                    node = node->parent->parent;
                }
                // CASO 2 e 3: O tio do nó é PRETO.
                // Aqui, rotações serão necessárias.
                else {
                    // CASO 2: O nó é um filho DIREITO (formando um "triângulo" ou "joelho").
                    // A solução é transformar o Caso 2 em um Caso 3 (uma "linha").
                    if (node == node->parent->right) {
                        node = node->parent;
                        _leftRotate(node);
                    }
                    // CASO 3: O nó é um filho ESQUERDO (formando uma "linha").
                    // Este caso resolve a violação com uma rotação e recoloração.
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    _rightRotate(node->parent->parent);
                }
            }
            // CASO B: O PAI DO NÓ É UM FILHO DIREITO 
            else {
                NodeRB<T, Value>* tio = node->parent->parent->left;
                // CASO 1: O tio do nó também é VERMELHO.
                if (tio->color == RED) {
                    node->parent->color = BLACK;
                    tio->color = BLACK;
                    node->parent->parent->color = RED;
                    node = node->parent->parent;
                } 
                // CASO 2 e 3: O tio do nó é PRETO
                else {
                    // CASO 2: O nó é um filho ESQUERDO.
                    if (node == node->parent->left) {
                        node = node->parent;
                        _rightRotate(node);
                    }
                    // CASO 3: O nó é um filho DIREITO.
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    _leftRotate(node->parent->parent);
                }
            }
        }
        // Ao final, garante que a Propriedade 2 (A raiz é sempre PRETA) seja mantida,
        // pois as operações no loop podem tê-la tornado vermelha.
        _root->color = BLACK;
    }

    // Retorna o nó com o menor valor na subárvore enraizada em 'node'
    NodeRB<T, Value>* min(NodeRB<T, Value>* node) {
        while (node->left != _nil) {
            node = node->left;
        }
        return node;
    }

    // Retorna o nó com o maior valor na subárvore enraizada em 'node'
    NodeRB<T, Value>* max(NodeRB<T, Value>* node) {
        while (node->right != _nil) {
            node = node->right;
        }
        return node;
    }

    // _transplant substitui a subárvore enraizada em 'u' pela subárvore enraizada em 'v'
    // Isso é usado durante a remoção de nós para manter a estrutura da árvore.
    // 'u' é o nó a ser removido e 'v' é o nó que o substituirá.
    // Se 'v' for _nil, significa que estamos removendo 'u' sem substituí-lo por outro nó.
    // Se 'v' não for _nil, significa que estamos substituindo 'u' por 'v'.
    // A função garante que os ponteiros do pai e dos filhos sejam atualizados corretamente.
    void _transplant(NodeRB<T, Value>* u, NodeRB<T, Value>* v) {
        if (u->parent == _nil) {
            _root = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        v->parent = u->parent;
    }

    // --------- REMOÇÃO ----------
    // Esta função remove o nó 'z' da árvore Rubro-Negra.
    // Ela lida com os casos de remoção de nós com 0, 1 ou 2 filhos.
    // Após a remoção, ela chama _fixUpRemove para corrigir a árvore,
    // garantindo que as propriedades da árvore Rubro-Negra sejam mantidas.
    void _remove(NodeRB<T, Value>* z) {
        NodeRB<T, Value>* y = z;                // Nó a ser removido ou o sucessor
        NodeRB<T, Value>* x;                   // Nó que substituirá 'z' após a remoção
        Color y_original_color = y->color;    // Cor original de 'y' para verificar se é necessário corrigir a árvore                  

        if (z->left == _nil) {          // Se 'z' não tem filho esquerdo, substitui por seu filho direito
            x = z->right;
            _transplant(z, z->right);
        } else if (z->right == _nil) {  // Se 'z' não tem filho direito, substitui por seu filho esquerdo
            x = z->left;
            _transplant(z, z->left);
        } else {                        // Se 'z' tem dois filhos, encontra o sucessor in-order (menor na subárvore direita)
            y = min(z->right);
            y_original_color = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {                    // Se 'y' não é filho direto de 'z', transplanta 'y' com seu filho direito
                _transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            _transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }

        delete z; // Libera a memória do nó que foi removido da estrutura

        if (y_original_color == BLACK) {        // Se a cor original de 'y' era preta, precisamos corrigir a árvore
            _fixUpRemove(x);                    // Corrige a árvore após a remoção
        }
    }


    // Esta função corrige a árvore após a remoção de um nó.
    // Ela garante que as propriedades da árvore Rubro-Negra sejam mantidas.
    void _fixUpRemove(NodeRB<T, Value>* x) {
        while (x != _root && x->color == BLACK) {
            if (x == x->parent->left) {
                NodeRB<T, Value>* w = x->parent->right; // w é o irmão de x
                if (w->color == RED) { // Caso 1: irmão é vermelho
                    w->color = BLACK;
                    x->parent->color = RED;
                    _leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) { // Caso 2: filhos do irmão são pretos
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) { // Caso 3: filho direito do irmão é preto
                        w->left->color = BLACK;
                        w->color = RED;
                        _rightRotate(w);
                        w = x->parent->right;
                    }
                    // Caso 4: filho direito do irmão é vermelho
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    _leftRotate(x->parent);
                    x = _root; // Encerra o loop
                }
            } else { // Casos simétricos (x é o filho direito)
                NodeRB<T, Value>* w = x->parent->left; // w é o irmão de x
                if (w->color == RED) { // Caso 1
                    w->color = BLACK;
                    x->parent->color = RED;
                    _rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) { // Caso 2
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) { // Caso 3
                        w->right->color = BLACK;
                        w->color = RED;
                        _leftRotate(w);
                        w = x->parent->left;
                    }
                    // Caso 4
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    _rightRotate(x->parent);
                    x = _root;
                }
            }
        }
        x->color = BLACK;
    }
    
    // Função auxiliar para imprimir a árvore em ordem
    void _print_in_order(NodeRB<T, Value>* node) const {
        if (node == _nil) return;
        _print_in_order(node->left);
        std::cout << node->data.first << ": " << node->data.second << std::endl;
        _print_in_order(node->right);
    }

    // Função auxiliar para mostrar a árvore de forma visual
    void bshow(NodeRB<T, Value> *n, std::string heranca) const {
        if (n != _nil) {
            bshow(n->right, heranca + "r");
            for (int i = 0; i < (int)heranca.size() - 1; i++) {
                std::cout << (heranca[i] != heranca[i + 1] ? "│   " : "    ");
            }
            if (heranca != "") {
                std::cout << (heranca.back() == 'r' ? "┌───" : "└───");
            }
            std::cout << n->data.first << (n->color == RED ? "[R]" : "[B]") << std::endl;
            bshow(n->left, heranca + "l");
        }
    }

    // Adicionar na seção 'private' de TreeRB.h

    void _get_all_elements(NodeRB<T, Value>* node, std::vector<std::pair<T, Value>>& elements) const {
        if (node == _nil) { // Usa o nó sentinela _nil para a condição de parada
            return;
        }
        // 1. Visita a subárvore esquerda
        _get_all_elements(node->left, elements);
        // 2. Adiciona o nó atual ao vetor
        elements.push_back(node->data); // Em sua TreeRB, o par é 'node->data'
        // 3. Visita a subárvore direita
        _get_all_elements(node->right, elements);
    }

public:
    // --- CONSTRUTOR E DESTRUTOR ---
    TreeRB() {
        _nil = new NodeRB<T, Value>();
        _nil->color = BLACK;
        _nil->left = _nil;
        _nil->right = _nil;
        _nil->parent = _nil;
        _root = _nil;
        _size = 0;
        _n_comp = 0;
        _n_rot = 0;
    }

    ~TreeRB() {
        _clear(_root);
        delete _nil;
    }


    void insert(const T& key, const Value& value) {
        NodeRB<T, Value>* parent = _nil;
        NodeRB<T, Value>* current = _root;

        while (current != _nil) {
            parent = current;
            _n_comp++; // Conta a comparação que será feita
            if (key < current->data.first) {
                current = current->left;
            } else if (key > current->data.first) {
                _n_comp++; // Conta a segunda comparação no caso de >
                current = current->right;
            } else {
                _n_comp++; // Conta a comparação final de igualdade
                current->data.second = value; // Chave já existe, atualiza o valor
                return;
            }
        }
        
        NodeRB<T, Value>* new_node = new NodeRB<T, Value>(key, value, parent, _nil, _nil, RED);

        if (parent == _nil) {
            _root = new_node;
        } else if (new_node->data.first < parent->data.first) {
            parent->left = new_node;
        } else {
            parent->right = new_node;
        }

        _size++;
        _fixUpInsert(new_node);
    }

    // Atualiza o valor de uma chave existente. Retorna true se a chave existe, false caso contrário.
    bool update(const T& key, const Value& value) {
        NodeRB<T, Value>* node = _search(_root, key);
        if (node != _nil) {
            node->data.second = value;
            return true;
        }
        return false;
    }

    // Remove um nó pela chave. Retorna true se removeu, false se não encontrou.
    bool remove(const T& key) {
        NodeRB<T, Value>* node_to_remove = _search(_root, key);
        if (node_to_remove == _nil) {
            return false; // Chave não encontrada
        }
        _remove(node_to_remove);
        _size--;
        return true;
    }

    // Limpa a árvore, removendo todos os nós.
    void clear() {
        _clear(_root);
        _root = _nil;
        _size = 0;
        _n_comp = 0;
        _n_rot = 0;
    }

    // Retorna um ponteiro para o valor se a chave for encontrada, ou nullptr caso contrário.
    Value* search(const T& key) {
        NodeRB<T, Value>* node = _search(_root, key);
        if (node != _nil) {
            return &node->data.second;
        }
        return nullptr;
    }

    // Versão const de search.
    const Value* search(const T& key) const {
        NodeRB<T, Value>* node = _search(_root, key);
        if (node != _nil) {
            return &node->data.second;
        }
        return nullptr;
    }

    // Verifica se a árvore contém uma determinada chave.
    bool contains(const T& key) const {
        return _search(_root, key) != _nil;
    }

    // Retorna o número de elementos.
    int size() const {
        return _size;
    }

    // Verifica se a árvore está vazia.
    bool empty() const {
        return _size == 0;
    }

    // --- MÉTODOS DE MÉTRICAS (PADRONIZADOS) ---

    int getComparisons() const {
        return _n_comp;
    }

    int getRotations() const {
        return _n_rot;
    }
    

    // Imprime a árvore em ordem.
    void print() const {
        _print_in_order(_root);
    }

    // Mostra a árvore de forma visual.
    void show() const {
        bshow(_root, "");
    }
    
    // Acessa um elemento. Lança exceção se a chave não existir.
    Value& at(const T& key) {
        NodeRB<T, Value>* result = _search(_root, key);
        if (result == _nil) {
            throw std::out_of_range("Key not found in the tree");
        }
        return result->data.second;
    }
    
    // Versão const de at.
    const Value& at(const T& key) const {
        NodeRB<T, Value>* result = _search(_root, key);
        if (result == _nil) {
            throw std::out_of_range("Key not found in the tree");
        }
        return result->data.second;
    }

    // Acessa ou insere um elemento se ele não existir.
    Value& operator[](const T& key) {
        NodeRB<T, Value>* node = _search(_root, key);
        if (node == _nil) {
            insert(key, Value{}); // Insere com valor padrão
            node = _search(_root, key); // Busca novamente após a inserção
        }
        return node->data.second;
    }

    std::vector<std::pair<T, Value>> get_all_elements() const {
        std::vector<std::pair<T, Value>> all_elements;
        all_elements.reserve(_size); // Otimização
        _get_all_elements(_root, all_elements);
        return all_elements;
    }
};
#endif