#include <iostream>
#include <fstream>      // Para ler e escrever em arquivos (ifstream, ofstream)
#include <string>
#include <vector>
#include <chrono>       // Para medir o tempo de execução
#include <algorithm>    // Para std::sort e std::transform
#include <cctype>       // Para std::tolower e std::isalpha

// Inclui a sua classe unificada e, por consequência, todas as EDs
#include "./EDs/Dictionary.h"


// FUNÇOES AUXILIARES

// Processa uma palavra, removendo caracteres não alfabéticos e convertendo para minúsculas.
std::string processar_palavra(const std::string& token) {
    std::string palavra_limpa;
    // Reserva espaço para evitar realocações, uma pequena otimização.
    palavra_limpa.reserve(token.length());

    for (char ch : token) {
        // Mantém apenas caracteres alfabéticos e o hífen.
        if (std::isalpha(static_cast<unsigned char>(ch)) || ch == '-') {
            palavra_limpa += std::tolower(static_cast<unsigned char>(ch));
        }
    }
    return palavra_limpa;
}

// Executa o teste de contagem de palavras com a estrutura de dados especificada.
template <typename DictType>
void executar_teste(const std::string& tipo_ed_str, const std::string& arquivo_entrada) {
    std::cout << "Processando '" << arquivo_entrada << "' com a estrutura '" << tipo_ed_str << "'..." << std::endl;

    // 1. Instancia o dicionário
    DictType dicionario;

    // 2. Abre o arquivo de entrada
    std::ifstream inputFile(arquivo_entrada);
    if (!inputFile.is_open()) {
        std::cerr << "Erro: Nao foi possivel abrir o arquivo de entrada '" << arquivo_entrada << "'" << std::endl;
        return;
    }

    // 3. Medição de tempo: marca o início
    auto start = std::chrono::high_resolution_clock::now();

    // 4. Loop principal: lê, processa e conta as palavras
    std::string token;
    while (inputFile >> token) {
        std::string palavra = processar_palavra(token);
        if (!palavra.empty()) {
            // Usa o search que retorna ponteiro para evitar try-catch
            size_t* contagem = dicionario.search(palavra);
            if (contagem != nullptr) {
                // Palavra já existe, atualiza o valor
                dicionario.update(palavra, *contagem + 1);
            } else {
                // Palavra nova, insere com contagem 1
                dicionario.insert(palavra, 1);
            }
        }
    }
    inputFile.close();

    // 5. Medição de tempo: marca o fim e calcula a duração
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start).count();

    // 6. Gera o arquivo de saída com os resultados
    salvar_resultados(dicionario, tipo_ed_str, arquivo_entrada, duration_ms);

    std::cout << "Processo concluido! Resultados salvos em 'saida_" << tipo_ed_str << ".txt'" << std::endl;
}

// Função para salvar os resultados em um arquivo
template <typename DictType>
void salvar_resultados(const DictType& dicionario, const std::string& tipo_ed, const std::string& arquivo_entrada, long long tempo_ms) {
    std::string nome_arquivo_saida = "saida_" + tipo_ed + ".txt";
    std::ofstream outputFile(nome_arquivo_saida);

    if (!outputFile.is_open()) {
        std::cerr << "Erro: Nao foi possivel criar o arquivo de saida '" << nome_arquivo_saida << "'" << std::endl;
        return;
    }

    // --- Escreve as métricas de desempenho no início do arquivo ---
    outputFile << "--- Analise de Desempenho ---" << std::endl;
    outputFile << "Arquivo de Entrada: " << arquivo_entrada << std::endl;
    outputFile << "Estrutura de Dados: " << tipo_ed << std::endl;
    outputFile << "Tempo de Processamento: " << tempo_ms << " ms" << std::endl;
    outputFile << "Total de Palavras Unicas: " << dicionario.size() << std::endl;
    outputFile << "Total de Comparacoes: " << dicionario.getComparisons() << std::endl;
    
    // Adiciona rotações apenas se a função existir (para árvores)
    // Isso é uma forma simples de checar. Para um código mais robusto,
    // seria necessário usar SFINAE ou concepts do C++17/20.
    if (tipo_ed == "avl" || tipo_ed == "rb") {
        outputFile << "Total de Rotacoes: " << dicionario.getRotations() << std::endl;
    }
    
    outputFile << "\n--- Tabela de Frequencia (Ordem Alfabetica) ---" << std::endl;
    
    auto todos_elementos = dicionario.get_all_elements();

    // Ordena o vetor de pares pela chave (a palavra)
    std::sort(todos_elementos.begin(), todos_elementos.end(), 
        [](const auto& a, const auto& b) {
            return a.first < b.first;
        });

    for (const auto& par : todos_elementos) {
        outputFile << par.first << " " << par.second << std::endl;
    }

    outputFile.close();
}

// --- FUNÇÃO PRINCIPAL ---

int main(int argc, char* argv[]) {
    // 1. VERIFICAÇÃO DOS ARGUMENTOS DA LINHA DE COMANDO
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <tipo_ed> <arquivo_entrada.txt>" << std::endl;
        std::cerr << "Tipos de ED disponiveis: avl, rb, hash_c, hash_o" << std::endl;
        return 1; // Retorna um código de erro
    }

    std::string tipo_ed = argv[1];
    std::string arquivo = argv[2];

    // 2. SELEÇÃO DA ESTRUTURA DE DADOS COM BASE NO ARGUMENTO
    // Chama a função de teste com o tipo de dicionário correto.
    if (tipo_ed == "avl") {
        executar_teste<Dictionary<ThreeAVL<std::string, size_t>>>(tipo_ed, arquivo);
    } else if (tipo_ed == "rb") {
        executar_teste<Dictionary<TreeRB<std::string, size_t>>>(tipo_ed, arquivo);
    } else if (tipo_ed == "hash_c") {
        executar_teste<Dictionary<Hash_Chaining<std::string, size_t>>>(tipo_ed, arquivo);
    } else if (tipo_ed == "hash_o") {
        executar_teste<Dictionary<OpenHashTable<std::string, size_t>>>(tipo_ed, arquivo);
    } else {
        std::cerr << "Erro: Tipo de estrutura de dados '" << tipo_ed << "' invalido." << std::endl;
        std::cerr << "Tipos disponiveis: avl, rb, hash_c, hash_o" << std::endl;
        return 1;
    }

    return 0; // Sucesso
}

