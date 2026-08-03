#ifndef FILA_EVENTOS_H
#define FILA_EVENTOS_H

#include <cstddef>

// Tipos de evento detectados pelo sensor de presença do gato.
enum class TipoEvento {
    GATO_CHEGOU,
    GATO_SAIU
};

// Um evento com o instante (simulado) em que aconteceu.
struct EventoGato {
    TipoEvento tipo;
    float timestamp; // segundos desde o início da simulação
};

// Fila circular de tamanho fixo para os eventos "gato chegou / gato saiu".
//
// Por que fila (FIFO) e não só reagir na hora / sobrescrever a última leitura?
// Porque o Arduino pode estar ocupado (ex: acionando o relé da válvula, que
// não é instantâneo) quando vários eventos acontecem em sequência. Guardando
// na ordem de chegada, o sistema processa exatamente na ordem real em que o
// gato chegou/saiu, sem perder nem inverter eventos.
//
//   indice:   [0]    [1]    [2]
//   eventos:  E1     E2     E3
//             ^frente       ^tras (próximo enfileirar entra aqui)
//
// Diferença importante em relação ao BufferCircular (módulo 01): lá, um
// valor novo SEMPRE sobrescrevia o mais antigo (isso era desejado, pra
// suavizar leituras). Aqui, se a fila estiver cheia, enfileirar() precisa
// RECUSAR o evento novo — sobrescrever um evento ainda não processado
// significa perder informação real (ex: perder um "gato saiu").
class FilaEventos {
public:
    explicit FilaEventos(size_t capacidade);
    ~FilaEventos();

    // Insere um evento no fim da fila. O(1).
    // Retorna false se a fila estiver cheia (evento é recusado, não sobrescreve).
    bool enfileirar(const EventoGato& evento);

    // Remove e devolve o evento mais antigo da fila (o do "frente"). O(1).
    // 'evento' recebe o valor removido. Retorna false se a fila estiver vazia
    // (nesse caso 'evento' não é modificado).
    bool desenfileirar(EventoGato& evento);

    // True quando não há nenhum evento na fila.
    bool vazia() const;

    // True quando a fila atingiu a capacidade máxima.
    bool cheia() const;

    // Quantos eventos estão na fila agora.
    size_t quantidade() const { return quantidade_; }

    size_t capacidade() const { return capacidade_; }

private:
    EventoGato* dados_;
    size_t capacidade_;
    size_t frente_;      // índice do próximo evento a ser removido
    size_t tras_;        // índice onde o próximo evento inserido vai entrar
    size_t quantidade_;  // quantos eventos estão guardados agora
};

#endif
