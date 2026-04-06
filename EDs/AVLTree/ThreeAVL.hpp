// árvore AVL de três caminhos
#ifndef THREEAVL_HPP
#define THREEAVL_HPP


#include <iostream>
#include "NodeAVL.hpp"
#include <utility> 
#include <stdexcept> 
#include <string>
#include <type_traits> 

template <typename T, typename Value> 

// Classe que representa um nó na árvore AVL
class ThreeAVL {
    private:
    NodeAVL<T, Value>* root; // Raiz da árvore
    int _size;               // Tamanho da arvore
    mutable int n_comp;     // contador de comparações
    int n_rotacao;          // contador de rotações


    // Função auxiliar para calcular a altura de um nó
    int _height(NodeAVL<T, Value>* node) const {
        // Se o nó for nulo, a altura é 0
        return node ? node->height : 0;
    }

    // Função auxiliar para calcular o fator de balanceamento de um nó
    int _balance(NodeAVL<T, Value>* node) {
        if (node == nullptr) return 0;
        // O fator de balanceamento é a diferença entre a altura da subárvore direita e a altura da subárvore esquerda
        return _height(node->right) - _height(node->left);
    }

    // Função que retorna o nó com a chave mais à direita
    NodeAVL<T, Value>* _max(NodeAVL<T, Value>* node) {
        if (node == nullptr) return nullptr;
        while (node->right != nullptr) {
            node = node->right;
        }
        return node;
    }

