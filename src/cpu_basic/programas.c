#include "sistema.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void programaSomaMatriz(RAM *ram, CPU *cpu, int cardinalidade) {
    if (cardinalidade * cardinalidade * 3 > 256) {
        printf("Erro: Cardinalidade excede a capacidade da RAM. Máximo permitido: %d.\n", 256 / 3);
        return;
    }

    int matriz1[cardinalidade][cardinalidade];
    int matriz2[cardinalidade][cardinalidade];

    // Inicializa gerador de números aleatórios
    srand(time(NULL));

    // Gerar valores aleatórios para as matrizes
    for (int i = 0; i < cardinalidade; i++) {
        for (int j = 0; j < cardinalidade; j++) {
            matriz1[i][j] = rand() % 100;
            matriz2[i][j] = rand() % 100;
        }
    }

    // Inicializar RAM para armazenar matrizes
    inicializarRAM(ram);
    int endRam = 0;

    // Copiar matriz1 para a RAM
    for (int i = 0; i < cardinalidade; i++) {
        for (int j = 0; j < cardinalidade; j++) {
            cpu->registrador1 = matriz1[i][j];
            escreverRAM(ram, endRam++, cpu->registrador1);
        }
    }

    // Copiar matriz2 para a RAM
    for (int i = 0; i < cardinalidade; i++) {
        for (int j = 0; j < cardinalidade; j++) {
            cpu->registrador2 = matriz2[i][j];
            escreverRAM(ram, endRam++, matriz2[i][j]);
        }
    }

    // Realizar a soma elemento a elemento e armazenar na RAM
    int delta = cardinalidade * cardinalidade; // Offset entre as matrizes
    for (int i = 0; i < cardinalidade; i++) {
        for (int j = 0; j < cardinalidade; j++) {
            int pos = i * cardinalidade + j;
            Instrucao soma = criarInstrucao(0, pos, pos + delta, pos + 2 * delta);
            cpu->programa[0] = soma;
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT
            cpu->tamanho = 2;
            cpu->PC = 0; // Reinicia o PC
            executarCPU(cpu, ram);
        }
    }
    imprimirRAM(ram);

    // Exibe a matriz somada
    printf("Matriz somada:\n");
    int resultado;
    for (int i = 0; i < cardinalidade; i++) {
        for (int j = 0; j < cardinalidade; j++) {
            int pos = 2 * cardinalidade * cardinalidade + i * cardinalidade + j;
            cpu->registrador1 = lerRAM(ram, pos);
            resultado = cpu->registrador1;
            printf("%d ", resultado);
        }
        printf("\n");
    }
}
void programaFatorial(RAM *ram, CPU *cpu, int numero) {
    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa RAM e registradores
    cpu->registrador1 = 1; // RAM[0] = Acumulador (resultado parcial)
    escreverRAM(ram, 0, cpu->registrador1);

    // Loop principal para calcular o fatorial
    for (int i = 2; i <= numero; i++) {
        int acumulador = 0; // Temporário para armazenar o resultado da "multiplicação simulada"
        for (int j = 0; j < i; j++) {
            cpu->registrador1 = lerRAM(ram,0);
            acumulador += cpu->registrador1; // Acumula o resultado da soma
        }

        // Atualiza o acumulador principal
        escreverRAM(ram, 0, acumulador);
    }

    // Resultado final armazenado em RAM[0]
    cpu->registrador2 = lerRAM(ram,0);
    int resultado = cpu->registrador2;
    printf("O fatorial de %d é: %d\n", numero, resultado);
}




