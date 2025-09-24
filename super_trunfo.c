/*
 * SUPER TRUNFO EM C: FUNDAMENTOS E TÉCNICAS AVANÇADAS
 * 
 * Programa desenvolvido para o jogo Super Trunfo de Países
 * Implementa sistema de cadastro de cartas com informações detalhadas
 * sobre cidades, incluindo cálculos de propriedades derivadas.
 * 
 * Autor: Desenvolvido para trabalho acadêmico
 * Data: Setembro 2025
 * Curadoria de TI - TechNova
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Definições de constantes
#define MAX_CARTAS 32
#define MAX_NOME 50
#define MAX_ESTADO 30
#define MAX_CODIGO 10

// Estrutura para representar uma carta do Super Trunfo
typedef struct {
    char estado[MAX_ESTADO];
    char codigo[MAX_CODIGO];
    char nome_cidade[MAX_NOME];
    unsigned long populacao;
    double pib;                    // PIB em bilhões
    double area;                   // Área em km²
    int pontos_turisticos;
    double densidade_populacional; // Calculado: população/área
    double pib_per_capita;        // Calculado: PIB/população
} Carta;

// Variáveis globais
Carta cartas[MAX_CARTAS];
int total_cartas = 0;

// Protótipos das funções
void exibir_menu_principal(void);
void cadastrar_carta(void);
void exibir_cartas(void);
void comparar_cartas(void);
void calcular_propriedades_derivadas(Carta *carta);
void limpar_buffer(void);
int validar_codigo(const char *codigo);
void converter_maiuscula(char *str);
void exibir_carta_detalhada(const Carta *carta, int indice);
int buscar_carta_por_codigo(const char *codigo);

/*
 * Função principal do programa
 */
int main(void) {
    int opcao;
    
    printf("=================================================\n");
    printf("    SUPER TRUNFO EM C - PAÍSES E CIDADES\n");
    printf("=================================================\n");
    printf("Bem-vindo ao sistema de cadastro de cartas!\n\n");
    
    do {
        exibir_menu_principal();
        printf("Digite sua opção: ");
        
        if (scanf("%d", &opcao) != 1) {
            printf("Erro: Digite apenas números!\n\n");
            limpar_buffer();
            continue;
        }
        limpar_buffer();
        
        switch (opcao) {
            case 1:
                cadastrar_carta();
                break;
            case 2:
                exibir_cartas();
                break;
            case 3:
                comparar_cartas();
                break;
            case 4:
                printf("\nObrigado por usar o Super Trunfo em C!\n");
                printf("Desenvolvido com técnicas avançadas de programação.\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n\n");
        }
    } while (opcao != 4);
    
    return 0;
}

/*
 * Exibe o menu principal do programa
 */
void exibir_menu_principal(void) {
    printf("=================================================\n");
    printf("                 MENU PRINCIPAL\n");
    printf("=================================================\n");
    printf("1. Cadastrar nova carta\n");
    printf("2. Exibir cartas cadastradas\n");
    printf("3. Comparar cartas (jogar)\n");
    printf("4. Sair do programa\n");
    printf("=================================================\n");
}

/*
 * Função para cadastrar uma nova carta
 */
void cadastrar_carta(void) {
    if (total_cartas >= MAX_CARTAS) {
        printf("\nLimite máximo de cartas atingido (%d cartas)!\n\n", MAX_CARTAS);
        return;
    }
    
    Carta nova_carta;
    char codigo_temp[MAX_CODIGO];
    
    printf("\n=================================================\n");
    printf("           CADASTRO DE NOVA CARTA\n");
    printf("=================================================\n");
    
    // Entrada do estado
    printf("Estado: ");
    fgets(nova_carta.estado, MAX_ESTADO, stdin);
    nova_carta.estado[strcspn(nova_carta.estado, "\n")] = '\0';
    converter_maiuscula(nova_carta.estado);
    
    // Entrada e validação do código
    do {
        printf("Código da carta (ex: A01, B02): ");
        fgets(codigo_temp, MAX_CODIGO, stdin);
        codigo_temp[strcspn(codigo_temp, "\n")] = '\0';
        converter_maiuscula(codigo_temp);
        
        if (!validar_codigo(codigo_temp)) {
            printf("Código inválido! Use formato: Letra + 2 dígitos (ex: A01)\n");
            continue;
        }
        
        if (buscar_carta_por_codigo(codigo_temp) != -1) {
            printf("Código já existe! Use um código diferente.\n");
            continue;
        }
        
        strcpy(nova_carta.codigo, codigo_temp);
        break;
    } while (1);
    
    // Entrada do nome da cidade
    printf("Nome da cidade: ");
    fgets(nova_carta.nome_cidade, MAX_NOME, stdin);
    nova_carta.nome_cidade[strcspn(nova_carta.nome_cidade, "\n")] = '\0';
    
    // Entrada da população
    do {
        printf("População: ");
        if (scanf("%lu", &nova_carta.populacao) == 1 && nova_carta.populacao > 0) {
            break;
        }
        printf("População inválida! Digite um número positivo.\n");
        limpar_buffer();
    } while (1);
    limpar_buffer();
    
    // Entrada do PIB
    do {
        printf("PIB (em bilhões): ");
        if (scanf("%lf", &nova_carta.pib) == 1 && nova_carta.pib > 0) {
            break;
        }
        printf("PIB inválido! Digite um número positivo.\n");
        limpar_buffer();
    } while (1);
    limpar_buffer();
    
    // Entrada da área
    do {
        printf("Área (em km²): ");
        if (scanf("%lf", &nova_carta.area) == 1 && nova_carta.area > 0) {
            break;
        }
        printf("Área inválida! Digite um número positivo.\n");
        limpar_buffer();
    } while (1);
    limpar_buffer();
    
    // Entrada dos pontos turísticos
    do {
        printf("Número de pontos turísticos: ");
        if (scanf("%d", &nova_carta.pontos_turisticos) == 1 && nova_carta.pontos_turisticos >= 0) {
            break;
        }
        printf("Número inválido! Digite um número não negativo.\n");
        limpar_buffer();
    } while (1);
    limpar_buffer();
    
    // Calcular propriedades derivadas
    calcular_propriedades_derivadas(&nova_carta);
    
    // Adicionar carta ao array
    cartas[total_cartas] = nova_carta;
    total_cartas++;
    
    printf("\n✓ Carta cadastrada com sucesso!\n");
    printf("Código: %s | Cidade: %s\n", nova_carta.codigo, nova_carta.nome_cidade);
    printf("Densidade populacional: %.2f hab/km²\n", nova_carta.densidade_populacional);
    printf("PIB per capita: R$ %.2f mil\n\n", nova_carta.pib_per_capita);
}

