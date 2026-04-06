#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <iostream>
#include <string>
#include "./AVLTree/ThreeAVL.hpp"
#include "./RBTree/TreeRB.hpp"
#include "./Hash_Chaining/Hash_Chaining.hpp" 
#include "./OpenHashTable/OpenHashTable.hpp"

template <typename EDType>
class Dictionary {
private:
    EDType _dictionary; // Armazena a instância da estrutura de dados escolhida

public:
    // Construtor padrão
    Dictionary() = default;


    void insert(const std::string& key, size_t value) {
        _dictionary.insert(key, value);
    }


    bool remove(const std::string& key) {
        return _dictionary.remove(key);
    }

    size_t* search(const std::string& key) {
        return _dictionary.search(key);
    }

    bool update(const std::string& key, size_t value) {
        return _dictionary.update(key, value);
    }

    void clear() {
        _dictionary.clear();
    }

    void print() const {
        _dictionary.print();
    }

    bool contains(const std::string& key) const {
        return _dictionary.contains(key);
    }

    bool empty() const {
        return _dictionary.empty();
    }

  
    size_t size() const {
        return _dictionary.size();
    }


    size_t getComparisons() const {
        return _dictionary.getComparisons();
    }
    

    size_t getRotations() const {
        return _dictionary.getRotations();
    }

    std::vector<std::pair<std::string, size_t>> get_all_elements() const {
    return _dictionary.get_all_elements();
}
};

#endif // DICTIONARY_H