void programaDivisao(RAM *ram, CPU *cpu, int dividendo, int divisor) {
    if (divisor == 0) {
        printf("Erro: Divisão por zero.\n");
        return;
    }

    inicializarRAM(ram);
    cpu->registrador1 = dividendo;
    cpu->registrador2 = divisor;
    escreverRAM(ram, 0, cpu->registrador1); // RAM[0] = dividendo
    escreverRAM(ram, 1, cpu->registrador2);  // RAM[1] = divisor
    escreverRAM(ram, 2, 0);        // RAM[2] = contador de divisões

    while (lerRAM(ram, 0) >= lerRAM(ram, 1)) {
        // RAM[0] -= RAM[1] (subtração do divisor do dividendo)
        Instrucao sub = criarInstrucao(1, 0, 1, 0);
        // RAM[2] += 1 (incrementa o contador)
        Instrucao inc = criarInstrucao(0, 2, 3, 2); // RAM[3] = 1 é constante para incremento
        escreverRAM(ram, 3, 1);

        cpu->programa[0] = sub;
        cpu->programa[1] = inc;
        cpu->programa[2] = criarInstrucao(-1, 0, 0, 0); // HALT

        executarCPU(cpu, ram);
    }
    cpu->registrador1 = lerRAM(ram, 2);
    int resultado = cpu->registrador1;

    printf("O resultado da divisao é: %d\n", resultado);
}


void programaMultiplicacao(RAM *ram, CPU *cpu, int multiplicando, int multiplicador) {
    inicializarRAM(ram);
    cpu->registrador1 = 0; // Acumulador
    escreverRAM(ram, 0, cpu->registrador1);
    cpu->registrador2 = multiplicando; 
    escreverRAM(ram, 1, cpu->registrador2);

    for (int i = 0; i < multiplicador; i++) {
        Instrucao soma = criarInstrucao(0, 0, 1, 0); // RAM[0] += RAM[1]
        cpu->programa[0] = soma;
        cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT
        executarCPU(cpu, ram);
    }

    cpu->registrador1 = lerRAM(ram, 0);
    int resultado = cpu->registrador1;

    printf("O resultado da multiplicacao é: %d\n", resultado);
}

void programaPotencia(RAM *ram, CPU *cpu, int base, int expoente) {
    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa registradores e RAM com valores iniciais
    cpu->registrador1 = 1;  // Acumulador inicializado com 1 (resultado inicial)
    escreverRAM(ram, 0, cpu->registrador1); // RAM[0] = 1
    cpu->registrador2 = base;  // Base da potência
    escreverRAM(ram, 1, cpu->registrador2); // RAM[1] = base

    // Verifica se o expoente é zero (caso especial)
    if (expoente == 0) {
        printf("O resultado da potencia é: 1\n");
        return;
    }

    // Loop principal para calcular a potência
    for (int i = 0; i < expoente; i++) {
        // Inicializa um loop de multiplicação simulada (soma repetida)
        int acumulador = lerRAM(ram, 0); // RAM[0] contém o resultado parcial
        int baseAtual = lerRAM(ram, 1); // RAM[1] contém a base
        escreverRAM(ram, 2, 0); // RAM[2] será usada para o resultado parcial da multiplicação

        // Simulação da multiplicação como soma repetida
        for (int j = 0; j < baseAtual; j++) {
            // Cria uma instrução de soma: RAM[2] = RAM[2] + RAM[0]
            Instrucao soma = criarInstrucao(0, 2, 0, 2); // OpCode 0 (soma), RAM[2] += RAM[0]
            cpu->programa[0] = soma;

            // Instrução de parada para finalizar o programa
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // OpCode -1 (parada)

            // Executa a CPU para processar as instruções
            executarCPU(cpu, ram);
        }

        // Atualiza o acumulador (RAM[0]) com o resultado da multiplicação (RAM[2])
        cpu->registrador1 = lerRAM(ram, 2);
        escreverRAM(ram, 0, cpu->registrador1);
    }

    // Lê o resultado final do acumulador
    int resultadoFinal = lerRAM(ram, 0);

    printf("O resultado da potencia é: %d\n", resultadoFinal);
}

