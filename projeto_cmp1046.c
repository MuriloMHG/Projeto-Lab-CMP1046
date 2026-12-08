#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

void wait_seconds(int seconds) {
    #ifdef _WIN32
        Sleep(seconds * 1000);
    #else
        sleep(seconds);       
    #endif
}

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void configurarConsole(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    srand((unsigned int)time(NULL));
}
void linha(void) {
    puts("========================================================================");
}
void tela(const char *titulo) {
    wait_seconds(1);
    clear_screen();
    linha();
    printf("= %-68s =\n", "                         PROJETO CMP1046");
    printf("= %-68s =\n", "                            TURMA C02");
    linha();
    printf("= %-68s =\n", titulo);
    linha();
}
void lerTexto(const char *mensagem, char *texto, int capacidade) {
    int caractereLido;
    printf("%s", mensagem);
    if (!fgets(texto, capacidade, stdin)) exit(0);
    if (strchr(texto, '\n') == NULL) {
        while ((caractereLido = getchar()) != '\n' && caractereLido != EOF) {}
    }
    texto[strcspn(texto, "\r\n")] = '\0';
}
int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char texto[128], caractereExtra;
    long valorDigitado;
    do {
        lerTexto(mensagem, texto, sizeof texto);
        if (sscanf(texto, "%ld %c", &valorDigitado, &caractereExtra) == 1 && valorDigitado >= minimo && valorDigitado <= maximo)
            return (int)valorDigitado;
        puts("MENS: Valor inteiro invalido. Tente novamente.");
    } while (1);
}
double lerReal(const char *mensagem, double minimo, double maximo) {
    char texto[128], caractereExtra;
    double valorDigitado;
    int indiceCaractere;
    do {
        lerTexto(mensagem, texto, sizeof texto);
        for (indiceCaractere = 0; texto[indiceCaractere]; indiceCaractere++)
            if (texto[indiceCaractere] == ',') texto[indiceCaractere] = '.';
        if (sscanf(texto, "%lf %c", &valorDigitado, &caractereExtra) == 1 && valorDigitado >= minimo && valorDigitado <= maximo)
            return valorDigitado;
        puts("MENS: Valor numerico invalido. Tente novamente.");
    } while (1);
}
int repetir(void) {
    linha();
    return lerInteiro("OPCAO [ ]  1 - Repetir  0 - Retornar: ", 0, 1);
}
void pausar(void) {
    char resposta[8];
    linha();
    lerTexto("MENS: Pressione ENTER para retornar. ", resposta, sizeof resposta);
}

void normalizarNome(const char *nomeOriginal, char *nomeNormalizado) {
    int indiceOriginal = 0, indiceNormalizado = 0;
    unsigned char caractereAtual, caractereSeguinte;
    while (nomeOriginal[indiceOriginal]) {
        caractereAtual = (unsigned char)nomeOriginal[indiceOriginal++];
        if (isspace(caractereAtual)) continue;
        if (caractereAtual == 195 && nomeOriginal[indiceOriginal]) {
            caractereSeguinte = (unsigned char)nomeOriginal[indiceOriginal++];
            if (caractereSeguinte >= 128 && caractereSeguinte <= 133) caractereAtual = 'A';
            else if (caractereSeguinte >= 160 && caractereSeguinte <= 165) caractereAtual = 'A';
            else if ((caractereSeguinte >= 136 && caractereSeguinte <= 139) || (caractereSeguinte >= 168 && caractereSeguinte <= 171)) caractereAtual = 'E';
            else if ((caractereSeguinte >= 140 && caractereSeguinte <= 143) || (caractereSeguinte >= 172 && caractereSeguinte <= 175)) caractereAtual = 'I';
            else if ((caractereSeguinte >= 146 && caractereSeguinte <= 150) || (caractereSeguinte >= 178 && caractereSeguinte <= 182)) caractereAtual = 'O';
            else if ((caractereSeguinte >= 153 && caractereSeguinte <= 156) || (caractereSeguinte >= 185 && caractereSeguinte <= 188)) caractereAtual = 'U';
            else if (caractereSeguinte == 135 || caractereSeguinte == 167) caractereAtual = 'C';
            else if (caractereSeguinte == 145 || caractereSeguinte == 177) caractereAtual = 'N';
            else caractereAtual = '?';
        }
        nomeNormalizado[indiceNormalizado++] = (char)toupper(caractereAtual);
    }
    nomeNormalizado[indiceNormalizado] = '\0';
}

