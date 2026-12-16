#ifndef SISTEMA_H
#define SISTEMA_H

// Definições para Instrucao
typedef struct {
    int add1;
    int add2;
    int add3;
    int opcode;
} Instrucao;

Instrucao criarInstrucao(int opcode, int add1, int add2, int add3);

// Definições para RAM
typedef struct {
    int memoria[256];
} RAM;

void inicializarRAM(RAM *ram);
void escreverRAM(RAM *ram, int endereco, int valor);
int lerRAM(RAM *ram, int endereco);
void imprimirRAM(const RAM *ram);

// Definições para CPU
typedef struct {
    int registrador1;
    int registrador2;
    int PC;
    Instrucao *programa;
    int tamanho;
} CPU;

void inicializarCPU(CPU *cpu, Instrucao *programa);
void executarPrograma(CPU *cpu, RAM *ram);
void executarCPU(CPU *cpu, RAM *ram);
void programaSomaMatriz(RAM *ram, CPU *cpu, int cardinalidade);
void programaDivisao(RAM *ram, CPU *cpu, int dividendo, int divisor);
void programaMultiplicacao(RAM *ram, CPU *cpu, int multiplicando, int multiplicador);
void programaFatorial(RAM *ram, CPU *cpu, int n);
void programaPotencia(RAM *ram, CPU *cpu, int base, int expoente);
void programaRaizQuadrada(RAM *ram, CPU *cpu, int numero);
void programaNumeroPrimo(RAM *ram, CPU *cpu, int numero);
void programaFibonacci(RAM *ram, CPU *cpu, int n);
void programaLogaritmo(RAM *ram, CPU *cpu, int numero, int base);
void programaPA(RAM *ram, CPU *cpu, int inicial, int razao);
void programaMMC(RAM *ram, CPU *cpu, int a, int b);
void programaRaizCubica(RAM *ram, CPU *cpu, int numero);
void programaNumeroPerfeito(RAM *ram, CPU *cpu, int numero);
void programaQuadradoPerfeito(RAM *ram, CPU *cpu, int numero);
#endif
