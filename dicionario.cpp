#include "dicionario.h"
#include "texto.h" // Necessário para usar limparPalavra
#include <algorithm>
#include <fstream>
#include <iostream>
#include <cctype>

bool compararFrequencia(const PalavraFreq& a, const PalavraFreq& b) {
    return a.frequencia > b.frequencia;
}

void ordenarPalavras(std::vector<PalavraFreq>& listaPalavras) {
    std::sort(listaPalavras.begin(), listaPalavras.end(), compararFrequencia);
}

bool gerarDicionario(const std::string& nomeArquivo, 
                     const std::vector<PalavraFreq>& listaPalavras, 
                     int limite) {
    std::ofstream arquivoDicionario(nomeArquivo);
    if (!arquivoDicionario.is_open()) {
        std::cerr << "Erro ao criar " << nomeArquivo << "!" << std::endl;
        return false;
    }

    int total = std::min(limite, static_cast<int>(listaPalavras.size()));
    for (int i = 0; i < total; i++) {
        std::string codigo = "d0" + std::to_string(i);
        arquivoDicionario << codigo << " " << listaPalavras[i].palavra << "\n";
    }

    arquivoDicionario.close();
    return true;
}

bool gerarSaidaCompactada(const std::string& arquivoEntrada,
                          const std::string& arquivoSaida,
                          const std::vector<PalavraFreq>& listaPalavras,
                          int limite) {
    std::ifstream entrada(arquivoEntrada);
    std::ofstream saida(arquivoSaida);

    if (!entrada.is_open() || !saida.is_open()) {
        std::cerr << "Erro ao abrir arquivos para compactacao!" << std::endl;
        return false;
    }

    int total = std::min(limite, static_cast<int>(listaPalavras.size()));
    char c;
    std::string palavraAtual = "";

    // Função auxiliar para processar e gravar uma palavra acumulada
    auto processarPalavra = [&]() {
        if (palavraAtual.empty()) return;

        std::string limpa = limparPalavra(palavraAtual);
        int indiceEncontrado = -1;

        for (int i = 0; i < total; i++) {
            if (listaPalavras[i].palavra == limpa) {
                indiceEncontrado = i;
                break;
            }
        }

        if (indiceEncontrado != -1) {
            saida << "d0" << indiceEncontrado;
        } else {
            saida << palavraAtual;
        }
        palavraAtual.clear();
    };

    // Lê caractere por caractere para preservar pontuações, espaços e quebras de linha
    while (entrada.get(c)) {
        if (std::isalnum(static_cast<unsigned char>(c))) {
            palavraAtual += c;
        } else {
            processarPalavra();
            saida << c; // Escreve a pontuação, espaço ou '\n' original
        }
    }
    processarPalavra(); // Caso o arquivo termine sem pontuação/espaço

    entrada.close();
    saida.close();
    return true;
}