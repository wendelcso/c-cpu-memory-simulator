# C Virtual CPU & Memory Hierarchy Simulator

C simulator developed incrementally across the Computer Organization (BCC 266) assignments, progressing from a 3-address virtual CPU over flat RAM (TP1) to a 4-level LRU cache hierarchy (TP2) and a 5-level memory hierarchy with binary disk storage, interrupt handling, and hit/miss telemetry (TP3).

---

## 1. Problem Definition

The project models three incremental architectural stages of a stored-program computer:

1. **Stage 1 (`cpu_basic` — TP1):** Emulates a 3-address virtual processor connected to a 256-word integer RAM (`RAM`), executing high-level mathematical routines (matrix addition, multiplication, integer division, factorial, exponentiation, integer square/cube roots, primality, Fibonacci, integer logarithm, arithmetic progression, LCM, perfect numbers, and perfect squares) decomposed into primitive `ADD` (`opcode = 0`) and `SUB` (`opcode = 1`) instructions.
2. **Stage 2 (`cache_lru` — TP2):** Models a 4-level memory hierarchy (`L1 -> L2 -> L3 -> RAM`) using pointer-based register references (`memoriaBloco *`), explicit LRU index queues (`cacheUsadol1`, `cacheUsadol2`, `cacheUsadol3` updated via `change_lru()`), write-back tracking (`modificado`), and a formatted hit/miss/cost summary report.
3. **Stage 3 (`memory_hierarchy` — TP3):** Extends the simulator into a 5-tier storage hierarchy (`Cache L1 -> Cache L2 -> Cache L3 -> RAM -> External Disk`) partitioned into 4-word blocks (`BlocoMemoria`). On each instruction fetch/execution cycle, the CPU resolves three block/word operands through associative scans across caches and RAM down to a random-access binary disk file (`data/disco.dat`), tracks per-level hit/miss counts and access costs, and services hardware-style interrupts (`opcode = 2`) by saving counters, running an interrupt handler routine, and resuming the interrupted program.

---

## 2. Architecture & Directory Layout

```text
c-cpu-memory-simulator/
├── .gitattributes
├── .gitignore
├── Makefile
├── README.md
├── include/
│   ├── cache_lru/
│   │   └── sistema.h                  # Stage 2 structs (memoriaBloco, RAM, caches, cpu) and LRU API
│   ├── cpu_basic/
│   │   └── sistema.h                  # Stage 1 structs (Instrucao, RAM, CPU) and prototypes
│   └── memory_hierarchy/
│       ├── cpu.h                      # Cache init, 5-level lookup, promotion, and interrupts
│       ├── hd.h                       # Binary disk random-access block I/O prototypes
│       └── memoria.h                  # BlocoMemoria, Mem, Endereco, Instrucao, instGenerator
├── src/
│   ├── cache_lru/
│   │   ├── bloco.c                    # blocoVazio(), encontraMemoria(), memoryGet(), memoryMove()
│   │   ├── cache.c                    # iniciar_cache() and change_lru() queue updates
│   │   ├── gerador.c                  # instGenerator() writing data/instructions_tp2.txt
│   │   ├── main.c                     # Stage 2 driver: allocates RAM/caches, parses workload, runs iniciar()
│   │   ├── memoria.c                  # RAM allocation, random fill, zeroing, and printing
│   │   └── operacao.c                 # iniciar() fetch/execute loop and summary hit/miss report
│   ├── cpu_basic/
│   │   ├── main.c                     # Stage 1 entry point (runs opcode 6: 10^3 + HALT)
│   │   ├── programas.c                # 14 arithmetic/number-theory routines over ADD/SUB
│   │   └── sistema.c                  # RAM accessors and opcode dispatch loop (executarCPU)
│   ├── memory_hierarchy/
│   │   ├── cpu.c                      # maquina(), buscarNasMemorias(), replacement & interrupts
│   │   ├── hd.c                       # fseek/fread/fwrite block transfers on data/disco.dat
│   │   ├── main.c                     # Allocates C1/C2/C3/RAM, generates workload, runs maquina()
│   │   └── memoria.c                  # Memory initialization, printing, instGenerator(), file parser
│   └── tools/
│       └── disk_generator.c           # Generates 10,000-block random binary file data/disco.dat
├── data/
│   ├── .gitkeep                       # Keeps data/ tracked for runtime-generated files
│   └── results/
│       └── tabela_maquinas_tp3.xlsx   # Recorded benchmark spreadsheet for Machines 1–3
└── docs/
    └── TP3_BCC266_Specification.pdf   # BCC 266 TP3 assignment specification
```

