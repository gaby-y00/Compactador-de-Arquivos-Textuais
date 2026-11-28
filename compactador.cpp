#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "compactador.h"

std::string limparPalavra(const std::string& palavraOriginal) {
    std::string limpa = "";
    for (char c : palavraOriginal) {
        // Mantém apenas letras e números (ignora , . ; : ! ? etc.)
        if (std::isalnum(static_cast<unsigned char>(c))) {
            limpa += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return limpa;
}

