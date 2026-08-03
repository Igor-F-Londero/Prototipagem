#include "fila_eventos.h"

FilaEventos::FilaEventos(size_t capacidade)
    : capacidade_(capacidade), frente_(0), tras_(0), quantidade_(0) {
    dados_ = new EventoGato[capacidade_];
}

FilaEventos::~FilaEventos() {
    delete[] dados_;
}

bool FilaEventos::enfileirar(const EventoGato& evento) {
    if (cheia()) {
        return false;
    }

    dados_[tras_] = evento;
    tras_ = (tras_ + 1) % capacidade_;
    quantidade_++;

    return true;
}

bool FilaEventos::desenfileirar(EventoGato& evento) {
    // TODO 1: se a fila estiver vazia, não tem o que remover (return false).
    if(vazia()){
        return false;
    }


    evento = dados_[frente_];
    frente_ = (frente_ + 1) % capacidade_;
    quantidade_--;

    return true;
}

bool FilaEventos::vazia() const {
    return quantidade_ == 0;
}

bool FilaEventos::cheia() const {

    return quantidade_ == capacidade_;
}
