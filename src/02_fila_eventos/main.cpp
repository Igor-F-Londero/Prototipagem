#include <iostream>
#include <vector>
#include "fila_eventos.h"

const char* nomeEvento(TipoEvento tipo) {
    return tipo == TipoEvento::GATO_CHEGOU ? "GATO_CHEGOU" : "GATO_SAIU";
}

int main() {
    FilaEventos fila(3); // capacidade pequena de propósito, pra forçar o caso de fila cheia

    // Eventos "brutos" detectados pelo sensor, na ordem em que aconteceram.
    // Timestamps simulados em segundos.
    std::vector<EventoGato> eventosDetectados = {
        {TipoEvento::GATO_CHEGOU, 0.5f},
        {TipoEvento::GATO_SAIU,   1.2f},
        {TipoEvento::GATO_CHEGOU, 1.4f},
        {TipoEvento::GATO_SAIU,   1.6f}, // esse pode não caber se a fila já estiver cheia
    };

    std::cout << "Enfileirando eventos detectados pelo sensor...\n\n";

    for (const auto& evento : eventosDetectados) {
        bool ok = fila.enfileirar(evento);
        std::cout << "enfileirar(" << nomeEvento(evento.tipo) << " @ t=" << evento.timestamp << "s) "
                  << (ok ? "-> OK" : "-> RECUSADO (fila cheia!)") << "\n";
    }

    std::cout << "\nFila tem " << fila.quantidade() << "/" << fila.capacidade() << " eventos.\n";

    std::cout << "\nAgora o Arduino processa a fila (ex: aciona a valvula) na ordem real:\n\n";

    EventoGato evento;
    while (fila.desenfileirar(evento)) {
        std::cout << "processando: " << nomeEvento(evento.tipo)
                  << " (aconteceu em t=" << evento.timestamp << "s)\n";
    }

    std::cout << "\nFila vazia? " << (fila.vazia() ? "sim" : "nao") << "\n";

    return 0;
}
