#include "sistema.h"
#include <stdio.h>

// Funções para Instrucao
Instrucao criarInstrucao(int opcode, int add1, int add2, int add3) {
    Instrucao inst;
    inst.opcode = opcode;
    inst.add1 = add1;
    inst.add2 = add2;
    inst.add3 = add3;
    return inst;
}

// Funções para RAM
void inicializarRAM(RAM *ram) {
    for (int i = 0; i < 256; i++) {
        ram->memoria[i] = 0;
    }
}

void escreverRAM(RAM *ram, int endereco, int valor) {
    if (endereco >= 0 && endereco < 256) {
        ram->memoria[endereco] = valor;
    } else {
        printf("Erro: Tentativa de acesso inválido na RAM no endereço %d\n", endereco);
    }
}

int lerRAM(RAM *ram, int endereco) {
    if (endereco >= 0 && endereco < 256) {
        return ram->memoria[endereco];
    } else {
        printf("Erro: Tentativa de leitura inválida na RAM no endereço %d\n", endereco);
        return 0;
    }
}

void imprimirRAM(const RAM *ram) {
    printf("RAM: [");
    for (int i = 0; i < 256; i++) {
        printf("%d", ram->memoria[i]);
        if (i < 255) {
            printf(", ");
        }
    }
    printf("]\n");
}

// Funções para CPU
void inicializarCPU(CPU *cpu, Instrucao *programa) {
    cpu->programa = programa;
}

void executarCPU(CPU *cpu, RAM *ram) {
    for (int i = 0; i < cpu->tamanho; i++) {
        Instrucao inst = cpu->programa[i];

        switch (inst.opcode) {
            case 0: // Soma
                ram->memoria[inst.add3] = ram->memoria[inst.add1] + ram->memoria[inst.add2];
                //printf("O resultado da soma é: %d\n", inst.add1 + inst.add2);
                break;

            case 1: // Subtração
                ram->memoria[inst.add3] = ram->memoria[inst.add1] - ram->memoria[inst.add2];
                //printf("O resultado da subtração é: %d\n", inst.add1 - inst.add2);
                break;

            case 2: // Soma de matrizes
                programaSomaMatriz(ram, cpu, inst.add1); // inst.add1 = cardinalidade da matriz
                break;

            case 3: // Divisão
                programaDivisao(ram, cpu, inst.add1, inst.add2); // inst.add1 = dividendo, inst.add2 = divisor
                break;

            case 4: // Multiplicação
                programaMultiplicacao(ram, cpu, inst.add1, inst.add2); // inst.add1 = multiplicando, inst.add2 = multiplicador
                break;

            case 5: // Fatorial
                programaFatorial(ram, cpu, inst.add1); // inst.add1 = número para calcular o fatorial
                break;
            case 6: //potência
                programaPotencia(ram, cpu, inst.add1, inst.add2);
                break;
            case 7://raiz quadrada
                programaRaizQuadrada(ram, cpu, inst.add1);
                break;
            case 8: //primo
                programaNumeroPrimo(ram, cpu, inst.add1);
                break;  
            case 9: //fibonacci
                programaFibonacci(ram,cpu, inst.add1); 
                break;
            case 10: //log
                programaLogaritmo(ram,cpu, inst.add1, inst.add2); 
                break;
            case 11: //pa
                programaPA(ram,cpu, inst.add1, inst.add2); 
                break;  
            case 12: //mmc
                programaMMC(ram,cpu, inst.add1, inst.add2); 
                break;   
            case 13: //mmc
                programaRaizCubica(ram,cpu, inst.add1); 
                break;  
            case 14: //perfeito
                programaNumeroPerfeito(ram,cpu, inst.add1); 
                break;
            case 15: //quadradoperfeito
                programaQuadradoPerfeito(ram,cpu, inst.add1); 
                break;                      
            case -1: // Halt
                return;

            default:
                printf("Opcode desconhecido: %d\n", inst.opcode);
                break;
        }
    }
}