### Execution Flow

1. `./bin/cpu_basic` runs the standalone Stage 1 CPU directly against the 256-word `RAM` array.
2. `./bin/cache_lru` generates `data/instructions_tp2.txt`, allocates a 1,000-block `RAM` (`DEFAULT = N_MEM`), initializes `L1`/`L2`/`L3` LRU queues, runs `iniciar()`, and prints final RAM contents plus a summary table of `HITS`/`MISSES` and total cost.
3. `./bin/disk_gen` creates `data/disco.dat` containing `10,000` blocks × `4` integers (`40,000` random `int` values in `[0, 9999]`).
4. `./bin/memory_sim` allocates `ram`, `cache1`, `cache2`, and `cache3`, generates `data/instructions.txt` via `instGenerator()`, parses instructions into `memInstrucoes`, opens `data/disco.dat` in `"r+b"` mode, and runs `maquina()`.
5. For each instruction (`opcode != -1`), `buscarNasMemorias()` searches `C1 -> C2 -> C3 -> RAM -> Disk`, promotes accessed blocks up to `C1` via swaps, updates hit/miss/cost counters, and executes `ADD` (`0`), `SUB` (`1`), or `INTERRUPT` (`2`).

---

## 3. Technical Decisions

### Stage 1: Virtual CPU (`cpu_basic`)
- **Instruction & Memory Model:** `Instrucao` holds four `int` fields (`opcode`, `add1`, `add2`, `add3`). `RAM` is a fixed `int memoria[256]` array (`inicializarRAM`, `escreverRAM`, `lerRAM`, `imprimirRAM`). `CPU` tracks `registrador1`, `registrador2`, `PC`, `Instrucao *programa`, and `tamanho`.
- **Opcode Table (`executarCPU`):**
  - `-1`: `HALT` (returns from execution loop)
  - `0` / `1`: `ADD` (`ram[add3] = ram[add1] + ram[add2]`) / `SUB` (`ram[add3] = ram[add1] - ram[add2]`)
  - `2`–`15`: Matrix addition (`programaSomaMatriz`), division (`programaDivisao`), multiplication (`programaMultiplicacao`), factorial (`programaFatorial`), exponentiation (`programaPotencia`), integer square root (`programaRaizQuadrada`), primality test (`programaNumeroPrimo`), Fibonacci (`programaFibonacci`), integer logarithm (`programaLogaritmo`), arithmetic progression (`programaPA`), LCM (`programaMMC`), integer cube root (`programaRaizCubica`), perfect number check (`programaNumeroPerfeito`), and perfect square check (`programaQuadradoPerfeito`).

### Stage 2: 4-Level Cache Simulator with LRU (`cache_lru`)
- **Block, Cache & CPU Structures:** `memoriaBloco` stores `int palavras[4]`, `int blocoEndereco` (`-1` when empty), and `int modificado`. `caches` embeds fixed arrays `cachel1[L1_MAX]`, `cachel2[L2_MAX]`, `cachel3[L3_MAX]` paired with LRU order arrays `cacheUsadol1`, `cacheUsadol2`, `cacheUsadol3`, hit/miss counters, and `custo`. `cpu` holds pointers `memoriaBloco *reg1, *reg2, *reg3` so `SOMA` (`0`) and `SUBTRAI` (`1`) mutate the promoted L1 block directly and mark `modificado = 1`.
- **Configured Sizes & Access Costs (`include/cache_lru/sistema.h`):**
  - Capacities & workload: `L1_MAX = 10`, `L2_MAX = 20`, `L3_MAX = 30`, `DEFAULT = N_MEM` (`1000` RAM blocks), `N_INST = 100`, `N_FOR = 5`, `N_PROB = 50`, `N_OPCODE = 2`, `N_WORD = 4`.
  - Access costs (`encontraMemoria` in `src/cache_lru/bloco.c`): `10` (L1), `110` (L2), `1110` (L3), and `10110` (RAM).