void programaRaizQuadrada(RAM *ram, CPU *cpu, int numero) {
    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa registradores e RAM
    cpu->registrador1 = 0; // RAM[0] = Soma acumulada
    escreverRAM(ram, 0, cpu->registrador1);

    cpu->registrador2 = 1; // RAM[1] = Próximo número ímpar
    escreverRAM(ram, 1, cpu->registrador2);

    int contador = 0; // Contador de termos somados (resultado final)

    // Enquanto a soma acumulada for menor que o número
    int somaAcu = cpu->registrador1;
    while (somaAcu < numero) {
        // Soma RAM[1] (número ímpar atual) na soma acumulada (RAM[0])
        Instrucao soma = criarInstrucao(0, 0, 1, 0); // RAM[0] += RAM[1]
        cpu->programa[0] = soma;

        // HALT para encerrar instrução
        cpu->programa[1] = criarInstrucao(-1, 0, 0, 0);

        executarCPU(cpu, ram);

        // Atualiza o número ímpar (incrementa em 2)
        cpu->registrador2 = lerRAM(ram,1);
        int proximoImpar = cpu->registrador2 + 2;
        escreverRAM(ram, 1, proximoImpar);

        // Incrementa o contador de termos
        contador++;

        cpu->registrador1 = lerRAM(ram,0);
        somaAcu = cpu->registrador1;

        // Se a soma acumulada for maior que o número, finaliza o loop
        if (somaAcu > numero) {
            contador--; // Corrige o contador para raiz quadrada inteira
            break;
        }
    }

    // Resultado final
    printf("A raiz quadrada de %d é aproximadamente: %d\n", numero, contador);
}

void programaNumeroPrimo(RAM *ram, CPU *cpu, int numero) {
    if (numero < 2) {
        printf("O numero %d nao é primo.\n", numero);
        return;
    }

    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa RAM e registradores
    cpu->registrador1 = numero;   // Número a ser testado
    cpu->registrador2 = 2;        // Divisor inicial
    escreverRAM(ram, 0, cpu->registrador1); // RAM[0] = Número
    escreverRAM(ram, 1, cpu->registrador2); // RAM[1] = Divisor

    int ehPrimo = 1; // Assumimos que é primo

    // Testa divisores de 2 até a metade do número
    while (cpu->registrador2 <= numero / 2) {
        int resto = numero; // Inicializa o resto com o número

        // Subtrai o divisor do número até que o resto seja menor que o divisor
        while (resto >= cpu->registrador2) {
            Instrucao subtracao = criarInstrucao(1, 0, 1, 0); // RAM[0] -= RAM[1]
            cpu->programa[0] = subtracao;

            // HALT para encerrar a execução
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0);

            executarCPU(cpu, ram);

            cpu->registrador1 = lerRAM(ram, 0);
            resto = cpu->registrador1; // Atualiza o valor do resto
            
        }

        // Verifica se o resto é zero (indicando divisibilidade)
        if (resto == 0) {
            ehPrimo = 0; // Não é primo
            break;
        }

        // Incrementa o divisor
        cpu->registrador2++;
        escreverRAM(ram, 1, cpu->registrador2); // Atualiza RAM[1] com o novo divisor
    }

    // Exibe o resultado
    if (ehPrimo) {
        printf("O numero %d é primo.\n", numero);
    } else {
        printf("O numero %d nao é primo.\n", numero);
    }
}

void programaFibonacci(RAM *ram, CPU *cpu, int n) {
    inicializarRAM(ram); 

    if (n == 0) {
        printf("O Fibonacci de 0 é: 0\n");
        return;
    }
    if (n == 1) {
        printf("O Fibonacci de 1 é: 1\n");
        return;
    }

    // Inicializa os dois primeiros valores de Fibonacci
    cpu->registrador1 = 0;
    escreverRAM(ram, 0, cpu->registrador1);
    cpu->registrador2 = 1; 
    escreverRAM(ram, 1, cpu->registrador2);

    for (int i = 2; i <= n; i++) {
        cpu->registrador2 = lerRAM(ram, 1);
        int fib = cpu->registrador2; 

        Instrucao somaInstrucao = criarInstrucao(0, 0, 1, 0);
        cpu->programa[0] = somaInstrucao;
        cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); 
        executarCPU(cpu, ram);
        cpu->registrador2 = lerRAM(ram, 0);

        cpu->registrador1 = fib;
        escreverRAM(ram, 0, cpu->registrador1); 
        escreverRAM(ram, 1, cpu->registrador2); 
    }

    // Resultado final está em RAM[1]
    cpu->registrador1 = lerRAM(ram, 1);
    int resultado = cpu->registrador1;
    printf("O Fibonacci de %d é: %d\n", n, resultado);
}


