# Estrutura de Dados aplicada a um protótipo Arduino
 
Este é um projeto de estudo onde eu testo e aplico Estrutura de Dados em um caso real: um protótipo em Arduino de uma **torneira automática para gato**. Um sensor ultrassônico percebe quando o gato se aproxima e a água é liberada.
 
Cada pasta em `src/` é um módulo independente. Em cada uma eu implemento uma estrutura de dados do zero e uso ela para resolver um problema real do protótipo.
 
## Por que C/C++?
 
Estou fazendo tudo em C/C++ (compilando com `g++ -std=c++17`) porque é a linguagem mais parecida com a do Arduino. Dessa forma eu consigo testar cada estrutura direto no computador, sem precisar da placa, e depois levar o código para o Arduino com poucas mudanças.
 
Por isso também prefiro usar arrays de tamanho fixo e evitar alocação dinâmica sempre que der, já que a memória de um microcontrolador é bem limitada.
 
## O protótipo
 
| Componente | Para que serve |
|------------|----------------|
| Arduino | Controla a lógica do sistema |
| Sensor HC-SR04 | Mede a distância para saber se o gato está perto |
| Relé + válvula | Abre e fecha a passagem da água |
 
## Como rodar cada módulo
 
Cada módulo tem o seu próprio `main.cpp` com uma simulação. Para compilar e rodar, é só fazer assim (exemplo com o módulo 01):
 
```bash
mkdir -p build
g++ -std=c++17 -Wall src/01_array_buffer_circular/*.cpp -o build/01
./build/01
```
 
Também dá para usar `Ctrl+Shift+B` no VS Code, que já tem a task configurada em `.vscode/tasks.json`.
 
## Roadmap: qual estrutura resolve qual problema
 
| # | Estrutura | Onde entra no protótipo | Status |
|---|-----------|-------------------------|--------|
| 01 | Array / Buffer Circular | Suavizar as leituras do HC-SR04 para não abrir a válvula por causa de uma leitura falsa | ✅ pronto |
| 02 | Fila (Queue) | Guardar os eventos "gato chegou / gato saiu" para não perder detecções rápidas | ✅ pronto |
| 03 | Pilha (Stack) | Histórico de estados da válvula, com a opção de "desfazer" (útil para debug) | 🔜 |
| 04 | Lista Ligada | Histórico de visitas do gato com horário, sem limite fixo de tamanho | 🔜 |
| 05 | Árvore (BST) | Registro do consumo de água por horário, para responder rápido "quantas vezes ele bebeu entre 8h e 12h?" | 🔜 |
| 06 | Hash Table (map) | Configurações do sistema (distância limite, tempo de abertura da válvula etc.) com acesso O(1) | 🔜 |
 
A ideia é ir abrindo um módulo de cada vez: entender a estrutura, analisar a complexidade (Big-O) de cada operação e só então partir para a próxima.
 
---
 
## Módulo 01: Buffer Circular (array de tamanho fixo)
 
**O problema:** o HC-SR04 é meio barulhento. De vez em quando ele devolve uma leitura completamente errada, por exemplo 2 cm quando o gato está a 30 cm. Se eu decidir abrir a água com base em uma única leitura, a válvula vai ficar abrindo e fechando à toa.
 
**A solução:** guardar as últimas N leituras em um array circular e decidir pela **média** delas, e não por uma leitura isolada.
 
**Arquivos**
- `buffer_circular.h/.cpp`: a estrutura de dados em si
- `main.cpp`: simulação que gera leituras com ruído e mostra a decisão da válvula
 
**Operações e complexidade**
 
| Operação | Complexidade | Observação |
|----------|--------------|------------|
| `inserir(valor)` | O(1) | Grava na posição atual e avança o índice |
| `media()` | O(N) | N é o tamanho do buffer (fixo, por exemplo 5), então na prática é constante |
| Espaço | O(N) fixo | Não cresce com o tempo, e essa é a grande diferença para a lista ligada (módulo 04) |
 
---
 
## Módulo 02: Fila de Eventos (FIFO, array circular)
 
**O problema:** o Arduino pode estar ocupado, por exemplo acionando o relé da válvula (que não é instantâneo), enquanto o sensor detecta vários eventos seguidos: "gato chegou", "gato saiu", "gato chegou de novo". Se eu guardar só o último evento em uma variável, acabo perdendo ou embaralhando essa sequência.
 
**A solução:** uma fila FIFO (o primeiro que entra é o primeiro que sai), feita com um array circular de capacidade fixa. Assim os eventos são processados na mesma ordem em que aconteceram.
 
**Arquivos**
- `fila_eventos.h/.cpp`: a estrutura de dados em si
- `main.cpp`: simulação que enfileira eventos (inclusive o caso de fila cheia) e depois processa tudo em ordem FIFO
 
**Operações e complexidade**
 
| Operação | Complexidade | Observação |
|----------|--------------|------------|
| `enfileirar(evento)` | O(1) | Grava na posição `tras_` e avança o índice; recusa se a fila estiver cheia |
| `desenfileirar(evento)` | O(1) | Lê da posição `frente_` e avança o índice; recusa se a fila estiver vazia |
| `vazia()` / `cheia()` | O(1) | Compara direto com o contador `quantidade_` |
| Espaço | O(N) fixo | Igual ao buffer circular do módulo 01 |
 
> **Diferença importante em relação ao módulo 01:** lá, um valor novo sempre sobrescrevia o mais antigo, e isso era o comportamento desejado. Aqui, sobrescrever um evento que ainda não foi processado faria a gente perder informação real. Por isso a fila **recusa** novas inserções quando está cheia, em vez de sobrescrever.
 