- **LRU Queue & Promotion (`cache.c` & `bloco.c`):** `change_lru()` shifts accessed slot indices to the tail of `cacheUsadol1/l2/l3`, while eviction reads the head (`cacheUsadol*[0]`). `memoryGet()` invokes `encontraMemoria()` and `memoryMove()` to move blocks from RAM through `L3 -> L2 -> L1` (or swap between adjacent cache levels) and writes dirty `L3` victims back to RAM (`tmp_l3.modificado == 1`).
- **Workload Generator (`src/cache_lru/gerador.c`):** Writes `100` instructions (`99` operations + trailing `-1:0:0:0:0:0:0` HALT) into `data/instructions_tp2.txt` with `N_PROB = 50` probability of repeating a 5-instruction block.

### Stage 3: 5-Level Memory Hierarchy (`memory_hierarchy`)
- **Block & Address Structures:** Each `BlocoMemoria` stores `int palavras[4]`, `endBloco` (`-1` when empty), `custo`, `cacheHit` (levels `1..5`), `bool atualizado` (dirty bit), and `clock_t clock`. Each `Endereco` pairs `endBloco` and `endPalavra` (`0..3`).
- **Configured Sizes & Access Costs (compile-time `#define` constants):**
  - Capacities (`src/memory_hierarchy/main.c`): `C1_TAM = 16`, `C2_TAM = 32`, `C3_TAM = 64`, `RAM_TAM = 100`, `QTD_INST = 1000`, `PROB = 50`.
  - Access costs (`src/memory_hierarchy/cpu.c`): `CUSTO_C1 = 50`, `CUSTO_C2 = 100`, `CUSTO_C3 = 200`, `CUSTO_RAM = 400`, `CUSTO_DISK = 800`.
- **Lookup, Replacement & Promotion:** `buscarNasMemorias()` performs sequential scans from `C1` through `RAM`, falling back to `data/disco.dat`. Victim slots are chosen by `verificaMaisVelho()`, which selects any empty slot (`endBloco == -1`) or the slot with the smallest `clock_t` timestamp. Hits at lower tiers swap upward step-by-step (`movDisktoRam -> movRamtoCache3 -> movCache3toCache2 -> movCache2toCache1`).
- **Binary Disk Random Access (`hd.c` & `disk_generator.c`):** `posNoArquivo()` computes byte offsets relative to `ftell(arquivo)` (`end.endBloco * sizeof(int) * 4`), and `leBlocoDisco()` / `salvaBlocoDisco()` read or write 4-integer blocks using `fseek(..., SEEK_CUR)`, `fread()`, and `fwrite()`.
- **Workload Generator (`instGenerator`):** Generates `data/instructions.txt` (1,000 instructions with `N_OPCODE = 3` -> opcodes `0..2`, `N_MEM = 1000` -> blocks `0..999`, `N_WORD = 4` -> words `0..3`) and `data/interrupcao.txt` (100 instructions with opcodes `0..1`). Parameter `prob` controls the percentage chance of inserting a repeating 5-instruction block (`N_FOR = 5`) to simulate temporal/spatial locality.
- **Interrupt Handling (`tratadorDeInstrucao`):** When `opcode == 2` is decoded in `maquina()`:
  1. `salvarDados()` persists `hitC1..hitDisk`, `missC1..missDisk`, and `custoT` to `data/dados.txt` and zeroes the global counters.
  2. `tratadorDeInstrucao()` generates `data/interrupcao.txt`, loads `20` instructions (`leInstrucoes("data/interrupcao.txt", 20, instrucoesInterrupcao)`), switches console output to red (`\033[31m`), and invokes `maquina()` recursively on the shared memory hierarchy.
  3. `guardarDados()` restores the saved hit/miss counters from `data/dados.txt` and accumulates the interrupt execution cost into `custoT`.

### Recorded Benchmark Results (`data/results/tabela_maquinas_tp3.xlsx`)
Experimental runs logged in the spreadsheet for `1,000` instructions using cost weights `C1=50`, `C2=100`, `C3=200`, `RAM=400`, `Disk=800`:

