#ifndef DICIONARIO_H
#define DICIONARIO_H

#include <string>
#include <vector>
#include "texto.h"

void ordenarPalavras(std::vector<PalavraFreq>& listaPalavras);

bool gerarDicionario(const std::string& nomeArquivo, 
                     const std::vector<PalavraFreq>& listaPalavras, 
                     int limite = 10);

// Lê o texto original, substitui as top palavras por códigos (d00..d09) e salva a saída
bool gerarSaidaCompactada(const std::string& arquivoEntrada,
                          const std::string& arquivoSaida,
                          const std::vector<PalavraFreq>& listaPalavras,
                          int limite = 10);

#endif