void calcularHipotenusa(void) {
    tela("CALCULAR HIPOTENUSA");
    double primeiroCateto = lerReal("Primeiro cateto: ", 0.000001, 1e12);
    double segundoCateto = lerReal("Segundo cateto: ", 0.000001, 1e12);
    double hipotenusa = sqrt(primeiroCateto * primeiroCateto + segundoCateto * segundoCateto);
    printf("Hipotenusa: %.2f\n", hipotenusa);
    pausar();
}

void calcularCirculo(void) {
    tela("PERIMETRO E AREA DE CIRCULOS");
    const double constantePi = 3.141592653589793;
    double raioCirculo = lerReal("Raio: ", 0.000001, 1e12);
    printf("Area: %.2f\nPerimetro: %.2f\n", constantePi * raioCirculo * raioCirculo, 2 * constantePi * raioCirculo);
    pausar();
}

void calcularQuadrado(void) {
    tela("PERIMETRO, AREA E DIAGONAL DE QUADRADOS");
    double ladoQuadrado = lerReal("Lado: ", 0.000001, 1e12);
    printf("Area: %.2f\nPerimetro: %.2f\nDiagonal: %.2f\n", ladoQuadrado * ladoQuadrado, 4 * ladoQuadrado, ladoQuadrado * sqrt(2.0));
    pausar();
}

void calcularLosango(void) {
    tela("PERIMETRO E AREA DE LOSANGOS");
    double diagonalMaior = lerReal("Diagonal maior: ", 0.000001, 1e12);
    double diagonalMenor = lerReal("Diagonal menor: ", 0.000001, diagonalMaior);
    double ladoLosango = sqrt(pow(diagonalMaior / 2, 2) + pow(diagonalMenor / 2, 2));
    printf("Area: %.2f\nPerimetro: %.2f\n", diagonalMaior * diagonalMenor / 2, 4 * ladoLosango);
    pausar();
}

void calcularConsumoVeiculo(void) {
    tela("CONSUMO DE VEICULO");
    double duracaoViagemHoras = lerReal("Duracao em horas: ", 0, 1e9);
    double velocidadeMedia = lerReal("Velocidade media (km/h): ", 0, 1e9);
    double distanciaPercorrida = duracaoViagemHoras * velocidadeMedia;
    double gasolinaVeiculoA = distanciaPercorrida / 8;
    double gasolinaVeiculoB = distanciaPercorrida / 10;
    double gasolinaVeiculoC = distanciaPercorrida / 12;
    double etanolVeiculoA = gasolinaVeiculoA * 1.4;
    double etanolVeiculoB = gasolinaVeiculoB * 1.4;
    double etanolVeiculoC = gasolinaVeiculoC * 1.4;
    printf("Distancia: %.2f km\n", distanciaPercorrida);
    printf("Tipo   Gasolina (L)  Gasolina (R$)  Etanol (L)  Etanol (R$)\n");
    printf("A      %12.2f %14.2f %11.2f %12.2f\n", gasolinaVeiculoA, gasolinaVeiculoA * 3.80, etanolVeiculoA, etanolVeiculoA * 2.90);
    printf("B      %12.2f %14.2f %11.2f %12.2f\n", gasolinaVeiculoB, gasolinaVeiculoB * 3.80, etanolVeiculoB, etanolVeiculoB * 2.90);
    printf("C      %12.2f %14.2f %11.2f %12.2f\n", gasolinaVeiculoC, gasolinaVeiculoC * 3.80, etanolVeiculoC, etanolVeiculoC * 2.90);
    pausar();
}

