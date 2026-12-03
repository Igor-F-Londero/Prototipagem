#ifndef BUFFER_CIRCULAR_H
#define BUFFER_CIRCULAR_H

#include <cstddef>

// Buffer circular de tamanho fixo para suavizar leituras do sensor HC-SR04.
//
// Por que "circular"? Porque em vez de criar um array novo toda hora,
// eu posso reaproveitar sempre o mesmo array em memória: quando chega no
// fim, volta pro início e sobrescreve o valor mais antigo.
//
//   indice:   [0]  [1]  [2]  [3]  [4]
//   valores:  30   28   31   29   ?     <- proxima leitura entra aqui e "indice" avança
//
class BufferCircular {
public:
    explicit BufferCircular(size_t tamanho);
    ~BufferCircular();

    // Insere uma nova leitura. O(1) - sempre grava numa posição e avança o índice.
    void inserir(float leitura);

    // Calcula a média das leituras válidas. O(N), mas N é fixo (ex: 5),
    // então na prática é uma constante -> "O(1) amortizado".
    float media() const;

    // True quando já temos leituras suficientes para confiar na média.
    bool cheio() const;

    size_t tamanho() const { return capacidade_; }

private:
    float* dados_;        // o array de fato, alocado uma única vez
    size_t capacidade_;    // N fixo (ex: 5 leituras)
    size_t indiceAtual_;   // onde a próxima leitura vai ser gravada
    size_t quantidadeInserida_; // quantas leituras já entraram (pra saber se já "encheu")
};

#endif
