#include <iostream>
#include <vector>
#include "texto.h"
#include "dicionario.h"

int main() {
    // 1. Leitura e contagem (módulo texto)
    std::vector<PalavraFreq> listaPalavras = contarFrequencias("entrada.txt");
    if (listaPalavras.empty()) {
        return 1;
    }

    // 2. Ordenação e geração do dicionário (módulo dicionario)
    ordenarPalavras(listaPalavras);
    if (!gerarDicionario("dicionario.txt", listaPalavras, 10)) {
        return 1;
    }

    // 3. Geração do arquivo compactado (módulo dicionario)
    if (!gerarSaidaCompactada("entrada.txt", "saida_compactada.txt", listaPalavras, 10)) {
        return 1;
    }

    std::cout << "Dicionario e saida compactada gerados com sucesso!" << std::endl;
    return 0;
}