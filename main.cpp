#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include "compactador.h"

using namespace std;

// Função de comparação para ordenar do maior para o menor
bool compararFrequencia(const PalavraFreq &a, const PalavraFreq &b)
{
    return a.frequencia > b.frequencia;
}

int main()
{
    ifstream arquivoEntrada("entrada.txt");
    if (!arquivoEntrada.is_open())
    {
        cerr << "Erro ao abrir entrada.txt!" << endl;
        return 1;
    }

    vector<PalavraFreq> listaPalavras;
    string token;

    // 2. Leitura e contagem de frequência
    while (arquivoEntrada >> token)
    {
        string palavraLimpa = limparPalavra(token);

        // Se o token era apenas pontuação (ex: "-"), ignora
        if (palavraLimpa.empty())
            continue;

        // Procura se a palavra já está no vetor
        bool encontrada = false;
        for (size_t i = 0; i < listaPalavras.size(); i++)
        {
            if (listaPalavras[i].palavra == palavraLimpa)
            {
                listaPalavras[i].frequencia++;
                encontrada = true;
                break;
            }
        }

        // Se não encontrou, adiciona como nova entrada
        if (!encontrada)
        {
            listaPalavras.push_back({palavraLimpa, 1});
        }
    }
    arquivoEntrada.close();

    // 3. Ordenar da mais frequente para a menos frequente
    sort(listaPalavras.begin(), listaPalavras.end(), compararFrequencia);

    // 4. Gerar o arquivo dicionario.txt (Top 10 palavras)
    ofstream arquivoDicionario("dicionario.txt");
    int limite = min(10, (int)listaPalavras.size()); // Garante que não estoura se houver menos de 10 palavras

    for (int i = 0; i < limite; i++)
    {
        // Formata o código como d00, d01, ..., d09
        string codigo = "d0" + to_string(i);
        arquivoDicionario << codigo << " " << listaPalavras[i].palavra << "\n";
    }
    arquivoDicionario.close();

    // 5. Gerar o arquivo saida_compactada.txt
    gerarSaidaCompactada("entrada.txt", "saida_compactada.txt", listaPalavras, limite);

    cout << "Contagem, dicionario e arquivo compactado gerados com sucesso!" << endl;
    return 0;
}