    // Função que retorna o nó com a chave mais à esquerda
    NodeAVL<T, Value>* _min(NodeAVL<T, Value>* node) {
        if (node == nullptr) return nullptr;
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Função auxiliar para imprimir a árvore
    void _print(NodeAVL<T, Value>* node) const
    {
        if (node == nullptr)
            return;

        _print(node->left); // Imprime a subárvore esquerda
        
        std::cout << node->key.first << ": " << node->key.second << std::endl;
        
        _print(node->right); // Imprime a subárvore direita
    }

    // Função para imprimir a árvore visualmente
    // A função bshow imprime a árvore de forma visual, mostrando a hierarquia dos nós
    // A função recebe um nó e uma string que representa a herança do nó na árvore
    void bshow(NodeAVL<T, Value>* node, std::string heranca) const
    {
        // Se o nó for nulo, imprime "#" e retorna
        if (node != nullptr && (node->left != nullptr || node->right != nullptr))
        {
            // Se o nó não for nulo e tiver filhos, imprime a subárvore esquerda
            bshow(node->right, heranca + "r");
        }
        // Imprime a herança do nó atual
        for (int i = 0; i < (int)heranca.size() - 1; i++)
        {
            std::cout << (heranca[i] != heranca[i + 1] ? "│   " : "    ");
        }
        // Se a herança não for vazia, imprime o prefixo de acordo com o último caractere da herança
        if (heranca != "")
        {
            std::cout << (heranca.back() == 'r' ? "┌───" : "└───");
        }
        // Se o nó for nulo, imprime "#" e retorna
        if (node == nullptr)
        {
            std::cout << "#" << std::endl;
            return;
        }
            std::cout << node->key.first << " (" << node->key.second << ")" << std::endl;

        // Se o nó não for nulo e tiver filhos, imprime a subárvore direita
        if (node != nullptr && (node->left != nullptr || node->right != nullptr))
        {
            bshow(node->left, heranca + "l");
        }
    }

    // Função auxiliar para limpar a árvore
    void _clear(NodeAVL<T, Value>* node)
    {
        if (node == nullptr)
            return;

        // Primeiro, limpe as subárvores à esquerda e à direita
        _clear(node->left);
        _clear(node->right);

        // Depois de limpar as subárvores, delete o nó atual
        delete node;
    }


    // -------- Rotações ---------


    // Função para rotacionar o nó para a direita
    NodeAVL<T, Value>* _rotateRight(NodeAVL<T, Value>* node){
        n_rotacao++;

        // A rotação para a direita envolve o nó atual e seu filho esquerdo
        // O filho esquerdo se torna o novo pai do nó atual
        NodeAVL<T, Value>* q = node->left;
        node->left = q->right;
        q->right = node;
        
        // Atualiza as alturas dos nós após a rotação
        // A altura do nó atual é a altura máxima entre seus filhos + 1
        node->height = std::max(_height(node->left), _height(node->right)) + 1;

        // A altura do nó q (que agora é o novo pai) é a altura máxima entre seus filhos + 1
        q->height = std::max(_height(q->left), _height(q->right)) + 1;

        return q;
    }

    //Função para rotacionar o nó para a esquerda
    NodeAVL<T, Value>* _rotateLeft(NodeAVL<T, Value>* node){
        n_rotacao++;
        NodeAVL<T, Value>* q = node->right;
        node->right = q->left;
        q->left = node;

        node->height = std::max(_height(node->left), _height(node->right)) + 1;
        q->height = std::max(_height(q->left), _height(q->right)) + 1;

        return q;
    }

    


    //Função que balanceia a arvore
    NodeAVL<T, Value>* _fixUpInsert(NodeAVL<T, Value>* node, T key) {
       // 1. Atualiza a altura do nó atual
    node->height = 1 + std::max(_height(node->left), _height(node->right));

    // 2. Calcula o fator de balanceamento
    int balance = _balance(node);

    // 3. Verifica e corrige o desbalanceamento
    // _balance = height(right) - height(left)

    // Caso Esquerda-Esquerda
    if (balance < -1 && key < node->left->key.first) {
        return _rotateRight(node);
    }

    // Caso Esquerda-Direita
    if (balance < -1 && key > node->left->key.first) {
        node->left = _rotateLeft(node->left);
        return _rotateRight(node);
    }

    // Caso Direita-Direita
    if (balance > 1 && key > node->right->key.first) {
        return _rotateLeft(node);
    }

    // Caso Direita-Esquerda
    if (balance > 1 && key < node->right->key.first) {
        node->right = _rotateRight(node->right);
        return _rotateLeft(node);
    }

    // Se não houver desbalanceamento, retorna o nó original
    return node;
    }
    

    // Função auxiliar para inserir um nó na árvore AVL
    // Esta função insere um novo nó com a chave e valor fornecidos na árvore AVL
    NodeAVL<T, Value>* _insert(NodeAVL<T, Value>* node, T key, Value value) {
        // 1. Se o nó atual for nulo, significa que encontramos a posição correta para inserir o novo nó
        // Cria um novo nó com a chave e valor fornecidos
        if (!node) {
            n_comp++;
            _size++;
            return new NodeAVL<T, Value>(key, value);
        }
        // 2. Se a chave for menor que a chave do nó atual, insere na subárvore esquerda
        if (key < node->key.first) {
            n_comp++;
            node->left = _insert(node->left, key, value);
        } 
        // 3. Se a chave for maior que a chave do nó atual, insere na subárvore direita
        else if (key > node->key.first) {
            n_comp+=2;
            node->right = _insert(node->right, key, value);
        } 
        // 4. Se a chave já existe, atualiza o valor
        else {
            n_comp+=3;
            // Se a chave já existe, atualiza o valor
            node->key.second = value;
            return node;
        }

        // Balanceia o nó atual
        return _fixUpInsert(node, key);
    }



    // Função auxiliar para corrigir o balanceamento após a remoção de um nó 
    // Esta função é chamada após a remoção de um nó para garantir que a árvore AVL permaneça balanceada
    NodeAVL<T, Value>* _fixUpRemove(NodeAVL<T, Value>* node) {
    // Se a árvore ficou vazia após a remoção
    if (node == nullptr) {
        return nullptr;
    }

    // 1. Atualiza a altura
    node->height = 1 + std::max(_height(node->left), _height(node->right));

    // 2. Calcula o fator de balanceamento
    int balance = _balance(node);

    // 3. Verifica e corrige o desbalanceamento

    // Caso rotação simples à esquerda
    if (balance > 1 && _balance(node->right) >= 0) {
        return _rotateLeft(node);
    }

    // Caso rotação dupla à esquerda
    if (balance > 1 && _balance(node->right) < 0) {
        node->right = _rotateRight(node->right);
        return _rotateLeft(node);
    }

    // Caso rotação simples à direita
    if (balance < -1 && _balance(node->left) <= 0) {
        return _rotateRight(node);
    }

    // Caso rotação dupla à direita
    if (balance < -1 && _balance(node->left) > 0) {
        node->left = _rotateLeft(node->left);
        return _rotateRight(node);
    }

    // Retorna o nó se estiver balanceado
    return node;
    }



    //Função auxiliar para remover um nó da árvore AVL 
    // Esta função remove o nó com a chave fornecida da árvore AVL
    NodeAVL<T, Value>* _remove(NodeAVL<T, Value>* node, T key) {
        // 1. Nó não encontrado
        if (node == nullptr) {
            n_comp++;
            return nullptr;
        }

        // 2. Procurando o nó a ser removido
        if (key < node->key.first) {
            n_comp++;
            node->left = _remove(node->left, key);
        } else if (key > node->key.first) {
            n_comp += 2;
            node->right = _remove(node->right, key);
        } 
        // 3. Nó encontrado! Agora vamos removê-lo.
        else {
            n_comp += 2; 

            // CASO 1: Nó com 0 ou 1 filho
            // (Isso cobre os casos de nó folha e nó com um único filho)
            if (node->left == nullptr || node->right == nullptr) {
                // Pega o filho que existe (ou nullptr se for nó folha)
                NodeAVL<T, Value>* temp = node->left ? node->left : node->right;

                delete node; // Libera a memória do nó atual
                _size--;     // Decrementa o tamanho da árvore

                // Retorna o filho (ou nullptr) para ser o novo nó nesta posição
                return temp; 
            }
            
            // CASO 2: Nó com 2 filhos
            else {
                // Encontra o sucessor in-order (o menor nó da subárvore direita)
                NodeAVL<T, Value>* successor = _min(node->right);

                // Copia o conteúdo (chave e valor) do sucessor para este nó
                node->key = successor->key;

                // Remove o sucessor da subárvore direita.
                // A chave do sucessor é usada para encontrá-lo e removê-lo.
                node->right = _remove(node->right, successor->key.first);
            }
        }

        // Após a remoção, o nó pode estar desbalanceado.
        // Retorna o nó após a tentativa de rebalanceamento.
        return _fixUpRemove(node);
    }



    // ---------- Função auxiliar para buscar um nó na árvore AVL ----------
    // Esta função procura um nó com a chave fornecida na árvore AVL
    NodeAVL<T, Value>* _search(T key) const {
        NodeAVL<T, Value>* current = root; 

        // Inicia a busca a partir da raiz
        while (current != nullptr) {
            n_comp++; // Conta uma comparação (de desigualdade ou igualdade)

            // Verifica se a chave atual é igual à chave procurada
            if (key == current->key.first) {
                // Chave encontrada
                return current;
            }
            
            n_comp++; // Conta a segunda comparação (direcional)

            // Se a chave procurada for menor que a chave atual, procura na subárvore esquerda
            if (key < current->key.first) {
                // Procura na subárvore esquerda
                current = current->left;
            } else {
                // Procura na subárvore direita
                current = current->right;
            }
        }
    // Se o loop terminar, a chave não foi encontrada
    return nullptr; 
}
    
    // Adicionar na seção 'private' de ThreeAVL.hpp

void _get_all_elements(NodeAVL<T, Value>* node, std::vector<std::pair<T, Value>>& elements) const {
    if (node == nullptr) {
        return;
    }
    // 1. Visita a subárvore esquerda
    _get_all_elements(node->left, elements);
    // 2. Adiciona o nó atual ao vetor
    elements.push_back(node->key); // 'node->key' já é o std::pair
    // 3. Visita a subárvore direita
    _get_all_elements(node->right, elements);
}


    public:
    // --- CONSTRUTOR E DESTRUTOR ---
    ThreeAVL() : root(nullptr), _size(0), n_comp(0), n_rotacao(0) {}

    ~ThreeAVL() {
        clear();
    }


    // Insere um par chave-valor. Se a chave já existir, atualiza o valor.
    // Usa 'const T&' para evitar cópias desnecessárias.
    void insert(const T& key, const Value& value) {
        root = _insert(root, key, value);
    }

    // Remove um nó pela chave. Retorna true se removeu, false se não encontrou.
    bool remove(const T& key) {
        int size_before = _size;
        root = _remove(root, key);
        return _size < size_before;
    }

    // Atualiza o valor de uma chave existente. Retorna true se a chave existe, false caso contrário.
    bool update(const T& key, const Value& value) {
        NodeAVL<T, Value>* node = _search(key); // Reutiliza a busca interna
        if (node != nullptr) {
            node->key.second = value; // Atualiza o valor no par
            return true;
        }
        return false;
    }

    // Limpa toda a árvore.
    void clear() {
        _clear(root);
        root = nullptr;
        _size = 0;
    }


    // Retorna um ponteiro para o valor se a chave for encontrada, ou nullptr caso contrário.
    Value* search(const T& key) {
        NodeAVL<T, Value>* node = _search(key);
        if (node != nullptr) {
            return &node->key.second; // Retorna o endereço do valor dentro do par
        }
        return nullptr;
    }

    // Versão const de search.
    const Value* search(const T& key) const {
        NodeAVL<T, Value>* node = _search(key);
        if (node != nullptr) {
            return &node->key.second;
        }
        return nullptr;
    }

    // Verifica se a árvore contém uma determinada chave.
    bool contains(const T& key) const {
        return _search(key) != nullptr;
    }
    
    // Retorna o número de elementos.
    int size() const {
        return _size;
    }

    // Verifica se a árvore está vazia. (Renomeado de isEmpty para empty)
    bool empty() const {
        return _size == 0;
    }

    // --- MÉTODOS DE MÉTRICAS (PADRONIZADOS) ---

    // Retorna o número de comparações de chaves.
    int getComparisons() const {
        return n_comp;
    }

    // Retorna o número de rotações. (Adicionado get)
    int getRotations() const {
        return n_rotacao;
    }

   
    // Imprime a árvore em ordem (in-order).
    void print() const {
        _print(root);
    }

    // Adicionar na seção 'public' de ThreeAVL.hpp

    std::vector<std::pair<T, Value>> get_all_elements() const {
        std::vector<std::pair<T, Value>> all_elements;
        all_elements.reserve(_size); // Otimização para evitar realocações
        _get_all_elements(root, all_elements);
        return all_elements;
    }
    
    // Acessa um elemento. Lança exceção se a chave não existir.
    Value& at(const T& key) {
        NodeAVL<T, Value>* node = _search(key);
        if (node == nullptr) {
            throw std::out_of_range("Key not found in tree.");
        }
        return node->key.second;
    }
    
    // Versão const de at.
    const Value& at(const T& key) const {
         NodeAVL<T, Value>* node = _search(key);
        if (node == nullptr) {
            throw std::out_of_range("Key not found in tree.");
        }
        return node->key.second;
    }
    
    // Comportamento PADRÃO do operator[]: acessa ou INSERE se não existir.
    Value& operator[](const T& key) {
        NodeAVL<T, Value>* node = _search(key);
        if (node == nullptr) {
            // Chave não existe, insere com valor padrão e busca de novo
            insert(key, Value{}); // Value{} cria um valor padrão (ex: 0 para int)
            node = _search(key);
        }
        return node->key.second;
    }
};

#endif // THREEAVL_HPP