void atualizarPrestacao(void) {
    tela("ATUALIZAR PRESTACAO DE VEICULO");
    double valorPrestacao = lerReal("Valor da prestacao: R$ ", 0, 1e12);
    int quantidadeDiasAtraso = lerInteiro("Dias de atraso: ", 0, INT_MAX);
    double valorMulta = quantidadeDiasAtraso > 0 ? valorPrestacao * 0.05 : 0;
    double valorJuros = valorPrestacao * 0.09 * quantidadeDiasAtraso / 30.0;
    printf("Multa: R$ %.2f\nJuros: R$ %.2f\nValor atualizado: R$ %.2f\n", valorMulta, valorJuros, valorPrestacao + valorMulta + valorJuros);
    pausar();
}

void ordenarTresNumeros(void) {
    tela("ORDENAR 3 NUMEROS INTEIROS");
    int primeiroNumero = lerInteiro("Primeiro numero: ", INT_MIN, INT_MAX);
    int segundoNumero = lerInteiro("Segundo numero: ", INT_MIN, INT_MAX);
    int terceiroNumero = lerInteiro("Terceiro numero: ", INT_MIN, INT_MAX);
    int numeroTemporario;
    if (primeiroNumero > segundoNumero) { numeroTemporario = primeiroNumero; primeiroNumero = segundoNumero; segundoNumero = numeroTemporario; }
    if (segundoNumero > terceiroNumero) { numeroTemporario = segundoNumero; segundoNumero = terceiroNumero; terceiroNumero = numeroTemporario; }
    if (primeiroNumero > segundoNumero) { numeroTemporario = primeiroNumero; primeiroNumero = segundoNumero; segundoNumero = numeroTemporario; }
    printf("Ordem crescente: %d %d %d\n", primeiroNumero, segundoNumero, terceiroNumero);
    pausar();
}

void verificarCapitalGoias(void) {
    tela("RECEBER NOME DA CAPITAL DE GOIAS");
    char nomeCapital[256], nomeCapitalNormalizado[256];
    lerTexto("Qual a capital de Goias? ", nomeCapital, sizeof nomeCapital);
    normalizarNome(nomeCapital, nomeCapitalNormalizado);
    if (strcmp(nomeCapitalNormalizado, "GOIANIA") == 0) puts("MENS: Resposta correta!");
    else puts("MENS: Resposta incorreta. A capital e Goiania.");
    pausar();
}

void executarCalculadora(void) {
    tela("CALCULADORA");
    double primeiroOperando = lerReal("Primeiro numero: ", -1e12, 1e12);
    double segundoOperando = lerReal("Segundo numero: ", -1e12, 1e12);
    char operacaoEscolhida[16];
    lerTexto("Operacao (+, -, *, /): ", operacaoEscolhida, sizeof operacaoEscolhida);
    if (strlen(operacaoEscolhida) != 1) puts("MENS: Operacao invalida.");
    else switch (operacaoEscolhida[0]) {
        case '+': printf("Resultado: %.2f\n", primeiroOperando + segundoOperando); break;
        case '-': printf("Resultado: %.2f\n", primeiroOperando - segundoOperando); break;
        case '*': printf("Resultado: %.2f\n", primeiroOperando * segundoOperando); break;
        case '/': if (segundoOperando == 0) puts("MENS: Divisao por zero invalida."); else printf("Resultado: %.2f\n", primeiroOperando / segundoOperando); break;
        default: puts("MENS: Operacao invalida.");
    }
    pausar();
}

void calcularQuadradoRaiz(void) {
    tela("CALCULAR QUADRADO E RAIZ QUADRADA");
    int numeroDigitado = lerInteiro("Numero inteiro: ", INT_MIN, INT_MAX);
    long long quadradoNumero = (long long)numeroDigitado * numeroDigitado;
    printf("Quadrado: %lld\n", quadradoNumero);
    if (numeroDigitado < 0) puts("Nao possui raiz real e nao e quadrado perfeito.");
    else {
        double raizQuadrada = sqrt((double)numeroDigitado);
        int raizInteira = (int)raizQuadrada;
        printf("Raiz quadrada: %.6f\n", raizQuadrada);
        if (raizInteira * raizInteira == numeroDigitado) puts("E quadrado perfeito.");
        else puts("Nao e quadrado perfeito.");
    }
    pausar();
}

