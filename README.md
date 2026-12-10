## [📦] Compactador de Arquivos Textuais em C++ 
Compacta arquivos textuais a partir da contagem de palavras repetidas.
Utilizando uma técnica clássica na área da computação: 

Conta as palavras que mais se repetem e as substitui por códigos, criando um dicionário (palavra -> código)

O programa gera dois arquivos:
  - **O Dicionário:** contendo os códigos das palavras que mais se repetem.
  - **A Saída:** O texto original, mas com as palavras por seus índices do dicionário.

permitindo uma posterior descompactação.

---

### ⚙️ Como o Algoritmo Funciona

1. **Leitura e Normalização:** O texto de `entrada.txt` é lido e cada palavra é convertida para letras minúsculas sem pontuações para contagem exata de frequência.
2. **Ranking de Frequência:** As palavras são ordenadas da mais frequente para a menos frequente.
3. **Geração do Dicionário (`dicionario.txt`):** As 10 palavras mais recorrentes recebem códigos de `d00` a `d09`.
4. **Compactação (`saida_compactada.txt`):** O texto original é reescrito substituindo as palavras mapeadas pelos seus respectivos códigos, mantendo intactas as pontuações, espaços e quebras de linha.

---

### 🗂️ Estrutura e Modularização do Projeto

O código foi dividido em módulos coesos por contexto de responsabilidade para facilitar a organização, leitura e manutenção:

```text
Compactador-de-Arquivos-Textuais/
├── main.cpp              # Orquestra o fluxo principal de execução do programa
├── texto.h               # Declaração da struct PalavraFreq e funções de análise textual
├── texto.cpp             # Implementação da limpeza de strings e contagem de frequências
├── dicionario.h          # Declaração das funções de ordenação, dicionário e compactação
├── dicionario.cpp        # Implementação do ranking, geração do dicionário e saída compactada
├── entrada.txt           # Arquivo de texto original a ser compactado
├── dicionario.txt        # (Gerado) Tabela de mapeamento código -> palavra
└── saida_compactada.txt  # (Gerado) Texto compactado com os códigos do dicionário