void programaLogaritmo(RAM *ram, CPU *cpu, int numero, int base) {
    if (numero <= 0) {
        printf("Erro: Logaritmo nao definido para numeros menores ou iguais a zero.\n");
        return;
    }

    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa registradores e RAM
    cpu->registrador1 = 1;
    cpu->registrador2 = base;
    escreverRAM(ram, 0, cpu->registrador1); // RAM[0] = acumulador para potência atual (base^expoente)
    escreverRAM(ram, 1, cpu->registrador2); // RAM[1] = base
    int expoente = 0;// Expoente inicial
    while (cpu->registrador1 <= numero) {
        cpu->registrador1 = lerRAM(ram, 0);

        escreverRAM(ram, 2, 0); // RAM[2] = 0 (acumulador da multiplicação)

        // Multiplica potenciaAtual * baseAtual usando soma sucessiva
        for (int i = 0; i < lerRAM(ram, 0); i++) {
            Instrucao soma = criarInstrucao(0, 2, 1, 2); // RAM[2] = RAM[2] + RAM[1]
            cpu->programa[0] = soma;

            // HALT para encerrar a execução
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0);

            executarCPU(cpu, ram);
        }
        cpu->registrador2 = lerRAM(ram, 2);
        int resultadoParcial = cpu->registrador2; // Recupera o resultado da multiplicação
        escreverRAM(ram, 0, resultadoParcial); // Atualiza RAM[0] com o novo valor da potência

        // Verifica se a nova potência ainda é menor ou igual ao número
        if (resultadoParcial <= numero) {
            expoente++; // Incrementa o expoente se a potência for válida
        } else {
            break; // Para o loop quando a potência exceder o número
        }
    }

    printf("O logaritmo inteiro base %d de %d é: %d\n", base, numero, expoente);
}



void programaPA(RAM *ram, CPU *cpu, int inicial, int razao) {
    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa valores iniciais na RAM e registradores
    cpu->registrador1 = inicial;
    cpu->registrador2 = razao;
    escreverRAM(ram, 0, cpu->registrador1); // RAM[0] = termo inicial
    escreverRAM(ram, 1, cpu->registrador2);  // RAM[1] = razão da PA

    printf("Progressao Aritmetica:\n");

    // Calcula e exibe cada termo da PA
    for (int i = 0; i < 10; i++) {
        // Lê e imprime o termo atual
        cpu->registrador1 = lerRAM(ram, 0);
        int termoAtual = cpu->registrador1;
        printf("%d ", termoAtual);

        // Soma termoAtual (RAM[0]) com a razão (RAM[1]) utilizando criarInstrucao
        Instrucao soma = criarInstrucao(0, 0, 1, 0); // RAM[0] = RAM[0] + RAM[1]
        cpu->programa[0] = soma;

        // HALT para encerrar a execução
        cpu->programa[1] = criarInstrucao(-1, 0, 0, 0);

        // Executa a soma via CPU
        executarCPU(cpu, ram);
    }

    printf("\n");
}

