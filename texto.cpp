#include "texto.h"
#include <fstream>
#include <iostream>
#include <cctype>

std::string limparPalavra(const std::string& bruto) {
    std::string limpa = "";
    for (char c : bruto) {
        if (std::isalnum(static_cast<unsigned char>(c))) {
            limpa += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return limpa;
}

std::vector<PalavraFreq> contarFrequencias(const std::string& nomeArquivo) {
    std::vector<PalavraFreq> listaPalavras;
    std::ifstream arquivoEntrada(nomeArquivo);

    if (!arquivoEntrada.is_open()) {
        std::cerr << "Erro ao abrir " << nomeArquivo << "!" << std::endl;
        return listaPalavras;
    }

    std::string token;
    while (arquivoEntrada >> token) {
        std::string palavraLimpa = limparPalavra(token);
        if (palavraLimpa.empty()) continue;

        bool encontrada = false;
        for (size_t i = 0; i < listaPalavras.size(); i++) {
            if (listaPalavras[i].palavra == palavraLimpa) {
                listaPalavras[i].frequencia++;
                encontrada = true;
                break;
            }
        }

        if (!encontrada) {
            listaPalavras.push_back({palavraLimpa, 1});
        }
    }

    arquivoEntrada.close();
    return listaPalavras;
}