void calcularMargemConsignacao(void) {
    tela("MARGEM DE CONSIGNACAO");
    double salarioMensal = lerReal("Salario mensal: R$ ", 0, 1e12);
    double valorEmprestimo = lerReal("Valor do emprestimo: R$ ", 0, 1e12);
    int quantidadeParcelas = lerInteiro("Quantidade de parcelas: ", 1, INT_MAX);
    double valorParcela = valorEmprestimo / quantidadeParcelas;
    double margemConsignavel = salarioMensal * 0.30;
    printf("Parcela: R$ %.2f\nMargem: R$ %.2f\n", valorParcela, margemConsignavel);
    if (valorParcela <= margemConsignavel) puts("Emprestimo pode ser concedido.");
    else puts("Emprestimo nao pode ser concedido.");
    pausar();
}

void calcularMediaFrequencia(void) {
    tela("MEDIA FINAL E FREQUENCIAS");
    char nomeAluno[256];
    lerTexto("Nome do aluno: ", nomeAluno, sizeof nomeAluno);
    double primeiraNota = lerReal("Nota 1: ", 0, 10);
    double segundaNota = lerReal("Nota 2: ", 0, 10);
    double terceiraNota = lerReal("Nota 3: ", 0, 10);
    double quartaNota = lerReal("Nota 4: ", 0, 10);
    int quantidadeAulasDadas = lerInteiro("Aulas dadas: ", 1, INT_MAX);
    int quantidadeFaltas = lerInteiro("Faltas: ", 0, quantidadeAulasDadas);
    double mediaPrimeiraEtapa = (primeiraNota + segundaNota) / 2;
    double mediaSegundaEtapa = (terceiraNota + quartaNota) / 2;
    double mediaFinal = (mediaPrimeiraEtapa * 2 + mediaSegundaEtapa * 3) / 5;
    double percentualFrequencia = 100.0 * (quantidadeAulasDadas - quantidadeFaltas) / quantidadeAulasDadas;
    printf("Aluno: %s\nN1: %.2f\nN2: %.2f\nMedia final: %.2f\nFrequencia: %.2f%%\n", nomeAluno, mediaPrimeiraEtapa, mediaSegundaEtapa, mediaFinal, percentualFrequencia);
    if (mediaFinal >= 7.5 && percentualFrequencia >= 75) puts("APROVADO"); else puts("REPROVADO");
    pausar();
}

void determinarSalaAluno(void) {
    tela("ALUNOS PELO NOME");
    char nomeAluno[256], nomeAlunoNormalizado[256];
    lerTexto("Nome do aluno: ", nomeAluno, sizeof nomeAluno);
    normalizarNome(nomeAluno, nomeAlunoNormalizado);
    char inicialNome = nomeAlunoNormalizado[0];
    if (inicialNome >= 'A' && inicialNome <= 'K') puts("Sala 110");
    else if (inicialNome >= 'L' && inicialNome <= 'N') puts("Sala 120");
    else if (inicialNome >= 'O' && inicialNome <= 'Z') puts("Sala 130");
    else puts("MENS: Nome invalido.");
    pausar();
}

void calcularPesoIdeal(void) {
    tela("PESO IDEAL");
    double alturaPessoa = lerReal("Altura em metros: ", 0.01, 3);
    int sexoPessoa = lerInteiro("Sexo (1 - Masculino, 2 - Feminino): ", 1, 2);
    double pesoIdeal;
    if (sexoPessoa == 1) pesoIdeal = alturaPessoa * 72.7 - 58;
    else pesoIdeal = alturaPessoa * 62.1 - 44.7;
    printf("Peso ideal: %.2f kg\n", pesoIdeal);
    pausar();
}

