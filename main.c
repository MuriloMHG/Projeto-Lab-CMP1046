#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <conio.h>
#include <windows.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>

//FEITO PELOS ALUNOS: GABRIEL COELHO, MURILO HENRIQUE GOMES E VICTOR ROBERTI

int atualizarPrestacao(void);
int ColunaEntrada(int colunaPadrao);
int calcularCirculo(void);
int calcularHipotenusa(void);
int calcularLosango(void);
int calcularQuadrado(void);
int consumoVeiculo(void);
int calcularQuadradoRaiz(void);
int calcularPesoIdeal(void);
int compararVetores(void);
int converterTemperaturas(void);
int calcularMediasAlunos(void);
int calcularMediaFrequencia(void);
int calcularMargemConsignacao(void);
int contarNome(void);
int criarTabuada(void);
int gerarSomaVetores(void);
int informarCapital(void);
int informarSala(void);
int ordenarNumeros(void);
int ordenarVetor(void);
int simularCalculadora(void);
int somarIntervalo(void);
int gerarFetuccine(void);
int FinalizarPrograma(void);
const char *FormatarNumero(double valor, int casas);
void gotoxy(int x, int y);
void Janela(int Col, int Lin, int Colunas, int Linhas, char Char);
double LerNumero(int Col, int Lin, int inteiro);
int LerOpcao(int limite);
int PausarOuVoltar(void);
double LerValor(int Col, int Lin, double minimo, double maximo, int inteiro);
void LerTexto(int Col, int Lin, char *texto, int capacidade);
void LinhaHorizontal(int Col, int Lin, int Colunas, char Char);
void LinhaVertical(int Col, int Lin, int Colunas, int Linhas, char Char);
void Mensagem(const char *texto);
int menuFiguras(void);
void menuPrincipal(void);
void menuCondicional(void);
void menuRepeticao(void);
void menuSequencial(void);
void menuVetores(void);
void PrepararPrograma(const char *titulo);
void PrepararTelaVetores(const char *titulo, const char *descricao);
void TextoJanela(void);
void MostrarVetor(const char *titulo, const int vetor[], int quantidade, int linha);
int NumeroAleatorio(void);
int PrimeiraLetra(const char *texto);

