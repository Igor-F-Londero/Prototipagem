# CatWater + Estrutura de Dados

Projeto de estudo criado para aprender Estrutura de Dados usando o **CatWater**
(torneira automática pra gato) como caso real. Cada pasta em `src/` é um módulo
independente: implementa uma estrutura de dados do zero e aplica ela em um
problema real do CatWater.

## Como rodar cada módulo

Cada módulo tem seu próprio `main.cpp` com uma simulação. Compile e rode assim:

```bash
g++ -std=c++17 -Wall src/01_array_buffer_circular/*.cpp -o build/01
./build/01
```

Ou use `Ctrl+Shift+B` no VS Code (task já configurada em `.vscode/tasks.json`).

## Roadmap — estrutura ⇄ problema do CatWater

| # | Estrutura | Onde entra no CatWater | Status |
|---|-----------|------------------------|--------|
| 01 | Array / Buffer Circular | Suavizar leituras do HC-SR04 (evitar abrir a válvula com leitura falsa) | ✅ pronto |
| 02 | Fila (Queue) | Fila de eventos "gato chegou / gato saiu" para não perder detecções rápidas | 🔜 próximo |
| 03 | Pilha (Stack) | Histórico "desfazer" de estados da válvula (debug / log reverso) | 🔜 |
| 04 | Lista Ligada | Histórico de visitas do gato com timestamp (tamanho dinâmico, sem limite fixo) | 🔜 |
| 05 | Árvore (BST) | Registro de consumo de água por horário, ordenado, pra achar rápido "quantas vezes bebeu entre 8h-12h" | 🔜 |
| 06 | Hash Table (map) | Configurações do sistema (distância limite, tempo de abertura da válvula, etc.) com acesso O(1) | 🔜 |

A ideia é ir abrindo um módulo por vez, entender a estrutura, ver a complexidade
(Big-O) de cada operação, e só then avançar pro próximo.

## Módulo 01 — Buffer Circular (Array de tamanho fixo)

**Problema real:** o HC-SR04 é barulhento — de vez em quando devolve uma leitura
totalmente errada (ex: 2cm quando o gato está a 30cm). Se você decidir "abrir
água" com base numa única leitura, a válvula vai ficar abrindo e fechando à toa.

**Solução:** guardar as últimas N leituras num array circular e decidir com
base na **média** delas, não numa leitura isolada.

Arquivos:
- `buffer_circular.h/.cpp` — a estrutura de dados em si
- `main.cpp` — simulação: gera leituras (com ruído) e mostra a decisão da válvula

Operações e complexidade:
- `inserir(valor)` → O(1) — sempre grava na posição atual e anda o índice
- `media()` → O(N) onde N é o tamanho do buffer (fixo, ex: 5) — na prática é O(1) porque N não cresce
- Espaço: O(N) fixo, não cresce com o tempo (diferença chave pra lista ligada, que veremos depois)
# Automa-o-com-arduino-CatWater-