void calcularIntervaloNumeros(void) {
    do {
    tela("SOMA DE INTERVALO DE NUMEROS");
        int primeiroNumero = lerInteiro("Primeiro inteiro positivo: ", 1, INT_MAX);
        int segundoNumero = lerInteiro("Segundo inteiro positivo: ", 1, INT_MAX);
        long long numeroAtual, somaIntervalo = 0, quantidadeNumeros = 0, quantidadePares = 0;
        if (primeiroNumero < segundoNumero) {
            for (numeroAtual = primeiroNumero; numeroAtual <= segundoNumero; numeroAtual++) { somaIntervalo += numeroAtual; quantidadeNumeros++; }
            printf("Media do intervalo: %.2f\n", (double)somaIntervalo / quantidadeNumeros);
        } else if (primeiroNumero > segundoNumero) {
            for (numeroAtual = primeiroNumero; numeroAtual >= segundoNumero; numeroAtual--) if (numeroAtual % 2 == 0) quantidadePares++;
            printf("Quantidade de pares: %lld\n", quantidadePares);
        } else puts("MENS: Os numeros sao iguais.");
    } while (repetir());
}

void converterTemperatura(void) {
    do {
    tela("CONVERSAO DE GRAUS");
        double temperaturaCelsius = lerReal("Temperatura em Celsius: ", -1e12, 1e12);
        double temperaturaFahrenheit = temperaturaCelsius * 9.0 / 5.0 + 32;
        printf("Temperatura em Fahrenheit: %.2f\n", temperaturaFahrenheit);
    } while (repetir());
}

void gerarSerieFetuccine(void) {
    do {
    tela("SERIE DE FETUCCINE");
        long long penultimoTermo = lerInteiro("Primeiro termo: ", INT_MIN, INT_MAX);
        long long ultimoTermo = lerInteiro("Segundo termo: ", INT_MIN, INT_MAX);
        int quantidadeTermos = lerInteiro("Quantidade de termos: ", 1, 10000);
        int posicaoTermo;
        long long novoTermo;
        printf("Serie: %lld", penultimoTermo);
        if (quantidadeTermos >= 2) printf(" %lld", ultimoTermo);
        for (posicaoTermo = 3; posicaoTermo <= quantidadeTermos; posicaoTermo++) {
            if (posicaoTermo % 2 != 0) novoTermo = ultimoTermo + penultimoTermo;
            else novoTermo = ultimoTermo - penultimoTermo;
            printf(" %lld", novoTermo);
            penultimoTermo = ultimoTermo;
            ultimoTermo = novoTermo;
        }
        puts("");
    } while (repetir());
}

void contarCaracteresNome(void) {
    do {
    tela("TAMANHO DE UM NOME");
        char nomeCompleto[256];
        int indiceCaractere, quantidadeCaracteres = 0;
        lerTexto("Nome completo: ", nomeCompleto, sizeof nomeCompleto);
        for (indiceCaractere = 0; nomeCompleto[indiceCaractere]; indiceCaractere++)
            if (((unsigned char)nomeCompleto[indiceCaractere] & 0xC0) != 0x80) quantidadeCaracteres++;
        printf("O NOME DIGITADO E %s E TEM %d CARACTERES\n", nomeCompleto, quantidadeCaracteres);
    } while (repetir());
}

void gerarTabuada(void) {
    do {
    tela("TABUADA");
        int operacaoEscolhida = lerInteiro("1 - Soma, 2 - Subtracao, 3 - Multiplicacao, 4 - Divisao: ", 1, 4);
        int numeroTabuada, numeroOperando;
        for (numeroTabuada = 1; numeroTabuada <= 10; numeroTabuada++) {
            printf("\nTabuada do %d\n", numeroTabuada);
            for (numeroOperando = 1; numeroOperando <= 10; numeroOperando++) {
                switch (operacaoEscolhida) {
                    case 1: printf("%d + %d = %d\n", numeroTabuada, numeroOperando, numeroTabuada + numeroOperando); break;
                    case 2: printf("%d - %d = %d\n", numeroTabuada, numeroOperando, numeroTabuada - numeroOperando); break;
                    case 3: printf("%d * %d = %d\n", numeroTabuada, numeroOperando, numeroTabuada * numeroOperando); break;
                    case 4: printf("%d / %d = %.2f\n", numeroTabuada, numeroOperando, (double)numeroTabuada / numeroOperando); break;
                }
            }
        }
    } while (repetir());
}

