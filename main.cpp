#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>


// 1. Struct exigida pelo desafio
struct PalavraFreq {
    std::string palavra;
    int frequencia;
};

// Função auxiliar: deixa tudo minúsculo e remove pontuações da palavra
std::string limparPalavra(const std::string& bruto) {
   std::string limpa = "";
    for (char c : bruto) {
        // Mantém apenas letras e números (ignora , . ; : ! ? etc.)
        if (std::isalnum(static_cast<unsigned char>(c))) {
            limpa += std::tolower(static_cast<unsigned char>(c));
        }
    }
    return limpa;
}

// Função de comparação para ordenar do maior para o menor
bool compararFrequencia(const PalavraFreq& a, const PalavraFreq& b) {
    return a.frequencia > b.frequencia;
}

int main() {
    std::ifstream arquivoEntrada("entrada.txt");
    if (!arquivoEntrada.is_open()) {
        std::cerr << "Erro ao abrir entrada.txt!" << std::endl;
        return 1;
    }

    std::vector<PalavraFreq> listaPalavras;
    std::string token;

    // 2. Leitura e contagem de frequência
    while (arquivoEntrada >> token) {
        std::string palavraLimpa = limparPalavra(token);
        
        // Se o token era apenas pontuação (ex: "-"), ignora
        if (palavraLimpa.empty()) continue;

        // Procura se a palavra já está no vetor
        bool encontrada = false;
        for (size_t i = 0; i < listaPalavras.size(); i++) {
            if (listaPalavras[i].palavra == palavraLimpa) {
                listaPalavras[i].frequencia++;
                encontrada = true;
                break;
            }
        }

        // Se não encontrou, adiciona como nova entrada
        if (!encontrada) {
            listaPalavras.push_back({palavraLimpa, 1});
        }
    }
    arquivoEntrada.close();

    // 3. Ordenar da mais frequente para a menos frequente
    std::sort(listaPalavras.begin(), listaPalavras.end(), compararFrequencia);

    // 4. Gerar o arquivo dicionario.txt (Top 10 palavras)
    std::ofstream arquivoDicionario("dicionario.txt");
    int limite = std::min(10, (int)listaPalavras.size()); // Garante que não estoura se houver menos de 10 palavras

    for (int i = 0; i < limite; i++) {
        // Formata o código como d00, d01, ..., d09
        std::string codigo = "d0" + std::to_string(i); 
        arquivoDicionario << codigo << " " << listaPalavras[i].palavra << "\n";
    }
    arquivoDicionario.close();

    // 5. TODO: Gerar o arquivo saida_compactada.txt
    // Dica: Reabra o "entrada.txt", leia palavra por palavra (ou linha por linha),
    // verifique se a versão limpa dela está entre as 10 primeiras do vetor `listaPalavras`.
    // Se estiver, grave o código (ex: "d00") mantendo a pontuação original do final da palavra!

    std::cout << "Contagem e dicionario gerados com sucesso!" << std::endl;
    return 0;
}