/*
 * Calcula as propriedades derivadas de uma carta
 */
void calcular_propriedades_derivadas(Carta *carta) {
    // Densidade populacional = população / área
    carta->densidade_populacional = (double)carta->populacao / carta->area;
    
    // PIB per capita = (PIB em bilhões * 1.000.000.000) / população / 1000 (em milhares)
    carta->pib_per_capita = (carta->pib * 1000000.0) / (double)carta->populacao;
}

/*
 * Exibe todas as cartas cadastradas
 */
void exibir_cartas(void) {
    if (total_cartas == 0) {
        printf("\nNenhuma carta cadastrada ainda.\n\n");
        return;
    }
    
    printf("\n=================================================\n");
    printf("           CARTAS CADASTRADAS (%d)\n", total_cartas);
    printf("=================================================\n");
    
    for (int i = 0; i < total_cartas; i++) {
        exibir_carta_detalhada(&cartas[i], i + 1);
        if (i < total_cartas - 1) {
            printf("-------------------------------------------------\n");
        }
    }
    printf("=================================================\n\n");
}

/*
 * Exibe os detalhes de uma carta específica
 */
void exibir_carta_detalhada(const Carta *carta, int indice) {
    printf("Carta %d - Código: %s\n", indice, carta->codigo);
    printf("Estado: %s\n", carta->estado);
    printf("Cidade: %s\n", carta->nome_cidade);
    printf("População: %lu habitantes\n", carta->populacao);
    printf("PIB: R$ %.2f bilhões\n", carta->pib);
    printf("Área: %.2f km²\n", carta->area);
    printf("Pontos turísticos: %d\n", carta->pontos_turisticos);
    printf("Densidade populacional: %.2f hab/km²\n", carta->densidade_populacional);
    printf("PIB per capita: R$ %.2f mil\n", carta->pib_per_capita);
}

/*
 * Função para comparar duas cartas (jogar)
 */