void calcularMediasAlunos(void) {
    do {
    tela("MEDIAS DE ALUNOS");
        double vetorNotas[9], vetorMedias[3];
        int indiceNota, indiceMedia;
        char mensagemNota[64];
        double somaMedias = 0;
        for (indiceNota = 0; indiceNota < 9; indiceNota++) {
            sprintf(mensagemNota, "Nota %d: ", indiceNota + 1);
            vetorNotas[indiceNota] = lerReal(mensagemNota, 0, 10);
        }
        for (indiceMedia = 0; indiceMedia < 3; indiceMedia++) {
            indiceNota = indiceMedia * 3;
            vetorMedias[indiceMedia] = (vetorNotas[indiceNota] + vetorNotas[indiceNota + 1] + vetorNotas[indiceNota + 2]) / 3;
            somaMedias += vetorMedias[indiceMedia];
            printf("Media %d: %.2f\n", indiceMedia + 1, vetorMedias[indiceMedia]);
        }
        printf("Media final: %.2f\n", somaMedias / 3);
    } while (repetir());
}

void somarVetores(void) {
    tela("SOMA DE VETORES");
    int vetorA[10], vetorB[10], vetorC[10], indiceElemento;
    for (indiceElemento = 0; indiceElemento < 10; indiceElemento++) {
        vetorA[indiceElemento] = rand() % 99 + 1;
        vetorB[indiceElemento] = rand() % 99 + 1;
        vetorC[indiceElemento] = vetorA[indiceElemento] + vetorB[indiceElemento];
    }
    printf("VET-A: "); for (indiceElemento = 0; indiceElemento < 10; indiceElemento++) printf("%4d", vetorA[indiceElemento]);
    printf("\nVET-B: "); for (indiceElemento = 0; indiceElemento < 10; indiceElemento++) printf("%4d", vetorB[indiceElemento]);
    printf("\nVET-C: "); for (indiceElemento = 0; indiceElemento < 10; indiceElemento++) printf("%4d", vetorC[indiceElemento]);
    puts("\n\nPosicao   VET-A   VET-B   VET-C");
    for (indiceElemento = 0; indiceElemento < 10; indiceElemento++) printf("%7d %7d %7d %7d\n", indiceElemento + 1, vetorA[indiceElemento], vetorB[indiceElemento], vetorC[indiceElemento]);
    pausar();
}

void compararVetores(void) {
    tela("COMPARAR ELEMENTOS DE VETORES");
    int vetorA[10], vetorB[10], indiceVetorA, indiceVetorB, quantidadeCoincidencias = 0;
    for (indiceVetorA = 0; indiceVetorA < 10; indiceVetorA++) { vetorA[indiceVetorA] = rand() % 99 + 1; vetorB[indiceVetorA] = rand() % 99 + 1; }
    printf("VET-A: "); for (indiceVetorA = 0; indiceVetorA < 10; indiceVetorA++) printf("%4d", vetorA[indiceVetorA]);
    printf("\nVET-B: "); for (indiceVetorB = 0; indiceVetorB < 10; indiceVetorB++) printf("%4d", vetorB[indiceVetorB]);
    puts("");
    for (indiceVetorA = 0; indiceVetorA < 10; indiceVetorA++) {
        for (indiceVetorB = 0; indiceVetorB < 10; indiceVetorB++) {
            if (vetorA[indiceVetorA] == vetorB[indiceVetorB]) {
                printf("Numero %d: VET-A posicao %d; VET-B posicao %d\n", vetorA[indiceVetorA], indiceVetorA + 1, indiceVetorB + 1);
                quantidadeCoincidencias++;
            }
        }
    }
    if (quantidadeCoincidencias == 0) puts("Nenhum numero comum.");
    pausar();
}

