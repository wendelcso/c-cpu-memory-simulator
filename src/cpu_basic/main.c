#include "sistema.h"
#include <stdio.h>

int main() {
    // Inicializa RAM e CPU
    RAM ram;
    CPU cpu;

    inicializarRAM(&ram);
    Instrucao programaCPU[256];
    inicializarCPU(&cpu, programaCPU);
    

    cpu.programa[0] = criarInstrucao(6, 10, 3, 0);
    cpu.programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT
    cpu.tamanho = 2;
    executarCPU(&cpu, &ram);


    return 0;
}