void programaMMC(RAM *ram, CPU *cpu, int a, int b) {
    inicializarRAM(ram);

    cpu->registrador1 = a;
    escreverRAM(ram, 1, cpu->registrador1); 
    cpu->registrador2 = b;
    escreverRAM(ram, 2, cpu->registrador2); 

    cpu->registrador1 = lerRAM(ram, 1);
    int multiploA = cpu->registrador1;
    cpu->registrador2 = lerRAM(ram, 2); 
    int multiploB = cpu->registrador2;

    while (multiploA != multiploB) {
        if (multiploA < multiploB) {
            cpu->registrador1 = multiploA;
            escreverRAM(ram, 3, cpu->registrador1); 
            Instrucao instrucaoA = criarInstrucao(0, 3, 1, 0);  // A += a

            cpu->programa[0] = instrucaoA;
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // halt
            executarCPU(cpu, ram);

            cpu->registrador1 = lerRAM(ram, 0); // Atualiza multiploA
            multiploA = cpu->registrador1;
        } else {
            cpu->registrador2 = multiploB;
            escreverRAM(ram, 3, cpu->registrador2);
            Instrucao instrucaoB = criarInstrucao(0, 3, 2, 0);  // B += b

            cpu->programa[0] = instrucaoB;
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // halt
            executarCPU(cpu, ram); 

            cpu->registrador2 = lerRAM(ram, 0); // Atualiza multiploB
            multiploB = cpu->registrador2;
        }
    }

    cpu->registrador1 = multiploA;
    escreverRAM(ram, 3, cpu->registrador1); // RAM[3] = MMC

    cpu->registrador2 = lerRAM(ram, 3);
    int resultado = cpu->registrador2; 
    printf("O MMC de %d e %d é: %d\n", a, b, resultado);
}

// Função para calcular a raiz cúbica de um número
void programaRaizCubica(RAM *ram, CPU *cpu, int numero) {
    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa os registradores e a RAM
    cpu->registrador1 = 0; // RAM[0] = Tentativa atual
    cpu->registrador2 = numero; // RAM[1] = Número fornecido
    escreverRAM(ram, 0, cpu->registrador1);
    escreverRAM(ram, 1, cpu->registrador2);

    // Variáveis para controle
    int tentativa = 0;
    int cubo = 0;

    while (1) {
        // Incrementa a tentativa atual (RAM[0]++)
        Instrucao incrementaTentativa = criarInstrucao(0, 0, 3, 0); // RAM[0] += RAM[3]
        escreverRAM(ram, 3, 1); // RAM[3] = 1 (incremento)
        cpu->programa[0] = incrementaTentativa;
        cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT
        executarCPU(cpu, ram);

        cpu->registrador1 = lerRAM(ram, 0);
        tentativa = cpu->registrador1; // Atualiza a tentativa a partir de RAM[0]
        cubo = 0; // Reseta o cubo para a nova tentativa

        // Calcula o cubo da tentativa (tentativa^3)
        for (int i = 0; i < tentativa; i++) {
            int produtoParcial = 0;

            for (int j = 0; j < tentativa; j++) {
                // Soma tentativa vezes para calcular o produto parcial
                Instrucao somaProdutoParcial = criarInstrucao(0, 4, 0, 4); // RAM[4] += RAM[0]
                cpu->registrador2 = produtoParcial;
                escreverRAM(ram, 4, cpu->registrador2); // Inicializa RAM[4] = produto parcial
                cpu->programa[0] = somaProdutoParcial;
                cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT
                executarCPU(cpu, ram);
                cpu->registrador2 = lerRAM(ram, 4);
                produtoParcial = cpu->registrador2; // Atualiza o produto parcial
            }

            // Soma o produto parcial ao cubo acumulado
            Instrucao somaCubo = criarInstrucao(0, 5, 4, 5); // RAM[5] += RAM[4]
            cpu->registrador1 = cubo;
            escreverRAM(ram, 5, cpu->registrador1); // Inicializa RAM[5] = cubo
            cpu->programa[0] = somaCubo;
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT
            executarCPU(cpu, ram);

            cubo = lerRAM(ram, 5); // Atualiza o cubo acumulado
        }

        // Verifica se o cubo excede o número dado
        if (cubo > numero) {
            // Decrementa a tentativa (RAM[0]--)
            Instrucao decrementaTentativa = criarInstrucao(1, 0, 3, 0); // RAM[0] -= RAM[3]
            cpu->programa[0] = decrementaTentativa;
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT
            executarCPU(cpu, ram);
            cpu->registrador1 = lerRAM(ram, 0);
            tentativa = cpu->registrador1; // Atualiza a tentativa a partir de RAM[0]
            break;
        }
    }

    printf("A raiz cúbica inteira de %d é: %d\n", numero, tentativa);
}

