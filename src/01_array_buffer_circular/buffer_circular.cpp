#include "buffer_circular.h"

BufferCircular::BufferCircular(size_t tamanho)
    : capacidade_(tamanho), indiceAtual_(0), quantidadeInserida_(0) {
    dados_ = new float[capacidade_](); // aloca o array UMA vez, zerado
}

BufferCircular::~BufferCircular() {
    delete[] dados_; // libera a memória alocada no construtor
}

void BufferCircular::inserir(float leitura) {
    dados_[indiceAtual_] = leitura;

    // "anda" o índice; quando passa do fim, volta pro 0 -> é isso que
    // torna o buffer "circular" em vez de um array comum.
    indiceAtual_ = (indiceAtual_ + 1) % capacidade_;

    if (quantidadeInserida_ < capacidade_) {
        quantidadeInserida_++;
    }
}

float BufferCircular::media() const {
    if (quantidadeInserida_ == 0) return 0.0f;

    float soma = 0.0f;
    for (size_t i = 0; i < quantidadeInserida_; i++) {
        soma += dados_[i];
    }
    return soma / static_cast<float>(quantidadeInserida_);
}

bool BufferCircular::cheio() const {
    return quantidadeInserida_ == capacidade_;
}
