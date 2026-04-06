// Estrutura de dados: Implementação de uma tabela hash aberta (Open Hash Table) com sondagem linear.
#ifndef OPEN_HASH_TABLE_HPP
#define OPEN_HASH_TABLE_HPP

#include <iostream>
#include <vector>
#include <utility>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <string>

template <typename T, typename Value, typename Hash = std::hash<T>>
class OpenHashTable {
private:
    enum class Status { EMPTY, OCCUPIED, DELETED };

    struct Entry {
        T key;
        Value value;
        Status status = Status::EMPTY;
    };

    size_t _num_elements;
    size_t _table_size;
    std::vector<Entry> _table;
    Hash _hash_function;
    float _max_load_factor;
    mutable size_t _n_comp;

    // Retorna a posição da chave k, ou onde ela deveria ser inserida.
    // Retorna _table_size se a tabela estiver cheia de itens não-vazios.
    size_t _find_pos(const T& k) const {
        size_t offset = 0;
        size_t current_pos = _hash_function(k) % _table_size;

        while (_table[current_pos].status != Status::EMPTY) {
            if (_table[current_pos].status == Status::OCCUPIED) {
                _n_comp++; // Conta a comparação que estamos prestes a fazer
                if (_table[current_pos].key == k) {
                    return current_pos; // Chave encontrada
                }
            }
            offset++;
            current_pos = (_hash_function(k) + offset) % _table_size;

            if (offset >= _table_size) {
                return _table_size; // Tabela cheia, impossível encontrar/inserir.
            }
        }
        return current_pos; // Encontrou um slot EMPTY, posição ideal para inserção.
    }

    void _rehash() {
        std::vector<Entry> old_table = std::move(_table);
        _table_size = get_next_prime(_table_size * 2);
        clear(); // Limpa a tabela e reseta os contadores
        _table.resize(_table_size);

        for (const auto& entry : old_table) {
            if (entry.status == Status::OCCUPIED) {
                insert(entry.key, entry.value);
            }
        }
    }

    size_t get_next_prime(size_t n) const {
        if (n <= 1) return 2;
        size_t prime = n;
        while (true) {
            prime++;
            bool is_prime = true;
            for (size_t i = 2; i * i <= prime; ++i) {
                if (prime % i == 0) {
                    is_prime = false;
                    break;
                }
            }
            if (is_prime) return prime;
        }
    }

public:
    explicit OpenHashTable(size_t tableSize = 19) {
        _num_elements = 0;
        _table_size = get_next_prime(tableSize);
        _table.resize(_table_size);
        _max_load_factor = 0.75f;
        _n_comp = 0;
    }

    ~OpenHashTable() = default;

    void clear() {
        _num_elements = 0;
        _n_comp = 0;
        for (auto& entry : _table) {
            entry.status = Status::EMPTY;
        }
    }

    void insert(const T& k, const Value& v) {
        size_t pos = _find_pos(k);

        // Se a busca circulou a tabela inteira, ela está cheia.
        if (pos == _table_size) {
            _rehash();
            pos = _find_pos(k);
        }

        if (_table[pos].status != Status::OCCUPIED) {
            _table[pos] = {k, v, Status::OCCUPIED};
            _num_elements++;

            // Verifica o fator de carga APÓS inserir um novo elemento
            if (load_factor() >= _max_load_factor) {
                _rehash();
            }
        } else {
            _table[pos].value = v; // Apenas atualiza o valor se a chave já existe
        }
    }

    bool remove(const T& k) {
        size_t pos = _find_pos(k);
        if (pos < _table_size && _table[pos].status == Status::OCCUPIED) {
            _table[pos].status = Status::DELETED;
            _num_elements--;
            return true;
        }
        return false;
    }

    // Versão const de at()
    const Value& at(const T& k) const {
        size_t pos = _find_pos(k);
        if (pos < _table_size && _table[pos].status == Status::OCCUPIED) {
            return _table[pos].value;
        }
        throw std::out_of_range("Key not found");
    }


     // Acessa o valor. Lança exceção se a chave não for encontrada. (Estilo std::map::at)
    Value& at(const T& k) {
        size_t pos = _find_pos(k);
        if (pos < _table_size && _table[pos].status == Status::OCCUPIED) {
            return _table[pos].value;
        }
        throw std::out_of_range("Key not found");
    }

    Value* search(const T& k) {
        size_t pos = _find_pos(k);
        // A chave só é válida se a posição for dentro da tabela e o status for OCCUPIED
        if (pos < _table_size && _table[pos].status == Status::OCCUPIED) {
            return &_table[pos].value;
        }
        return nullptr;
    }

    bool update(const T& k, const Value& v) {
        size_t pos = _find_pos(k);

        // A chave só pode ser atualizada se a posição for válida e o status for OCCUPIED
        if (pos < _table_size && _table[pos].status == Status::OCCUPIED) {
            _table[pos].value = v;
            return true;
        }

        return false; // Chave não foi encontrada, portanto, não foi atualizada.
    }
    
    // Acessa ou insere um valor (Estilo std::map::operator[])
    Value& operator[](const T& k) {
        size_t pos = _find_pos(k);

        if (pos == _table_size || _table[pos].status != Status::OCCUPIED) {
             // Potencial inserção, verifica o fator de carga antes
            if (load_factor() >= _max_load_factor || pos == _table_size) {
                _rehash();
                pos = _find_pos(k);
            }
            
            if(_table[pos].status != Status::OCCUPIED) {
               _table[pos] = {k, Value{}, Status::OCCUPIED};
               _num_elements++;
            }
        }
        return _table[pos].value;
    }

    bool contains(const T& k) const {
        size_t pos = _find_pos(k);
        return (pos < _table_size) && (_table[pos].status == Status::OCCUPIED);
    }
    
    bool empty() const {
        return _num_elements == 0;
    }

    size_t size() const { return _num_elements; }
    
    size_t getComparisons() const { return _n_comp; }

    size_t getRotations() const {
        return 0;
    }   

    float load_factor() const {
        return (_table_size == 0) ? 0.0f : static_cast<float>(_num_elements) / _table_size;
    }

    void print() const {
        std::vector<std::pair<T, Value>> elements = get_all_elements();
        std::sort(elements.begin(), elements.end());

        std::cout << "--- Tabela de Frequencia (Ordem Alfabetica) ---" << std::endl;
        for (const auto& entry : elements) {
            std::cout << entry.first << ": " << entry.second << std::endl;
        }
        std::cout << "---------------------------------------------" << std::endl;
    }

    std::vector<std::pair<T, Value>> get_all_elements() const {
        std::vector<std::pair<T, Value>> elements;
        elements.reserve(_num_elements);
        for (const auto& entry : _table) {
            if (entry.status == Status::OCCUPIED) {
                elements.emplace_back(entry.key, entry.value);
            }
        }
        return elements;
    }
};

#endif // OPEN_HASH_TABLE_HPP