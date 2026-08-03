#include <iostream>
#include <random>
#include "buffer_circular.h"

// Simula o HC-SR04: o gato está fixo a 20cm da torneira, mas o sensor
// tem ruído e, de vez em quando, "erra feio" (leitura fantasma).
float simularLeituraSensor(std::mt19937& rng) {
    static std::normal_distribution<float> ruidoNormal(20.0f, 1.5f); // ruído normal
    static std::uniform_int_distribution<int> chanceErro(1, 20);      // 1 em 20 chances
    static std::uniform_real_distribution<float> valorErrado(0.0f, 5.0f);

    if (chanceErro(rng) == 1) {
        return valorErrado(rng); // leitura fantasma, tipo "2cm" do nada
    }
    return ruidoNormal(rng);
}

int main() {
    std::mt19937 rng(42); // seed fixa pra reprodutibilidade
    const float DISTANCIA_LIMITE_CM = 25.0f;

    BufferCircular buffer(5); // guarda as últimas 5 leituras

    std::cout << "Simulando 15 leituras do HC-SR04...\n\n";

    for (int i = 1; i <= 15; i++) {
        float leituraBruta = simularLeituraSensor(rng);
        buffer.inserir(leituraBruta);

        std::cout << "Leitura #" << i << " bruta: " << leituraBruta << " cm";

        if (buffer.cheio()) {
            float mediaAtual = buffer.media();
            bool abrirValvula = mediaAtual < DISTANCIA_LIMITE_CM;

            std::cout << " | media(5): " << mediaAtual << " cm"
                    << " | valvula: " << (abrirValvula ? "ABERTA" : "fechada");
        } else {
            std::cout << " | (enchendo o buffer...)";
        }
        std::cout << "\n";
    }

    std::cout << "\nRepare: leituras fantasmas isoladas NAO abrem/fecham a valvula sozinhas,\n"
                "porque a decisao usa a media das ultimas 5, nao uma leitura so.\n";

    return 0;
}
