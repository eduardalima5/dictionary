// Estrutura de dados para a tabela hash com encadeamento

#ifndef HASH_CHAINING_HPP
#define HASH_CHAINING_HPP

#include <iostream>
#include <list>
#include <vector>
#include <utility>
#include <stdexcept>
#include <cmath>
#include <functional>
#include <string>

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class Hash_Chaining {
private:
    size_t _num_elements;                                   // Número de elementos na tabela
    size_t _table_size;                                     // Tamanho da tabela hash
    std::vector<std::list<std::pair<Key, Value>>> _table;  // Tabela hash
    Hash _hash_function;                                    // Função hash para calcular o índice da chave
    float _max_load_factor;                                 // Fator de carga máximo antes de redimensionar a tabela
    mutable int _n_comp;                                    // 'mutable' para permitir modificação em métodos const


    // Método para encontrar o próximo número primo maior que n
    // Usado para redimensionar a tabela hash
    size_t get_next_prime(size_t n) const {
        // Função auxiliar para verificar se um número é primo
        if (n <= 1) return 2;
        size_t prime = n;
        bool found = false;
        while (!found) {
            prime++;
            bool is_prime = true;
            // Verifica se o número é par
            if (prime % 2 == 0 && prime != 2) {
                is_prime = false;
            } else {
                // Verifica se o número é divisível por números ímpares até a raiz quadrada
                for (int i = 3; i * i <= prime; i += 2) {
                    if (prime % i == 0) {
                        is_prime = false;
                        break;
                    }
                }
            }
            if (is_prime) found = true;  // Se encontrou um primo
        }
        return prime;
    }

    // Método para calcular o índice da tabela hash
    // Usa a função hash e o tamanho da tabela para garantir que o índice esteja dentro dos limites
    size_t hash_code(const Key& k) const {
        return _hash_function(k) % _table_size;
    }


    // Método para redimensionar a tabela hash
    // Aumenta o tamanho da tabela para o próximo número primo maior que o dobro do tamanho atual
    // Recalcula os índices e redistribui os elementos existentes
    void rehash() {
        size_t new_table_size = get_next_prime(_table_size * 2);
        std::vector<std::list<std::pair<Key, Value>>> new_table(new_table_size);
        
        for (const auto& bucket : _table) {
            for (const auto& pair : bucket) {
                size_t index = _hash_function(pair.first) % new_table_size;
                new_table[index].push_back(pair);
            }
        }
        _table = std::move(new_table); // Troca eficiente sem delete/new
        _table_size = new_table_size;
    }


public:
    // Construtor
    Hash_Chaining(size_t tableSize = 19) {
        _table_size = get_next_prime(tableSize);
        _table.resize(_table_size);
        _num_elements = 0;
        _max_load_factor = 0.75f;
        _n_comp = 0;
    }

    // Destrutor
    ~Hash_Chaining() = default;

    // Retorna o número de elementos na tabela.
    size_t size() const {
        return _num_elements;
    }

    // Verifica se a tabela está vazia.
    bool empty() const {
        return _num_elements == 0;
    }

    // Remove todos os elementos da tabela.
    void clear() {
        for (auto& bucket : _table) {
            bucket.clear();
        }
        _num_elements = 0;
    }

    // Insere um par chave-valor. Se a chave já existir, o valor é atualizado.
    void insert(const Key& k, const Value& v) {
        size_t index = hash_code(k);
        for (auto& pair : _table[index]) {
            _n_comp++;
            if (pair.first == k) {
                pair.second = v; // Atualiza o valor se a chave já existe
                return;
            }
        }

        // Se a chave não foi encontrada, verifica o fator de carga e insere
        if (static_cast<float>(_num_elements + 1) / _table_size > _max_load_factor) {
            rehash();
            index = hash_code(k); // Recalcula o índice após o rehash
        }
        _table[index].emplace_back(k, v);
        _num_elements++;
    }

    // Atualiza o valor de uma chave existente. Retorna true se a chave foi encontrada e atualizada, false caso contrário.
    bool update(const Key& k, const Value& v) {
        size_t index = hash_code(k);
        for (auto& pair : _table[index]) {
            _n_comp++;
            if (pair.first == k) {
                pair.second = v;
                return true;
            }
        }
        return false; // Chave não encontrada
    }

    // Remove um elemento pela chave. Lança exceção se a chave não for encontrada.
    void remove(const Key& k) {
        size_t index = hash_code(k);
        auto& bucket = _table[index];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            _n_comp++;
            if (it->first == k) {
                bucket.erase(it);
                _num_elements--;
                return;
            }
        }
        throw std::out_of_range("Key not found for removal");
    }

    // Busca uma chave e retorna um ponteiro para o valor. Retorna nullptr se não encontrar. (Versão não-const)
    Value* search(const Key& k) {
        size_t index = hash_code(k);
        for (auto& pair : _table[index]) {
            _n_comp++;
            if (pair.first == k) {
                return &pair.second;
            }
        }
        return nullptr;
    }

    // Busca uma chave e retorna um ponteiro constante para o valor. Retorna nullptr se não encontrar. (Versão const)
    const Value* search(const Key& k) const {
        size_t index = hash_code(k);
        for (const auto& pair : _table[index]) {
            _n_comp++;
            if (pair.first == k) {
                return &pair.second;
            }
        }
        return nullptr;
    }

    // Verifica se uma chave existe na tabela.
    bool contains(const Key& k) const {
        return search(k) != nullptr;
    }

    // Retorna o número de comparações de chaves realizadas.
    int getComparisons() const {
        return _n_comp;
    }

    size_t getRotations() const {
        return 0; 
    }

    // Imprime o conteúdo da tabela hash no console.
    void print() const {
        std::cout << "--- Tabela Hash (Encadeamento) ---" << std::endl;
        std::cout << "Tamanho da Tabela: " << _table_size << std::endl;
        std::cout << "Numero de Elementos: " << _num_elements << std::endl;
        for (size_t i = 0; i < _table.size(); ++i) {
            if (!_table[i].empty()) {
                std::cout << "Index [" << i << "]: ";
                for (const auto& pair : _table[i]) {
                    std::cout << "-> {" << pair.first << ": " << pair.second << "} ";
                }
                std::cout << std::endl;
            }
        }
        std::cout << "------------------------------------" << std::endl;
    }
    
    // Retorna todos os elementos da tabela em um vetor de pares.
    std::vector<std::pair<Key, Value>> get_all_elements() const {
        std::vector<std::pair<Key, Value>> all_elements;
        all_elements.reserve(size());
        for (const auto& bucket : _table) {
            for (const auto& pair : bucket) {
                all_elements.push_back(pair);
            }
        }
        return all_elements;
    }
};

#endif // HASH_CHAINING_HPP