# 🚢 Batalha Naval em C (Terminal)

Um jogo completo, interativo e moderno de **Batalha Naval** desenvolvido em **C (padrão C99)** para ser executado diretamente no terminal (Windows / Linux / macOS).

---

## 🎮 Funcionalidades Principais

- **2 Modos de Jogo**:
  - **Modo 1 - Jogador vs Computador (PvE)**: Enfrente uma Inteligência Artificial com algoritmos de caça por paridade (Hunt Mode) e perseguição direcionada ao acertar navios (Target Mode).
  - **Modo 2 - 2 Jogadores (PvP / Pass & Play)**: Jogue contra um amigo no mesmo computador com telas de transição para proteger as táticas de cada almirante.
- **Interface Terminal Colorida (ANSI & UTF-8)**:
  - Renderização dos tabuleiros lado a lado: **Seu Tabuleiro (Navios e Danos)** e **Radar de Ataque (Tiros no Inimigo)**.
  - Indicadores em tempo real do estado da frota inimiga e precisão dos disparos.
  - Animações e avisos visuais para acertos, erros na água e navios destruídos.
- **Posicionamento de Navios Flexível**:
  - **Posicionamento Manual**: Escolha as coordenadas (ex: `A1`, `D5`, `J10`) e orientação (`H` para horizontal ou `V` para vertical), com verificação de limites e colisões.
  - **Posicionamento Automático**: A frota é distribuída aleatoriamente em posições válidas de forma instantânea.
- **Frota Oficial (5 Navios)**:
  - **Porta-aviões** (5 células)
  - **Encouraçado** (4 células)
  - **Cruzador** (3 células)
  - **Submarino** (3 células)
  - **Destróier** (2 células)

---

## 📁 Estrutura do Código

```
batalhaNaval/
├── types.h         # Estruturas de dados, enums e constantes do jogo
├── ui.h / ui.c     # Interface de texto, cores ANSI, formatação e renderização dos tabuleiros
├── board.h / board.c # Lógica do tabuleiro, posicionamento, validação e processamento de tiros
├── ai.h / ai.c     # IA com modos Hunt (paridade) e Target (busca por vizinhos e alinhamento)
├── game.h / game.c # Fluxo de rodadas, controle de turnos, menus e condições de vitória
├── main.c          # Ponto de entrada do programa
├── Makefile        # Script de compilação via Make / GCC
├── build.bat       # Script para compilar e executar com 1 clique no Windows
└── README.md       # Documentação do projeto
```

---

## 🛠️ Como Compilar e Jogar

### Opção 1: Usando o script `build.bat` (Windows)
Basta dar um duplo clique no arquivo `build.bat` ou executá-lo no terminal:
```cmd
build.bat
```

### Opção 2: Compilando manualmente com GCC
No terminal (PowerShell, CMD ou Bash):
```bash
gcc -Wall -Wextra -O2 -std=c99 main.c ui.c board.c ai.c game.c -o batalha_naval.exe
./batalha_naval.exe
```

### Opção 3: Usando o `Makefile`
```bash
make
make run
```

---

## 🕹️ Como Jogar

1. No menu inicial, escolha o modo de jogo desejado.
2. Defina os nomes dos jogadores e a forma de posicionar a frota (Manual ou Automático).
3. No seu turno, digite a coordenada que deseja alvejar no radar inimigo (por exemplo: `B4`, `F10`, `A1`).
4. Legenda do Tabuleiro:
   - `~` : Água inexplorada
   - `S` : Seu navio intacto
   - `X` : Tiro certeiro / Navio danificado
   - `O` : Tiro na água (erro)
5. O primeiro a afundar todos os 5 navios da frota inimiga vence a batalha naval!
