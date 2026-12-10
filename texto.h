#ifndef TEXTO_H
#define TEXTO_H

#include <string>
#include <vector>

struct PalavraFreq {
    std::string palavra;
    int frequencia;
};

// Deixa tudo minúsculo e remove pontuações da palavra
std::string limparPalavra(const std::string& bruto);

// Lê o arquivo de entrada e conta quantas vezes cada palavra aparece
std::vector<PalavraFreq> contarFrequencias(const std::string& nomeArquivo);

#endif