/* Parte 2: estrutura condicional. */
int ordenarNumeros(void)
{
    int a, b, c, opcao, troca;
    do
    {
        PrepararPrograma("2.0 - ORDENAR 3 NUMEROS");
        gotoxy(5, 9); printf("Primeiro numero : ");
        a = (int)LerValor(35, 9, -1000000, 1000000, 1);
        gotoxy(5, 10); printf("Segundo numero  : ");
        b = (int)LerValor(35, 10, -1000000, 1000000, 1);
        gotoxy(5, 11); printf("Terceiro numero : ");
        c = (int)LerValor(35, 11, -1000000, 1000000, 1);
        if (a > b) { troca = a; a = b; b = troca; }
        if (b > c) { troca = b; b = c; c = troca; }
        if (a > b) { troca = a; a = b; b = troca; }
        gotoxy(5, 15); printf("Ordem crescente: %d, %d, %d", a, b, c);
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int informarCapital(void)
{
    int i;
    wchar_t letra;
    wchar_t letras[64];
    char nome[64];
    int opcao;
    int valido;
    do
    {
        PrepararPrograma("2.1 - CAPITAL DE GOIAS");
        gotoxy(5, 9); printf("Qual e a capital de Goias?: ");
        LerTexto(35, 9, nome, sizeof(nome));
        valido = MultiByteToWideChar(GetConsoleCP(), 0, nome, -1, letras, 64) > 0;
        for (i = 0; valido && letras[i] && i < 7; i++)
        {
            char esperado[] = "goiania";
            letra = towlower(letras[i]);
            if (letra == L'á' || letra == L'à' || letra == L'â' || letra == L'ã') letra = L'a';
            if (letra == L'í' || letra == L'ì' || letra == L'î') letra = L'i';
            if (letra != (wchar_t)esperado[i]) valido = 0;
        }
        if (i != 7 || letras[i] != L'\0') valido = 0;
        gotoxy(5, 15);
        printf("%s", valido ? "Correto! A capital de Goias e Goiania." :
                             "Resposta incorreta. A capital de Goias e Goiania.");
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int simularCalculadora(void)
{
    double a, b;
    int operacao, opcao;
    double resultado;
    do
    {
        PrepararPrograma("2.2 - CALCULADORA");
        gotoxy(5, 8); printf("1-Somar  2-Subtrair  3-Multiplicar  4-Dividir  5-Voltar");
        gotoxy(5, 9); printf("Operacao: ");
        operacao = (int)LerValor(35, 9, 1, 5, 1);
        if (operacao == 5) return 2;
        gotoxy(5, 10); printf("Primeiro numero: ");
        a = LerValor(35, 10, -1000000, 1000000, 0);
        gotoxy(5, 11); printf("Segundo numero : ");
        b = LerValor(35, 11, -1000000, 1000000, 0);
        gotoxy(5, 15);
        if (operacao == 4 && b == 0)
            printf("Divisao por zero nao e permitida.");
        else
        {
            if (operacao == 1) resultado = a + b;
            else if (operacao == 2) resultado = a - b;
            else if (operacao == 3) resultado = a * b;
            else resultado = a / b;
            printf("Resultado: %s", FormatarNumero(resultado, 2));
        }
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int calcularQuadradoRaiz(void)
{
    int numero, opcao;
    double raiz;
    int raizInteira;
    do
    {
        PrepararPrograma("2.3 - QUADRADO E RAIZ");
        gotoxy(5, 9); printf("Numero inteiro: ");
        numero = (int)LerValor(35, 9, INT_MIN, INT_MAX, 1);
        gotoxy(5, 14); printf("Quadrado: %lld", (long long)numero * numero);
        gotoxy(5, 15);
        if (numero < 0)
        {
            printf("Raiz quadrada real: nao existe para numero negativo.");
            gotoxy(5, 16); printf("Nao e um quadrado perfeito.");
        }
        else
        {
            raiz = sqrt((double)numero);
            raizInteira = (int)raiz;
            printf("Raiz quadrada: %s", FormatarNumero(raiz, 4));
            gotoxy(5, 16);
            printf("%s", raizInteira * raizInteira == numero ?
                          "E um quadrado perfeito." : "Nao e um quadrado perfeito.");
        }
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int calcularMargemConsignacao(void)
{
    double emprestimo;
    int opcao;
    double parcela;
    int parcelas;
    double salario;
    do
    {
        PrepararPrograma("2.4 - MARGEM DE CONSIGNACAO");
        gotoxy(5, 9); printf("Salario mensal (R$): ");
        salario = LerNumero(35, 9, 0);
        gotoxy(5, 10); printf("Emprestimo (R$)   : ");
        emprestimo = LerNumero(35, 10, 0);
        gotoxy(5, 11); printf("Numero de parcelas: ");
        parcelas = (int)LerNumero(35, 11, 1);
        parcela = emprestimo / parcelas;
        gotoxy(5, 14); printf("Parcela mensal: R$ %.2f", parcela);
        gotoxy(5, 15); printf("Limite (30%%): R$ %.2f", salario * 0.30);
        gotoxy(5, 16); printf("Emprestimo %s.", parcela <= salario * 0.30 ?
                              "pode ser concedido" : "nao pode ser concedido");
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int calcularMediaFrequencia(void)
{
    int aulas;
    int faltas;
    double frequencia;
    int i;
    double media;
    double n1, n2;
    char nome[64];
    double notas[4];
    int opcao;
    do
    {
        PrepararPrograma("2.5 - MEDIA FINAL E FREQUENCIA");
        gotoxy(5, 8); printf("Nome do aluno: ");
        LerTexto(35, 8, nome, sizeof(nome));
        for (i = 0; i < 4; i++)
        {
            gotoxy(5, 9 + i); printf("Nota %d (0 a 10): ", i + 1);
            notas[i] = LerValor(35, 9 + i, 0, 10, 0);
        }
        PrepararPrograma("2.5 - MEDIA FINAL E FREQUENCIA");
        gotoxy(5, 9); printf("Numero de aulas dadas: ");
        aulas = (int)LerNumero(35, 9, 1);
        gotoxy(5, 11); printf("Numero de faltas: ");
        faltas = (int)LerValor(35, 11, 0, aulas, 1);
        n1 = (notas[0] + notas[1]) / 2.0;
        n2 = (notas[2] + notas[3]) / 2.0;
        media = (2.0 * n1 + 3.0 * n2) / 5.0;
        frequencia = 100.0 * (aulas - faltas) / aulas;
        gotoxy(5, 14); printf("Aluno: %.50s", nome);
        gotoxy(5, 15); printf("N1: %s  N2: %s  Media final: %s",
                              FormatarNumero(n1, 2), FormatarNumero(n2, 2),
                              FormatarNumero(media, 2));
        gotoxy(5, 16); printf("Frequencia: %s%%", FormatarNumero(frequencia, 2));
        gotoxy(5, 17); printf("Situacao: %s", media >= 7.5 && frequencia >= 75.0 ?
                               "APROVADO" : "REPROVADO");
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int informarSala(void)
{
    int letra;
    char nome[64];
    int opcao, sala;
    do
    {
        PrepararPrograma("2.6 - SALA DE PROVA");
        gotoxy(5, 9); printf("Nome do aluno: ");
        LerTexto(35, 9, nome, sizeof(nome));
        letra = PrimeiraLetra(nome);
        sala = letra <= 'K' ? 110 : letra <= 'N' ? 120 : 130;
        gotoxy(5, 15); printf("Aluno: %.50s", nome);
        gotoxy(5, 16); printf("Sala de prova: %d", sala);
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int calcularPesoIdeal(void)
{
    double altura;
    int opcao;
    double peso;
    int sexo;
    do
    {
        PrepararPrograma("2.7 - PESO IDEAL");
        gotoxy(5, 9); printf("Altura em metros: ");
        altura = LerValor(35, 9, 0.5, 2.5, 0);
        gotoxy(5, 10); printf("1-Homem  2-Mulher  3-Voltar");
        gotoxy(5, 11); printf("Sexo: ");
        sexo = (int)LerValor(35, 11, 1, 3, 1);
        if (sexo == 3) return 2;
        peso = sexo == 1 ? altura * 72.7 - 58.0 : altura * 62.1 - 44.7;
        gotoxy(5, 15); printf("Peso ideal: %s kg", FormatarNumero(peso, 2));
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int somarIntervalo(void)
{
    int a, b, i;
    double media;
    int opcao, pares;
    long long soma;
    do
    {
        PrepararPrograma("3.0 - INTERVALO DE NUMEROS");
        gotoxy(5, 9); printf("Primeiro inteiro positivo: ");
        a = (int)LerNumero(35, 9, 1);
        gotoxy(5, 11); printf("Segundo inteiro positivo : ");
        b = (int)LerNumero(35, 11, 1);
        gotoxy(5, 15);
        if (a < b)
        {
            soma = 0;
            for (i = a; i <= b; i++) soma += i;
            media = (double)soma / (b - a + 1);
            printf("Media do intervalo [%d, %d]: %s", a, b, FormatarNumero(media, 2));
        }
        else if (a > b)
        {
            pares = 0;
            for (i = a; i >= b; i--) if (i % 2 == 0) pares++;
            printf("Quantidade de pares em [%d, %d]: %d", a, b, pares);
        }
        else printf("Os dois numeros sao iguais: %d.", a);
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int converterTemperaturas(void)
{
    double celsius, fahrenheit;
    int opcao;
    do
    {
        PrepararPrograma("3.1 - CONVERSAO DE GRAUS");
        gotoxy(5, 9); printf("Temperatura em Celsius: ");
        celsius = LerValor(35, 9, -273.15, 1000000, 0);
        fahrenheit = 1.8 * celsius + 32.0;
        gotoxy(5, 15); printf("Temperatura em Fahrenheit: %s F", FormatarNumero(fahrenheit, 2));
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int gerarFetuccine(void)
{
    long long anterior, atual;
    int i, linha, n, opcao;
    long long proximo;
    do
    {
        PrepararPrograma("3.2 - SERIE DE FETUCCINE");
        gotoxy(5, 9); printf("Primeiro termo : ");
        anterior = (long long)LerValor(35, 9, -1000000, 1000000, 1);
        gotoxy(5, 10); printf("Segundo termo  : ");
        atual = (long long)LerValor(35, 10, -1000000, 1000000, 1);
        gotoxy(5, 11); printf("Numero de termos (3 a 30): ");
        n = (int)LerValor(35, 11, 3, 30, 1);
        linha = 14;
        gotoxy(5, linha++); printf("1: %lld", anterior);
        gotoxy(5, linha++); printf("2: %lld", atual);
        for (i = 3; i <= n; i++)
        {
            proximo = i % 2 ? atual + anterior : atual - anterior;
            if (linha > 19)
            {
                opcao = PausarOuVoltar();
                if (opcao != 1) return opcao;
                PrepararPrograma("3.2 - SERIE DE FETUCCINE");
                linha = 14;
            }
            gotoxy(5, linha++); printf("%d: %lld", i, proximo);
            anterior = atual;
            atual = proximo;
        }
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int contarNome(void)
{
    int caracteres, i;
    char nome[64];
    int opcao;
    do
    {
        PrepararPrograma("3.3 - TAMANHO DE UM NOME");
        gotoxy(5, 9); printf("Nome completo: ");
        LerTexto(35, 9, nome, sizeof(nome));
        caracteres = 0;
        for (i = 0; nome[i] != '\0'; i++)
            if (((unsigned char)nome[i] & 0xC0) != 0x80) caracteres++;
        gotoxy(5, 15); printf("O nome digitado e %.50s", nome);
        gotoxy(5, 16); printf("e tem %d caracteres.", caracteres);
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int criarTabuada(void)
{
    int i, linha;
    double numero;
    int operacao, opcao;
    double resultado;
    char simbolo;
    do
    {
        PrepararPrograma("3.4 - TABUADA");
        gotoxy(5, 8); printf("1-Soma  2-Subtracao  3-Multiplicacao  4-Divisao  5-Voltar");
        gotoxy(5, 9); printf("Operacao: ");
        operacao = (int)LerValor(35, 9, 1, 5, 1);
        if (operacao == 5) return 2;
        gotoxy(5, 11); printf("Numero: ");
        numero = LerValor(35, 11, -1000000, 1000000, 0);
        simbolo = operacao == 1 ? '+' : operacao == 2 ? '-' : operacao == 3 ? '*' : '/';
        linha = 14;
        for (i = 1; i <= 10; i++)
        {
            if (linha > 19)
            {
                opcao = PausarOuVoltar();
                if (opcao != 1) return opcao;
                PrepararPrograma("3.4 - TABUADA");
                linha = 14;
            }
            if (operacao == 1) resultado = numero + i;
            else if (operacao == 2) resultado = numero - i;
            else if (operacao == 3) resultado = numero * i;
            else resultado = numero / i;
            gotoxy(5, linha++); printf("%s %c %d = %s", FormatarNumero(numero, 2),
                                        simbolo, i, FormatarNumero(resultado, 2));
        }
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int calcularMediasAlunos(void)
{
    int i;
    double media[3], mediaFinal, notas[9];
    int opcao;
    do
    {
        PrepararPrograma("4.0 - MEDIAS DE ALUNOS");
        for (i = 0; i < 9; i++)
        {
            if (i > 0 && i % 3 == 0)
            {
                PrepararPrograma("4.0 - MEDIAS DE ALUNOS");
            }
            gotoxy(5, 9 + i % 3); printf("Nota %d (0 a 10): ", i + 1);
            notas[i] = LerValor(35, 9 + i % 3, 0, 10, 0);
        }
        for (i = 0; i < 3; i++)
            media[i] = (notas[3*i] + notas[3*i+1] + notas[3*i+2]) / 3.0;
        mediaFinal = (media[0] + media[1] + media[2]) / 3.0;
        PrepararTelaVetores("4.0 - MEDIAS DE ALUNOS", "MEDIAS DAS NOTAS");
        for (i = 0; i < 3; i++)
        {
            gotoxy(5, 10 + i);
            printf("Media %d (notas %d a %d): %s", i + 1, 3*i+1, 3*i+3,
                   FormatarNumero(media[i], 2));
        }
        gotoxy(5, 15); printf("Media final das 3 medias: %s", FormatarNumero(mediaFinal, 2));
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int gerarSomaVetores(void)
{
    int i, opcao, vetA[10], vetB[10], vetC[10];
    do
    {
        for (i = 0; i < 10; i++)
        {
            vetA[i] = NumeroAleatorio();
            vetB[i] = NumeroAleatorio();
            vetC[i] = vetA[i] + vetB[i];
        }
        PrepararTelaVetores("4.1 - SOMA DE VETORES", "VETORES GERADOS - HORIZONTAL");
        MostrarVetor("VET-A", vetA, 10, 10);
        MostrarVetor("VET-B", vetB, 10, 11);
        MostrarVetor("VET-C", vetC, 10, 12);
        gotoxy(5, 15); printf("VET-C = VET-A + VET-B, elemento a elemento.");
        gotoxy(5, 16); printf("Opcao 1: ver os mesmos vetores na vertical.");
        opcao = PausarOuVoltar();
        if (opcao != 1) return opcao;
        PrepararTelaVetores("4.1 - SOMA DE VETORES", "VETORES GERADOS - VERTICAL");
        gotoxy(5, 8); printf("POSICAO    VET-A    VET-B    VET-C");
        for (i = 0; i < 10; i++)
        {
            gotoxy(5, 9 + i);
            printf("%7d %8d %8d %8d", i + 1, vetA[i], vetB[i], vetC[i]);
        }
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int compararVetores(void)
{
    int encontrou, i, j, linha, opcao, vetA[10], vetB[10];
    do
    {
        for (i = 0; i < 10; i++)
        {
            vetA[i] = NumeroAleatorio();
            vetB[i] = NumeroAleatorio();
        }
        PrepararTelaVetores("4.2 - ELEMENTOS COMUNS", "VETORES GERADOS");
        MostrarVetor("VET-A", vetA, 10, 10);
        MostrarVetor("VET-B", vetB, 10, 11);
        gotoxy(5, 14); printf("Opcao 1: ver os valores comuns e suas posicoes.");
        opcao = PausarOuVoltar();
        if (opcao != 1) return opcao;
        PrepararTelaVetores("4.2 - ELEMENTOS COMUNS", "VALORES COMUNS E POSICOES");
        MostrarVetor("VET-A", vetA, 10, 9);
        MostrarVetor("VET-B", vetB, 10, 10);
        gotoxy(5, 12); printf("Posicoes numeradas de 1 a 10:");
        linha = 13;
        encontrou = 0;
        for (i = 0; i < 10; i++)
            for (j = 0; j < 10; j++)
                if (vetA[i] == vetB[j])
                {
                    if (linha > 19)
                    {
                        opcao = PausarOuVoltar();
                        if (opcao != 1) return opcao;
                        PrepararTelaVetores("4.2 - ELEMENTOS COMUNS", "VALORES COMUNS E POSICOES");
                        MostrarVetor("VET-A", vetA, 10, 9);
                        MostrarVetor("VET-B", vetB, 10, 10);
                        gotoxy(5, 12); printf("Posicoes numeradas de 1 a 10:");
                        linha = 13;
                    }
                    gotoxy(5, linha++);
                    printf("Valor %d: VET-A[%d] e VET-B[%d]", vetA[i], i + 1, j + 1);
                    encontrou = 1;
                }
        if (!encontrou) { gotoxy(5, 13); printf("Nao ha elementos comuns entre VET-A e VET-B."); }
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int ordenarVetor(void)
{
    int i, j, opcao, ordenado[10], original[10], troca;
    do
    {
        for (i = 0; i < 10; i++)
            original[i] = ordenado[i] = NumeroAleatorio();
        for (i = 0; i < 9; i++)
            for (j = i + 1; j < 10; j++)
                if (ordenado[i] > ordenado[j])
                {
                    troca = ordenado[i];
                    ordenado[i] = ordenado[j];
                    ordenado[j] = troca;
                }
        PrepararTelaVetores("4.3 - ORDENACAO DE VETORES", "VETOR ORIGINAL E VETOR ORDENADO");
        MostrarVetor("ORIGINAL", original, 10, 11);
        MostrarVetor("ORDENADO", ordenado, 10, 13);
        gotoxy(5, 16); printf("O vetor ordenado esta em ordem crescente.");
        opcao = FinalizarPrograma();
    } while (opcao == 1);
    return opcao;
}

int atualizarPrestacao(void)
{
    int diasAtraso;
    double juros;
    double multa;
    int opcao;
    double prestacao;
    double valorAtualizado;

    do
    {
        Janela(1, 1, 90, 24, '=');
        gotoxy(29, 5);
        printf("ATUALIZAR PRESTACAO DE VEICULO");
        gotoxy(42, 7);
        printf("ENTRADA");

        Mensagem("Informe o valor original. Use ponto para separar os centavos.");
        gotoxy(5, 9);
        printf("Valor original da prestacao : ");
        prestacao = LerNumero(35, 9, 0);

        Mensagem("Informe a quantidade inteira de dias de atraso, maior que zero.");
        gotoxy(5, 11);
        printf("Quantidade de dias de atraso: ");
        diasAtraso = (int)LerNumero(35, 11, 1);

        multa = prestacao * 0.05;

        juros = prestacao * 0.09 * diasAtraso / 30.0;
        valorAtualizado = prestacao + multa + juros;

        gotoxy(43, 13);
        printf("SAIDA");
        gotoxy(5, 14);
        printf("Valor original  : R$ %.2f", prestacao);
        gotoxy(5, 15);
        printf("Multa de 5%%     : R$ %.2f", multa);
        gotoxy(5, 16);
        printf("Juros por atraso: R$ %.2f", juros);
        gotoxy(5, 18);
        printf("VALOR ATUALIZADO: R$ %.2f", valorAtualizado);
        gotoxy(5, 19);
        printf("Juros simples   : 9%% ao mes. Mes considerado: 30 dias.");

        opcao = FinalizarPrograma();
    } while (opcao == 1);

    return opcao;
}

int calcularCirculo(void)
{
    double area;
    int opcao;
    double perimetro;
    const double PI = 3.141592653589793;
    double raio;

    do
    {
        PrepararPrograma("1.2 - CIRCULO");
        gotoxy(5, 9);
        printf("Raio do circulo: ");
        raio = LerNumero(35, 9, 0);

        area = PI * raio * raio;
        perimetro = 2.0 * PI * raio;

        gotoxy(5, 14);
        printf("Area     : %s unidades quadradas", FormatarNumero(area, 2));
        gotoxy(5, 16);
        printf("Perimetro: %s unidades", FormatarNumero(perimetro, 2));
        gotoxy(5, 19);
        printf("Area = PI * raio * raio | Perimetro = 2 * PI * raio");
        opcao = FinalizarPrograma();
    } while (opcao == 1);

    return opcao;
}

int calcularHipotenusa(void)
{
    double cateto1;
    double cateto2;
    double hipotenusa;
    int opcao;

    do
    {
        PrepararPrograma("1.1 - TRIANGULO RETANGULO");
        gotoxy(5, 9);
        printf("Primeiro cateto: ");
        cateto1 = LerNumero(35, 9, 0);
        gotoxy(5, 11);
        printf("Segundo cateto : ");
        cateto2 = LerNumero(35, 11, 0);

        hipotenusa = sqrt(cateto1 * cateto1 + cateto2 * cateto2);

        gotoxy(5, 15);
        printf("Hipotenusa: %s unidades", FormatarNumero(hipotenusa, 2));
        gotoxy(5, 19);
        printf("Hipotenusa = raiz quadrada de (cateto1^2 + cateto2^2)");
        opcao = FinalizarPrograma();
    } while (opcao == 1);

    return opcao;
}

int calcularLosango(void)
{
    double area;
    double diagonalMaior;
    double diagonalMenor;
    int opcao;

    do
    {
        PrepararPrograma("1.4 - LOSANGO");
        gotoxy(5, 9);
        printf("Diagonal maior: ");
        diagonalMaior = LerNumero(35, 9, 0);
        gotoxy(5, 11);
        printf("Diagonal menor: ");
        diagonalMenor = LerNumero(35, 11, 0);

        area = (diagonalMaior * diagonalMenor) / 2.0;

        gotoxy(5, 15);
        printf("Area do losango: %s unidades quadradas", FormatarNumero(area, 2));
        gotoxy(5, 19);
        printf("Area = (diagonal maior * diagonal menor) / 2");
        opcao = FinalizarPrograma();
    } while (opcao == 1);

    return opcao;
}

int calcularQuadrado(void)
{
    double area;
    double diagonal;
    double lado;
    int opcao;
    double perimetro;

    do
    {
        PrepararPrograma("1.3 - QUADRADO");
        gotoxy(5, 9);
        printf("Lado do quadrado: ");
        lado = LerNumero(35, 9, 0);

        area = lado * lado;
        perimetro = 4.0 * lado;
        diagonal = lado * sqrt(2.0);

        gotoxy(5, 14);
        printf("Area     : %s unidades quadradas", FormatarNumero(area, 2));
        gotoxy(5, 16);
        printf("Perimetro: %s unidades", FormatarNumero(perimetro, 2));
        gotoxy(5, 18);
        printf("Diagonal : %s unidades", FormatarNumero(diagonal, 2));
        gotoxy(5, 19);
        printf("Area = lado^2 | Perimetro = 4 * lado | Diagonal = lado * raiz(2)");
        opcao = FinalizarPrograma();
    } while (opcao == 1);

    return opcao;
}

int consumoVeiculo(void)
{
    double distancia;
    double duracao;
    double etanolA;
    double etanolB;
    double etanolC;
    double gasolinaA;
    double gasolinaB;
    double gasolinaC;
    double gastoEtanolA;
    double gastoEtanolB;
    double gastoEtanolC;
    double gastoGasolinaA;
    double gastoGasolinaB;
    double gastoGasolinaC;
    int opcao;
    const double precoEtanol = 2.90;
    const double precoGasolina = 3.80;
    double velocidadeMedia;

    do
    {
        PrepararPrograma("2 - CONSUMO DE VEICULO");
        gotoxy(5, 9);
        printf("Duracao da viagem (horas): ");
        duracao = LerNumero(35, 9, 0);
        gotoxy(5, 11);
        printf("Velocidade media (km/h)  : ");
        velocidadeMedia = LerNumero(35, 11, 0);

        distancia = duracao * velocidadeMedia;

        gasolinaA = distancia / 8.0;
        gasolinaB = distancia / 10.0;
        gasolinaC = distancia / 12.0;

        etanolA = gasolinaA * 1.40;
        etanolB = gasolinaB * 1.40;
        etanolC = gasolinaC * 1.40;

        gastoGasolinaA = gasolinaA * precoGasolina;
        gastoGasolinaB = gasolinaB * precoGasolina;
        gastoGasolinaC = gasolinaC * precoGasolina;
        gastoEtanolA = etanolA * precoEtanol;
        gastoEtanolB = etanolB * precoEtanol;
        gastoEtanolC = etanolC * precoEtanol;

        gotoxy(5, 14);
        printf("TIPO  GASOLINA (L)   GASTO (R$)   ETANOL (L)    GASTO (R$)");
        gotoxy(5, 15);
        printf("A     %12s %12.2f %12s %13.2f",
               FormatarNumero(gasolinaA, 2), gastoGasolinaA,
               FormatarNumero(etanolA, 2), gastoEtanolA);
        gotoxy(5, 16);
        printf("B     %12s %12.2f %12s %13.2f",
               FormatarNumero(gasolinaB, 2), gastoGasolinaB,
               FormatarNumero(etanolB, 2), gastoEtanolB);
        gotoxy(5, 17);
        printf("C     %12s %12.2f %12s %13.2f",
               FormatarNumero(gasolinaC, 2), gastoGasolinaC,
               FormatarNumero(etanolC, 2), gastoEtanolC);
        gotoxy(5, 18);
        printf("Distancia: %s km | Gasolina: A = 8, B = 10, C = 12 km/l",
               FormatarNumero(distancia, 2));
        gotoxy(5, 19);
        printf("Precos por litro: gasolina R$ 3.80 | etanol R$ 2.90");
        opcao = FinalizarPrograma();
    } while (opcao == 1);

    return opcao;
}

int FinalizarPrograma(void)
{
    int opcao;

    gotoxy(3, 23);
    printf("%-86s", "");
    gotoxy(3, 23);
    printf("OPCAO [  ]");
    gotoxy(16, 23);
    printf("1-Repetir  2-Retornar ao menu anterior");
    Mensagem("Escolha 1 para repetir ou 2 para voltar ao menu anterior.");

    opcao = LerOpcao(2);

    return opcao == 0 ? 2 : opcao;
}

int PausarOuVoltar(void)
{
    int opcao;

    gotoxy(3, 23);
    printf("%-86s", "");
    gotoxy(3, 23);
    printf("OPCAO [  ]");
    gotoxy(16, 23);
    printf("1-Continuar  2-Voltar ao menu anterior");
    Mensagem("Escolha 1 para continuar ou 2 para voltar ao menu anterior.");

    opcao = LerOpcao(2);
    return opcao == 0 ? 2 : opcao;
}

const char *FormatarNumero(double valor, int casas)
{
    char *fim;
    static unsigned int proximo;
    char *texto;
    static char textos[8][64];

    texto = textos[proximo++ % 8];
    snprintf(texto, 64, "%.*f", casas, valor);
    fim = texto + strlen(texto) - 1;
    while (fim > texto && *fim == '0' && strchr(texto, '.') != NULL)
        *fim-- = '\0';
    if (*fim == '.') *fim = '\0';
    if (strcmp(texto, "-0") == 0) strcpy(texto, "0");
    return texto;
}

void gotoxy(int x, int y)
{
    COORD posicao;

    fflush(stdout);
    posicao.X = (SHORT)(x - 1);
    posicao.Y = (SHORT)(y - 1);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posicao);
}

void Janela(int Col, int Lin, int Colunas, int Linhas, char Char)
{
    HANDLE console;
    DWORD modoOriginal = 0;

    system("cls");
    console = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleMode(console, &modoOriginal);
    SetConsoleMode(console, modoOriginal & ~ENABLE_WRAP_AT_EOL_OUTPUT);

    LinhaHorizontal(Col, Lin, Colunas, Char);
    LinhaHorizontal(Col, Lin + 2, Colunas, Char);
    LinhaHorizontal(Col, Lin + 19, Colunas, Char);
    LinhaHorizontal(Col, Lin + 21, Colunas, Char);
    LinhaHorizontal(Col, Lin + Linhas - 1, Colunas, Char);
    LinhaVertical(Col, Lin, Colunas, Linhas, Char);
    TextoJanela();

    fflush(stdout);
    SetConsoleMode(console, modoOriginal);
}

double LerNumero(int Col, int Lin, int inteiro)
{
    double numero;
    int tamanho = 0;
    int tecla;
    char texto[16] = "";

    Col = ColunaEntrada(Col);
    for (;;)
    {
        gotoxy(Col + tamanho, Lin);
        tecla = _getch();


        if (tecla == 0 || tecla == 224)
        {
            _getch();
        }
        else
         if (tecla == 8 && tamanho > 0)
        {
            tamanho--;
            texto[tamanho] = '\0';
            gotoxy(Col + tamanho, Lin);
            printf(" ");
        }
        else
         if (tecla == 13)
        {
            numero = strtod(texto, NULL);
            if (numero > 0 && (!inteiro || numero <= INT_MAX))
                return numero;

            Mensagem("Digite um numero positivo valido e pressione Enter.");
        }
        else
         if (tamanho < 15 &&
                 ((tecla >= '0' && tecla <= '9') ||
                  (!inteiro && tecla == '.' && strchr(texto, '.') == NULL)))
        {
            texto[tamanho] = (char)tecla;
            tamanho++;
            texto[tamanho] = '\0';
            printf("%c", tecla);
        }
    }
}

int LerOpcao(int limite)
{
    int Opcao = -1;
    int tecla;

    for (;;)
    {
        gotoxy(10, 23);
        if (Opcao >= 0)
            printf("%d ]", Opcao);
        else
            printf("  ]");
        gotoxy(10, 23);
        tecla = _getch();

        if (tecla == 27)
            return 0;

        if (tecla == 0 || tecla == 224)
        {
            _getch();
        }
        else if (tecla >= '0' && tecla <= '9')
        {
            Opcao = tecla - '0';
        }
        else
         if (tecla == 8)
        {
            Opcao = -1;
        }
        else
         if (tecla == 13)
        {
            if (Opcao >= 1 && Opcao <= limite)
                return Opcao;

            Mensagem("Opcao invalida. Escolha uma das opcoes mostradas no menu.");
            Opcao = -1;
        }
    }
}

double LerValor(int Col, int Lin, double minimo, double maximo, int inteiro)
{
    char *fim;
    int tamanho = 0;
    int tecla;
    char texto[24] = "";
    double valor;
    Col = ColunaEntrada(Col);
    for (;;)
    {
        gotoxy(Col + tamanho, Lin);
        tecla = _getch();
        if (tecla == 0 || tecla == 224) _getch();
        else if (tecla == 8 && tamanho > 0)
        {
            texto[--tamanho] = '\0';
            gotoxy(Col + tamanho, Lin); printf(" ");
        }
        else if (tecla == 13)
        {
            valor = strtod(texto, &fim);
            if (tamanho > 0 && *fim == '\0' && isfinite(valor) &&
                valor >= minimo && valor <= maximo &&
                (!inteiro || floor(valor) == valor)) return valor;
            Mensagem("Valor invalido ou fora do intervalo permitido.");
        }
        else if (tamanho < 22 &&
                 ((tecla >= '0' && tecla <= '9') ||
                  (tecla == '-' && tamanho == 0 && minimo < 0) ||
                  (!inteiro && tecla == '.' && !strchr(texto, '.'))))
        {
            texto[tamanho++] = (char)tecla;
            texto[tamanho] = '\0';
            printf("%c", tecla);
        }
    }
}

void LerTexto(int Col, int Lin, char *texto, int capacidade)
{
    int i, tamanho = 0, tecla, valido;
    texto[0] = '\0';
    Col = ColunaEntrada(Col);
    for (;;)
    {
        gotoxy(Col + tamanho, Lin);
        tecla = _getch();
        if (tecla == 0 || tecla == 224) _getch();
        else if (tecla == 8 && tamanho > 0)
        {
            texto[--tamanho] = '\0';
            gotoxy(Col + tamanho, Lin); printf(" ");
        }
        else if (tecla == 13)
        {
            valido = 0;
            for (i = 0; i < tamanho; i++) if (texto[i] != ' ') valido = 1;
            if (valido) return;
            Mensagem("Digite um nome valido e pressione Enter.");
        }
        else if (tecla >= 32 && tecla <= 255 && tamanho < capacidade - 1 &&
                 Col + tamanho < 87)
        {
            texto[tamanho++] = (char)tecla;
            texto[tamanho] = '\0';
            printf("%c", tecla);
        }
    }
}

void MostrarVetor(const char *titulo, const int vetor[], int quantidade, int linha)
{
    int i;
    gotoxy(5, linha); printf("%-9s", titulo);
    for (i = 0; i < quantidade; i++) printf(" %5d", vetor[i]);
}

int NumeroAleatorio(void)
{
    return 1 + rand() % 99;
}

int ColunaEntrada(int colunaPadrao)
{
    CONSOLE_SCREEN_BUFFER_INFO posicao;

    fflush(stdout);
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &posicao))
        return posicao.dwCursorPosition.X + 1;
    return colunaPadrao;
}

int PrimeiraLetra(const char *texto)
{
    wchar_t letra;
    wchar_t letras[64];
    while (*texto == ' ') texto++;
    if (!*texto || !MultiByteToWideChar(GetConsoleCP(), 0, texto, -1, letras, 64))
        return 'A';
    letra = letras[0];
    letra = towupper(letra);
    if (letra == L'Á' || letra == L'À' || letra == L'Â' || letra == L'Ã') letra = L'A';
    if (letra == L'É' || letra == L'Ê') letra = L'E';
    if (letra == L'Í') letra = L'I';
    if (letra == L'Ó' || letra == L'Ô' || letra == L'Õ') letra = L'O';
    if (letra == L'Ú' || letra == L'Ü') letra = L'U';
    if (letra == L'Ç') letra = L'C';
    return letra >= L'A' && letra <= L'Z' ? (int)letra : 'A';
}

void LinhaHorizontal(int Col, int Lin, int Colunas, char Char)
{
    int i;

    gotoxy(Col, Lin);
    for (i = 0; i < Colunas; i++)
        printf("%c", Char);
}

void LinhaVertical(int Col, int Lin, int Colunas, int Linhas, char Char)
{
    int i;

    for (i = 1; i < Linhas - 1; i++)
    {
        gotoxy(Col, Lin + i);
        printf("%c", Char);
        gotoxy(Col + Colunas - 1, Lin + i);
        printf("%c", Char);
    }
}

int main(void)
{
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned)time(NULL));
    system("color F0");
    system("mode con cols=90 lines=25");

    menuPrincipal();

    gotoxy(1, 25);
    return 0;
}

void Mensagem(const char *texto)
{
    gotoxy(10, 21);
    printf("%-77.77s", texto);
    fflush(stdout);
}

void menuCondicional(void)
{
    int opcao;
    do
    {
        Janela(1, 1, 90, 24, '=');
        gotoxy(34, 5); printf("ESTRUTURA CONDICIONAL");
        gotoxy(8, 7); printf("1 - ORDENAR 3 NUMEROS INTEIROS");
        gotoxy(8, 8); printf("2 - CAPITAL DE GOIAS");
        gotoxy(8, 9); printf("3 - CALCULADORA");
        gotoxy(8, 10); printf("4 - QUADRADO E RAIZ QUADRADA");
        gotoxy(8, 11); printf("5 - MARGEM DE CONSIGNACAO");
        gotoxy(8, 12); printf("6 - MEDIA FINAL E FREQUENCIA");
        gotoxy(8, 13); printf("7 - ALUNOS PELO NOME");
        gotoxy(8, 14); printf("8 - PESO IDEAL");
        gotoxy(8, 15); printf("9 - RETORNAR AO MENU ANTERIOR");
        gotoxy(16, 23); printf("1-8 Programas  9-Anterior");
        Mensagem("Escolha uma atividade ou 9 para voltar ao menu anterior.");
        opcao = LerOpcao(9);
        switch (opcao)
        {
            case 1: ordenarNumeros(); break;
            case 2: informarCapital(); break;
            case 3: simularCalculadora(); break;
            case 4: calcularQuadradoRaiz(); break;
            case 5: calcularMargemConsignacao(); break;
            case 6: calcularMediaFrequencia(); break;
            case 7: informarSala(); break;
            case 8: calcularPesoIdeal(); break;
        }
    } while (opcao != 9 && opcao != 0);
}

void menuRepeticao(void)
{
    int opcao;
    do
    {
        Janela(1, 1, 90, 24, '=');
        gotoxy(34, 5); printf("ESTRUTURA DE REPETICAO");
        gotoxy(8, 8); printf("1 - INTERVALO DE NUMEROS");
        gotoxy(8, 9); printf("2 - CONVERSAO DE GRAUS");
        gotoxy(8, 10); printf("3 - SERIE DE FETUCCINE");
        gotoxy(8, 11); printf("4 - TAMANHO DE UM NOME");
        gotoxy(8, 12); printf("5 - TABUADA");
        gotoxy(8, 13); printf("6 - RETORNAR AO MENU ANTERIOR");
        gotoxy(16, 23); printf("1-5 Programas  6-Anterior");
        Mensagem("Escolha uma atividade ou 6 para voltar ao menu anterior.");
        opcao = LerOpcao(6);
        switch (opcao)
        {
            case 1: somarIntervalo(); break;
            case 2: converterTemperaturas(); break;
            case 3: gerarFetuccine(); break;
            case 4: contarNome(); break;
            case 5: criarTabuada(); break;
        }
    } while (opcao != 6 && opcao != 0);
}

void menuVetores(void)
{
    int opcao;
    do
    {
        Janela(1, 1, 90, 24, '=');
        gotoxy(35, 5); printf("ESTRUTURA DE VETORES");
        gotoxy(8, 8); printf("1 - MEDIAS DE ALUNOS");
        gotoxy(8, 9); printf("2 - SOMA DE VETORES");
        gotoxy(8, 10); printf("3 - COMPARAR ELEMENTOS DE VETORES");
        gotoxy(8, 11); printf("4 - ORDENACAO DE VETORES");
        gotoxy(8, 12); printf("5 - RETORNAR AO MENU ANTERIOR");
        gotoxy(16, 23); printf("1-4 Programas  5-Anterior");
        Mensagem("Escolha uma atividade ou 5 para voltar ao menu anterior.");
        opcao = LerOpcao(5);
        switch (opcao)
        {
            case 1: calcularMediasAlunos(); break;
            case 2: gerarSomaVetores(); break;
            case 3: compararVetores(); break;
            case 4: ordenarVetor(); break;
        }
    } while (opcao != 5 && opcao != 0);
}

int menuFiguras(void)
{
    int Opcao;
    int retorno;

    do
    {
        Janela(1, 1, 90, 24, '=');
        gotoxy(36, 5);
        printf("FIGURAS GEOMETRICAS");
        gotoxy(8, 7);
        printf("1 - TRIANGULO RETANGULO: HIPOTENUSA");
        gotoxy(8, 8);
        printf("2 - CIRCULO: AREA E PERIMETRO");
        gotoxy(8, 9);
        printf("3 - QUADRADO: AREA, PERIMETRO E DIAGONAL");
        gotoxy(8, 10);
        printf("4 - LOSANGO: AREA");
        gotoxy(8, 11);
        printf("5 - RETORNAR AO MENU ANTERIOR");
        gotoxy(8, 12);
        printf("6 - RETORNAR AO MENU PRINCIPAL");
        gotoxy(8, 15);
        printf("Use a mesma unidade para todas as medidas de uma figura.");
        gotoxy(16, 23);
        printf("1-Triangulo 2-Circulo 3-Quadrado 4-Losango 5-Anterior 6-Principal");
        Mensagem("Escolha a figura, 5 para o menu anterior ou 6 para o principal.");
        Opcao = LerOpcao(6);
        retorno = 5;

        switch (Opcao)
        {
            case 1:
                retorno = calcularHipotenusa();
                break;
            case 2:
                retorno = calcularCirculo();
                break;
            case 3:
                retorno = calcularQuadrado();
                break;
            case 4:
                retorno = calcularLosango();
                break;
            case 6:
                return 6;
        }

        if (retorno == 6)
            return 6;
    } while (Opcao != 5 && Opcao != 0);

    return 5;
}

void menuPrincipal(void)
{
    int Opcao;

    do
    {
        Janela(1, 1, 90, 24, '=');
        gotoxy(38, 5);
        printf("MENU PRINCIPAL");
        gotoxy(8, 8);
        printf("1 - ESTRUTURA SEQUENCIAL");
        gotoxy(8, 9);
        printf("2 - ESTRUTURA CONDICIONAL");
        gotoxy(8, 10);
        printf("3 - ESTRUTURA DE REPETICAO");
        gotoxy(8, 11);
        printf("4 - VARIAVEIS COMPOSTAS HOMOGENEAS");
        gotoxy(8, 12);
        printf("5 - ENCERRAR");
        gotoxy(8, 15);
        printf("Escolha a estrutura. Depois, escolha o programa.");
        gotoxy(16, 23);
        printf("1-Sequencial  2-Condicional  3-Repeticao  4-Vetores  5-Sair");
        Mensagem("Digite 1, 2, 3, 4 ou 5 e pressione Enter. 5 encerra o programa.");

        Opcao = LerOpcao(5);

        switch (Opcao)
        {
            case 1:
                menuSequencial();
                break;

            case 2:
                menuCondicional();
                break;

            case 3:
                menuRepeticao();
                break;

            case 4:
                menuVetores();
                break;

            case 5:
                break;
        }
    } while (Opcao != 5);
}

void menuSequencial(void)
{
    int Opcao;

    do
    {
        Janela(1, 1, 90, 24, '=');
        gotoxy(36, 5);
        printf("ESTRUTURA SEQUENCIAL");
        gotoxy(8, 8);
        printf("1 - FIGURAS GEOMETRICAS");
        gotoxy(8, 9);
        printf("2 - CONSUMO DE VEICULO");
        gotoxy(8, 10);
        printf("3 - ATUALIZAR PRESTACAO DE VEICULO");
        gotoxy(8, 11);
        printf("4 - RETORNAR AO MENU ANTERIOR");
        gotoxy(8, 15);
        printf("Selecione a atividade que deseja executar.");
        gotoxy(16, 23);
        printf("1-Figuras  2-Consumo  3-Prestacao  4-Anterior");
        Mensagem("Escolha 1, 2, 3 ou 4 e pressione Enter.");
        Opcao = LerOpcao(4);

        switch (Opcao)
        {
            case 1:
                if (menuFiguras() == 6)
                    return;
                break;
            case 2:
                if (consumoVeiculo() == 6)
                    return;
                break;
            case 3:
                if (atualizarPrestacao() == 6)
                    return;
                break;
            case 4:
                break;
        }
    } while (Opcao != 4 && Opcao != 0);
}

void PrepararPrograma(const char *titulo)
{
    Janela(1, 1, 90, 24, '=');
    gotoxy(46 - (int)strlen(titulo) / 2, 5);
    printf("%s", titulo);
    gotoxy(42, 7);
    printf("ENTRADA");
    gotoxy(43, 13);
    printf("SAIDA");
    Mensagem("Digite valores positivos. Use ponto para decimais e confirme com Enter.");
}

void PrepararTelaVetores(const char *titulo, const char *descricao)
{
    Janela(1, 1, 90, 24, '=');
    gotoxy(46 - (int)strlen(titulo) / 2, 5);
    printf("%s", titulo);
    gotoxy(46 - (int)strlen(descricao) / 2, 7);
    printf("%s", descricao);
}

void TextoJanela(void)
{
    gotoxy(38, 2);
    printf("PROJETO CMP1046");
    gotoxy(3, 21);
    printf("MENS: [");
    gotoxy(88, 21);
    printf("]");
    gotoxy(3, 23);
    printf("OPCAO [  ]");
}