void programaNumeroPerfeito(RAM *ram, CPU *cpu, int numero) {
    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa os registradores e a RAM
    cpu->registrador1 = 0; // Acumulador para a soma dos divisores
    cpu->registrador2 = numero;
    escreverRAM(ram, 0, cpu->registrador1); // RAM[0] = Soma dos divisores
    escreverRAM(ram, 1, cpu->registrador2); // RAM[1] = Número fornecido

    // Loop para encontrar e somar os divisores próprios do número
    for (int i = 1; i < numero; i++) {
        cpu->registrador1 = i;
        escreverRAM(ram, 2, cpu->registrador1); // RAM[2] = Divisor atual
        int tempNumero = numero;

        // Verifica se `i` é divisor de `numero` usando subtrações sucessivas
        while (tempNumero >= i) {
            Instrucao subtracao = criarInstrucao(1, 3, 2, 3); // RAM[3] -= RAM[2]
            cpu->programa[0] = subtracao;

            // HALT para encerrar a execução
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0);
            cpu->tamanho = 2;

            cpu->registrador2 = tempNumero;
            escreverRAM(ram, 3, cpu->registrador2); // RAM[3] = tempNumero
            executarCPU(cpu, ram);
            cpu->registrador2 = lerRAM(ram, 3);
            tempNumero = cpu->registrador2; // Atualiza o valor temporário
        }

        // Se a divisão foi exata (resto zero), `i` é divisor
        if (tempNumero == 0) {
            Instrucao soma = criarInstrucao(0, 0, 2, 0); // RAM[0] += RAM[2]
            cpu->programa[0] = soma;

            // HALT para encerrar a execução
            cpu->programa[1] = criarInstrucao(-1, 0, 0, 0);
            cpu->tamanho = 2;

            executarCPU(cpu, ram); // Soma o divisor à RAM[0]
        }
    }

    // Verifica se a soma dos divisores é igual ao número
    cpu->registrador1 = lerRAM(ram, 0);
    int somaDivisores = cpu->registrador1;
    if (somaDivisores == numero) {
        printf("O número %d é perfeito!\n", numero);
    } else {
        printf("O número %d não é perfeito.\n", numero);
    }
}

void programaQuadradoPerfeito(RAM *ram, CPU *cpu, int numero) {
    inicializarRAM(ram); // Inicializa a RAM com valores zerados

    // Inicializa os registradores e a RAM
    cpu->registrador1 = 0; // RAM[0] = Acumulador (quadrado atual)
    cpu->registrador2 = numero;
    escreverRAM(ram, 0, cpu->registrador1);
    escreverRAM(ram, 1, cpu->registrador2); // RAM[1] = Número fornecido
    escreverRAM(ram, 2, 1);      // RAM[2] = Incrementador para os números ímpares

    while (1) {
        // Soma o número ímpar atual ao quadrado acumulado
        Instrucao soma = criarInstrucao(0, 0, 2, 0); // RAM[0] += RAM[2]
        cpu->programa[0] = soma;
        cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT

        executarCPU(cpu, ram);

        // Lê o valor atualizado de RAM[0] (quadrado atual)
        cpu->registrador1 = lerRAM(ram, 0);
        int quadradoAtual = cpu->registrador1;

        // Verifica se o quadrado atual é igual ao número
        if (quadradoAtual == numero) {
            printf("O número %d é um quadrado perfeito!\n", numero);
            return;
        }

        // Verifica se o quadrado atual ultrapassou o número
        if (quadradoAtual > numero) {
            printf("O número %d não é um quadrado perfeito.\n", numero);
            return;
        }

        // Incrementa RAM[2] para o próximo número ímpar
        Instrucao incremento = criarInstrucao(0, 2, 3, 2); // RAM[2] += RAM[3]
        escreverRAM(ram, 3, 2); // RAM[3] = 2 (incremento para próximo ímpar)
        cpu->programa[0] = incremento;
        cpu->programa[1] = criarInstrucao(-1, 0, 0, 0); // HALT
        cpu->tamanho = 2;

        executarCPU(cpu, ram);
    }
}