void ordenarVetor(void) {
    tela("ORDENACAO DE VETORES");
    int vetorOriginal[10], vetorOrdenado[10], indiceElemento, indicePassagem, valorTemporario;
    for (indiceElemento = 0; indiceElemento < 10; indiceElemento++) {
        vetorOriginal[indiceElemento] = rand() % 100;
        vetorOrdenado[indiceElemento] = vetorOriginal[indiceElemento];
    }
    for (indicePassagem = 0; indicePassagem < 9; indicePassagem++) {
        for (indiceElemento = 0; indiceElemento < 9 - indicePassagem; indiceElemento++) {
            if (vetorOrdenado[indiceElemento] > vetorOrdenado[indiceElemento + 1]) {
                valorTemporario = vetorOrdenado[indiceElemento];
                vetorOrdenado[indiceElemento] = vetorOrdenado[indiceElemento + 1];
                vetorOrdenado[indiceElemento + 1] = valorTemporario;
            }
        }
    }
    printf("Vetor original: "); for (indiceElemento = 0; indiceElemento < 10; indiceElemento++) printf("%4d", vetorOriginal[indiceElemento]);
    printf("\nVetor ordenado: "); for (indiceElemento = 0; indiceElemento < 10; indiceElemento++) printf("%4d", vetorOrdenado[indiceElemento]);
    puts("");
    pausar();
}
int menuFigurasGeometricas(void) {
    int opcaoSelecionada;
    do {
        tela("FIGURAS GEOMETRICAS");
        printf("= %-68s =\n", "1 - CALCULAR HIPOTENUSA");
        printf("= %-68s =\n", "2 - CALCULAR PERIMETRO E AREA DE CIRCULOS");
        printf("= %-68s =\n", "3 - CALCULAR PERIMETRO, AREA E DIAGONAL DE QUADRADOS");
        printf("= %-68s =\n", "4 - CALCULAR PERIMETRO E AREA DE LOSANGOS");
        printf("= %-68s =\n", "5 - RETORNAR AO MENU ANTERIOR");
        printf("= %-68s =\n", "6 - RETORNAR AO MENU PRINCIPAL");
        linha(); printf("= %-68s =\n", "MENS: [Selecione uma opcao.]"); linha();
        opcaoSelecionada = lerInteiro("OPCAO [ ]: ", 1, 6);
        switch (opcaoSelecionada) {
            case 1: calcularHipotenusa(); break;
            case 2: calcularCirculo(); break;
            case 3: calcularQuadrado(); break;
            case 4: calcularLosango(); break;
            case 5: return 0;
            case 6: return 1;
        }
    } while (1);
}
void menuEstruturaSequencial(void) {
    int opcaoSelecionada;
    do {
        tela("ESTRUTURA SEQUENCIAL");
        printf("= %-68s =\n", "1 - FIGURAS GEOMETRICAS");
        printf("= %-68s =\n", "2 - CONSUMO DE VEICULO");
        printf("= %-68s =\n", "3 - ATUALIZAR PRESTACAO DE VEICULO");
        printf("= %-68s =\n", "4 - RETORNAR AO MENU PRINCIPAL");
        linha(); printf("= %-68s =\n", "MENS: [Selecione uma opcao.]"); linha();
        opcaoSelecionada = lerInteiro("OPCAO [ ]: ", 1, 4);
        switch (opcaoSelecionada) {
            case 1: if (menuFigurasGeometricas()) return; break;
            case 2: calcularConsumoVeiculo(); break;
            case 3: atualizarPrestacao(); break;
            case 4: return;
        }
    } while (1);
}

void menuEstruturaCondicional(void) {
    int opcaoSelecionada;
    do {
        tela("ESTRUTURA CONDICIONAL");
        printf("= %-68s =\n", "1 - ORDENAR 3 NUMEROS INTEIROS");
        printf("= %-68s =\n", "2 - RECEBER NOME DA CAPITAL DE GOIAS");
        printf("= %-68s =\n", "3 - CALCULADORA");
        printf("= %-68s =\n", "4 - CALCULAR QUADRADO E RAIZ QUADRADA");
        printf("= %-68s =\n", "5 - MARGEM DE CONSIGNACAO");
        printf("= %-68s =\n", "6 - MEDIA FINAL E FREQUENCIAS");
        printf("= %-68s =\n", "7 - ALUNOS PELO NOME");
        printf("= %-68s =\n", "8 - PESO IDEAL");
        printf("= %-68s =\n", "9 - RETORNAR MENU ANTERIOR");
        printf("= %-68s =\n", "0 - RETORNAR AO MENU PRINCIPAL");
        linha(); printf("= %-68s =\n", "MENS: [Selecione uma opcao.]"); linha();
        opcaoSelecionada = lerInteiro("OPCAO [ ]: ", 0, 9);
        switch (opcaoSelecionada) {
            case 1: ordenarTresNumeros(); break;
            case 2: verificarCapitalGoias(); break;
            case 3: executarCalculadora(); break;
            case 4: calcularQuadradoRaiz(); break;
            case 5: calcularMargemConsignacao(); break;
            case 6: calcularMediaFrequencia(); break;
            case 7: determinarSalaAluno(); break;
            case 8: calcularPesoIdeal(); break;
            case 9:
            case 0: return;
        }
    } while (1);
}