| Machine | C1 / C2 / C3 / RAM | Prob | C1 Hit Rate | C2 Hit Rate | C3 Hit Rate | RAM Hit Rate | Exec Time |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Máquina 1 | 16 / 32 / 64 / 100 | 1.0 | 0.99 | 0.01 | 0 | 0 | 184.10 |
| Máquina 1 | 16 / 32 / 64 / 100 | 0.5 | 0.58 | 63 | 0.1 | 0.01 | 418.75 |
| Máquina 1 | 16 / 32 / 64 / 100 | 0.1 | 0.09 | 0.12 | 0.01 | 0.01 | 5227.10 |
| Máquina 2 | 10 / 100 / 1000 / 10000 | 1.0 | 0.01 | 0.99 | 0 | 0 | 22.05 |
| Máquina 2 | 10 / 100 / 1000 / 10000 | 0.5 | 0.10 | 0.83 | 0.11 | 0 | 246.20 |
| Máquina 2 | 10 / 100 / 1000 / 10000 | 0.1 | 0.01 | 0.41 | 0.51 | 0.09 | 514.80 |
| Máquina 3 | 100 / 100 / 100 / 500 | 1.0 | 0.99 | 0 | 0 | 0 | 172.80 |
| Máquina 3 | 100 / 100 / 100 / 500 | 0.5 | 0.86 | 0.01 | 0.01 | 0.01 | 266.15 |
| Máquina 3 | 100 / 100 / 100 / 500 | 0.1 | 0.46 | 0.10 | 0.09 | 0.15 | 1108.45 |

---

## 4. Prerequisites & Environment Variables

### Prerequisites
- **C Compiler:** `gcc` supporting C99 or later
- **Build Tool:** GNU `make`
- **Shell Utilities:** POSIX shell (`sh`), `mkdir`, `rm` (Linux, macOS, WSL, or MSYS2 on Windows)
- **Optional:** `valgrind` for leak checking with `./bin/memory_sim_debug`

### Environment Variables
None. Neither binary reads or requires any environment variables; all parameters are defined as compile-time constants in source headers/entry points.

---

## 5. Installation, Build & Run Commands

### Build Targets

```bash
# Build all binaries (cpu_basic, cache_lru, memory_sim, disk_gen) into ./bin/
make

# Build individual targets
make bcpu        # Compiles ./bin/cpu_basic
make bcache      # Compiles ./bin/cache_lru
make bmem        # Compiles ./bin/memory_sim
make bdisk       # Compiles ./bin/disk_gen
make bmem-debug  # Compiles ./bin/memory_sim_debug with -g debug symbols

# Remove compiled binaries
make clean
```

### Execution Order & Commands

For the Stage 3 memory hierarchy simulator, generate `data/disco.dat` before running `memory_sim`:

```bash
# 1. Generate the 10,000-block binary disk image (data/disco.dat)
make run-disk

# 2. Run the Stage 3 5-level memory hierarchy simulator
make run

# Optional: run Stage 1 basic CPU simulator (computes 10^3 via opcode 6)
make run-cpu

# Optional: run Stage 2 4-level LRU cache simulator (TP2)
make run-cache
```

### Instruction File Format (`data/instructions.txt` / `data/interrupcao.txt`)

Each line encodes one 3-address instruction with colon-separated integers:

```text
<opcode>:<end1_bloco>:<end1_palavra>:<end2_bloco>:<end2_palavra>:<end3_bloco>:<end3_palavra>
```

Example:

```text
0:493:3:998:2:640:3
1:327:1:145:0:55:1
2:33:2:985:2:189:2
```

### Console Output Format (`./bin/memory_sim`)

Per-instruction telemetry printed during `maquina()` execution:

```text
===MÁQUINA SIMULADA - ORGANIZAÇÃO DE COMPUTADORES===

1 | OPCODE: 0
Custo ate o momento: 0
HIT C1  : 0 | MISS C1  : 3
HIT C2  : 0 | MISS C2  : 3
HIT C3  : 0 | MISS C3  : 3
HIT RAM : 3 | MISS RAM : 0
HIT DISK: 0 | MISS DISK: 0
```