void comparar_cartas(void) {
    if (total_cartas < 2) {
        printf("\nÉ necessário ter pelo menos 2 cartas para jogar!\n\n");
        return;
    }
    
    char codigo1[MAX_CODIGO], codigo2[MAX_CODIGO];
    int indice1, indice2, atributo;
    
    printf("\n=================================================\n");
    printf("              COMPARAR CARTAS\n");
    printf("=================================================\n");
    
    // Selecionar primeira carta
    do {
        printf("Digite o código da primeira carta: ");
        fgets(codigo1, MAX_CODIGO, stdin);
        codigo1[strcspn(codigo1, "\n")] = '\0';
        converter_maiuscula(codigo1);
        
        indice1 = buscar_carta_por_codigo(codigo1);
        if (indice1 == -1) {
            printf("Carta não encontrada! Tente novamente.\n");
        }
    } while (indice1 == -1);
    
    // Selecionar segunda carta
    do {
        printf("Digite o código da segunda carta: ");
        fgets(codigo2, MAX_CODIGO, stdin);
        codigo2[strcspn(codigo2, "\n")] = '\0';
        converter_maiuscula(codigo2);
        
        indice2 = buscar_carta_por_codigo(codigo2);
        if (indice2 == -1) {
            printf("Carta não encontrada! Tente novamente.\n");
        } else if (indice2 == indice1) {
            printf("Escolha uma carta diferente da primeira!\n");
            indice2 = -1;
        }
    } while (indice2 == -1);
    
    // Selecionar atributo para comparação
    printf("\nEscolha o atributo para comparação:\n");
    printf("1. População\n");
    printf("2. PIB\n");
    printf("3. Área\n");
    printf("4. Pontos turísticos\n");
    printf("5. Densidade populacional\n");
    printf("6. PIB per capita\n");
    
    do {
        printf("Atributo (1-6): ");
        if (scanf("%d", &atributo) == 1 && atributo >= 1 && atributo <= 6) {
            break;
        }
        printf("Opção inválida! Digite um número de 1 a 6.\n");
        limpar_buffer();
    } while (1);
    limpar_buffer();
    
    // Exibir cartas selecionadas
    printf("\n=== CARTA 1 ===\n");
    exibir_carta_detalhada(&cartas[indice1], 1);
    printf("\n=== CARTA 2 ===\n");
    exibir_carta_detalhada(&cartas[indice2], 2);
    
    // Realizar comparação
    printf("\n=== RESULTADO DA COMPARAÇÃO ===\n");
    
    const char *nomes_atributos[] = {
        "", "População", "PIB", "Área", "Pontos turísticos", 
        "Densidade populacional", "PIB per capita"
    };
    
    printf("Atributo comparado: %s\n", nomes_atributos[atributo]);
    
    int vencedor = 0; // 0 = empate, 1 = carta1, 2 = carta2
    
    switch (atributo) {
        case 1: // População
            if (cartas[indice1].populacao > cartas[indice2].populacao) vencedor = 1;
            else if (cartas[indice2].populacao > cartas[indice1].populacao) vencedor = 2;
            printf("Carta 1: %lu habitantes\n", cartas[indice1].populacao);
            printf("Carta 2: %lu habitantes\n", cartas[indice2].populacao);
            break;
        case 2: // PIB
            if (cartas[indice1].pib > cartas[indice2].pib) vencedor = 1;
            else if (cartas[indice2].pib > cartas[indice1].pib) vencedor = 2;
            printf("Carta 1: R$ %.2f bilhões\n", cartas[indice1].pib);
            printf("Carta 2: R$ %.2f bilhões\n", cartas[indice2].pib);
            break;
        case 3: // Área
            if (cartas[indice1].area > cartas[indice2].area) vencedor = 1;
            else if (cartas[indice2].area > cartas[indice1].area) vencedor = 2;
            printf("Carta 1: %.2f km²\n", cartas[indice1].area);
            printf("Carta 2: %.2f km²\n", cartas[indice2].area);
            break;
        case 4: // Pontos turísticos
            if (cartas[indice1].pontos_turisticos > cartas[indice2].pontos_turisticos) vencedor = 1;
            else if (cartas[indice2].pontos_turisticos > cartas[indice1].pontos_turisticos) vencedor = 2;
            printf("Carta 1: %d pontos\n", cartas[indice1].pontos_turisticos);
            printf("Carta 2: %d pontos\n", cartas[indice2].pontos_turisticos);
            break;
        case 5: // Densidade populacional
            if (cartas[indice1].densidade_populacional > cartas[indice2].densidade_populacional) vencedor = 1;
            else if (cartas[indice2].densidade_populacional > cartas[indice1].densidade_populacional) vencedor = 2;
            printf("Carta 1: %.2f hab/km²\n", cartas[indice1].densidade_populacional);
            printf("Carta 2: %.2f hab/km²\n", cartas[indice2].densidade_populacional);
            break;
        case 6: // PIB per capita
            if (cartas[indice1].pib_per_capita > cartas[indice2].pib_per_capita) vencedor = 1;
            else if (cartas[indice2].pib_per_capita > cartas[indice1].pib_per_capita) vencedor = 2;
            printf("Carta 1: R$ %.2f mil\n", cartas[indice1].pib_per_capita);
            printf("Carta 2: R$ %.2f mil\n", cartas[indice2].pib_per_capita);
            break;
    }
    
    printf("\n");
    if (vencedor == 0) {
        printf("🤝 EMPATE! As duas cartas têm o mesmo valor.\n");
    } else {
        printf("🏆 VENCEDOR: Carta %d (%s - %s)\n", 
               vencedor, 
               vencedor == 1 ? cartas[indice1].codigo : cartas[indice2].codigo,
               vencedor == 1 ? cartas[indice1].nome_cidade : cartas[indice2].nome_cidade);
    }
    printf("\n");
}

/*
 * Valida o formato do código da carta (Letra + 2 dígitos)
 */
int validar_codigo(const char *codigo) {
    if (strlen(codigo) != 3) return 0;
    if (!isalpha(codigo[0])) return 0;
    if (!isdigit(codigo[1]) || !isdigit(codigo[2])) return 0;
    return 1;
}

/*
 * Converte string para maiúsculas
 */
void converter_maiuscula(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

/*
 * Busca uma carta pelo código
 */
int buscar_carta_por_codigo(const char *codigo) {
    for (int i = 0; i < total_cartas; i++) {
        if (strcmp(cartas[i].codigo, codigo) == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * Limpa o buffer de entrada
 */
void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
