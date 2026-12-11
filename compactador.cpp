#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>

#include "compactador.h"

std::string limparPalavra(const std::string &palavraOriginal)
{
    std::string limpa = "";
    for (char c : palavraOriginal)
    {
        // Mantém apenas letras e números (ignora , . ; : ! ? etc.)
        if (std::isalnum(static_cast<unsigned char>(c)))
        {
            limpa += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return limpa;
}

void gerarSaidaCompactada(const std::string &nomeEntrada, const std::string &nomeSaida, const std::vector<PalavraFreq> &listaPalavras, int limite)
{
    std::ifstream entrada(nomeEntrada);
    std::ofstream saida(nomeSaida);

    if (!entrada.is_open() || !saida.is_open())
    {
        std::cerr << "Erro ao abrir arquivos para compactacao!" << std::endl;
        return;
    }

    std::string linha;
    // Lê linha por linha para preservar quebras de linha, espaços e pontuações
    while (std::getline(entrada, linha))
    {
        std::string palavraAtual = "";

        for (size_t i = 0; i <= linha.size(); i++)
        {
            // Enquanto for letra ou número, vai montando a palavra
            if (i < linha.size() && std::isalnum(static_cast<unsigned char>(linha[i])))
            {
                palavraAtual += linha[i];
            }
            else
            {
                // Encontrou espaço, pontuação ou fim da linha: processa a palavra acumulada
                if (!palavraAtual.empty())
                {
                    std::string limpa = limparPalavra(palavraAtual);
                    int indice = -1;

                    // Procura se a palavra está entre as mais frequentes (limite = 10)
                    for (int j = 0; j < limite; j++)
                    {
                        if (listaPalavras[j].palavra == limpa)
                        {
                            indice = j;
                            break;
                        }
                    }

                    if (indice != -1)
                    {
                        std::string codigo = (indice < 10 ? "d0" : "d") + std::to_string(indice);
                        saida << codigo;
                    }
                    else
                    {
                        saida << palavraAtual;
                    }
                    palavraAtual = "";
                }

                // Copia o espaço ou pontuação (vírgula, ponto final, etc.) sem alterar
                if (i < linha.size())
                {
                    saida << linha[i];
                }
            }
        }
        saida << "\n";
    }

    entrada.close();
    saida.close();
}