When `opcode == 2` occurs, `INTERRUPÇÃO IDENTIFICADA` is printed, the interrupt routine executes in red ANSI text (`\033[31m`), and `FIM - TRATADOR DE INTERRUPÇÃO` marks the return to the main instruction stream.

### Console Output Format (`./bin/cache_lru`)

After printing `Programa terminou!!` and the RAM dump, Stage 2 outputs a summary report:

```text
*----------------------------------------------------------------------*
|                   HITS C1: <n>        MISSES C1: <n>                 |
|                   HITS C2: <n>        MISSES C2: <n>                 |
|                   HITS C3: <n>        MISSES C3: <n>                 |
*----------------------------------------------------------------------*

*-----------------------------------*
|    Custo total: <n>               |
*-----------------------------------*
```

---

## 6. Screenshots & Media

<!-- TODO: Capture terminal output from `./bin/memory_sim` showing per-instruction hit/miss telemetry and save to `docs/media/memory-sim-output.png` -->
![Memory Hierarchy Simulation Output](docs/media/memory-sim-output.png)

<!-- TODO: Capture ANSI-highlighted interrupt handler trace (`INTERRUPÇÃO IDENTIFICADA` -> `FIM - TRATADOR DE INTERRUPÇÃO`) and save to `docs/media/interrupt-trace.png` -->
![Interrupt Handler Execution Trace](docs/media/interrupt-trace.png)

<!-- TODO: Export chart/table view from `data/results/tabela_maquinas_tp3.xlsx` and save to `docs/media/benchmark-table.png` -->
![Machine Benchmark Comparison Table](docs/media/benchmark-table.png)

---

## 7. Limitations & Next Steps

### Known Technical Limitations
- **Compile-time configuration:** Cache sizes (`C1_TAM`, `C2_TAM`, `C3_TAM`), RAM size (`RAM_TAM`), instruction count (`QTD_INST`), and repetition probability (`PROB`) are `#define` macros in `src/memory_hierarchy/main.c` rather than CLI flags.
- **Pass-by-value register updates:** `buscarNasMemorias()` returns `BlocoMemoria` by value (`reg3`), so arithmetic writes to `reg3.palavras[...]` and `reg3.atualizado = true` in `maquina()` modify a local copy rather than the cached slot in `cache1`.
- **Evicted block write-back address:** `movDisktoRam()` calls `salvaBlocoDisco(disco, &ram->memoria[blocoMaisVelho], end)` using the incoming `end` instead of the evicted block's original `endBloco`, which can overwrite the requested disk block instead of the evicted one.
- **Non-reentrant interrupt state:** `salvarDados()` and `guardarDados()` persist global counters in `data/dados.txt` instead of an in-memory context stack, and `tratadorDeInstrucao()` generates 100 instructions in `data/interrupcao.txt` while `leInstrucoes()` loads 20.
- **Linear scans & coarse clock:** Cache/RAM lookups use $O(N)$ linear scans and `clock()` timestamps (which can tie within fast CPU bursts).
- **Stage 2 probabilistic lookup & promotion (`cache_lru`):** `memoryGet()` chooses the starting probe level (`L1`, `L2`, or `L3`) via `rand() % 100` rather than strictly probing `L1 -> L2 -> L3 -> RAM`, and `L3` hits promote only to `L2` rather than all the way to `L1`.
- **Stage 1 driver & primality state:** `src/cpu_basic/main.c` executes a hardcoded `10^3` instruction without an interactive menu, and `programaNumeroPrimo()` does not reinitialize `RAM[0]` before each candidate divisor loop.

### Next Steps
- Return `BlocoMemoria *` (or write back `reg3` to `cache1`) so modified words and `atualizado` flags persist through the hierarchy and write back cleanly to `ram->memoria[blocoMaisVelho].endBloco`.
- Replace global counters and `data/dados.txt` with a context struct/stack passed to `maquina()` and accept cache sizes, `QTD_INST`, `PROB`, and input paths via `argc`/`argv`.
- Replace `clock()` with a monotonic `uint64_t` access counter for deterministic LRU eviction and add a Makefile target for automated unit/regression tests.
