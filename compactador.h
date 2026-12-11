#ifndef COMPACTADOR_H
#define COMPACTADOR_H

#include <string>
#include <vector>

struct PalavraFreq
{
    std::string palavra;
    int frequencia;
};

std::string limparPalavra(const std::string &palavraOriginal);
void gerarSaidaCompactada(const std::string &nomeEntrada, const std::string &nomeSaida, const std::vector<PalavraFreq> &listaPalavras, int limite);

#endif