void menuEstruturaRepeticao(void) {
    int opcaoSelecionada;
    do {
        tela("ESTRUTURA DE REPETICAO");
        printf("= %-68s =\n", "1 - SOMA DE INTERVALO DE NUMEROS");
        printf("= %-68s =\n", "2 - CONVERSAO DE GRAUS");
        printf("= %-68s =\n", "3 - SERIE DE FETUCCINE");
        printf("= %-68s =\n", "4 - TAMANHO DE UM NOME");
        printf("= %-68s =\n", "5 - TABUADA");
        printf("= %-68s =\n", "6 - RETORNAR MENU ANTERIOR");
        printf("= %-68s =\n", "7 - RETORNAR AO MENU PRINCIPAL");
        linha(); printf("= %-68s =\n", "MENS: [Selecione uma opcao.]"); linha();
        opcaoSelecionada = lerInteiro("OPCAO [ ]: ", 1, 7);
        switch (opcaoSelecionada) {
            case 1: calcularIntervaloNumeros(); break;
            case 2: converterTemperatura(); break;
            case 3: gerarSerieFetuccine(); break;
            case 4: contarCaracteresNome(); break;
            case 5: gerarTabuada(); break;
            case 6:
            case 7: return;
        }
    } while (1);
}

void menuEstruturaVetores(void) {
    int opcaoSelecionada;
    do {
        tela("ESTRUTURA DE VETORES");
        printf("= %-68s =\n", "1 - MEDIAS DE ALUNOS");
        printf("= %-68s =\n", "2 - SOMA DE VETORES");
        printf("= %-68s =\n", "3 - COMPARAR ELEMENTOS DE VETORES");
        printf("= %-68s =\n", "4 - ORDENACAO DE VETORES");
        printf("= %-68s =\n", "5 - RETORNAR MENU ANTERIOR");
        printf("= %-68s =\n", "6 - RETORNAR AO MENU PRINCIPAL");
        linha(); printf("= %-68s =\n", "MENS: [Selecione uma opcao.]"); linha();
        opcaoSelecionada = lerInteiro("OPCAO [ ]: ", 1, 6);
        switch (opcaoSelecionada) {
            case 1: calcularMediasAlunos(); break;
            case 2: somarVetores(); break;
            case 3: compararVetores(); break;
            case 4: ordenarVetor(); break;
            case 5:
            case 6: return;
        }
    } while (1);
}

int main(void) {
    int opcaoSelecionada;
    configurarConsole();
    do {
        tela("MENU PRINCIPAL");
        printf("= %-68s =\n", "1 - ESTRUTURA SEQUENCIAL");
        printf("= %-68s =\n", "2 - ESTRUTURA CONDICIONAL");
        printf("= %-68s =\n", "3 - ESTRUTURA DE REPETICAO");
        printf("= %-68s =\n", "4 - VARIAVEIS COMPOSTAS HOMOGENEAS");
        printf("= %-68s =\n", "5 - ENCERRAR");
        linha(); printf("= %-68s =\n", "MENS: [Selecione uma opcao.]"); linha();
        opcaoSelecionada = lerInteiro("OPCAO [ ]: ", 1, 5);
        switch (opcaoSelecionada) {
            case 1: menuEstruturaSequencial(); break;
            case 2: menuEstruturaCondicional(); break;
            case 3: menuEstruturaRepeticao(); break;
            case 4: menuEstruturaVetores(); break;
            case 5: puts("MENS: Programa encerrado."); break;
        }
    } while (opcaoSelecionada != 5);
    return 0;
}
