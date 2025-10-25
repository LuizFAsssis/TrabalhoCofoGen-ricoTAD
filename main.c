#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cofo.h"
#include "vehicle.h"
#define true 1
#define false 0


#ifdef _WIN32
    #include <windows.h>
#endif

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void listarVeiculos(gCofo *c) {
    printf("\n========================================\n");
    printf("       LISTAGEM DE VEICULOS\n");
    printf("========================================\n");
    
    Vehicle *v = (Vehicle*)gcofGetFirst(c);
    int contador = 1;
    
    if (v == NULL) {
        printf(">>> Colecao vazia! <<<\n");
    } else {
        while (v != NULL) {
            printf("%d. ", contador++);
            printVehicle(v);
            v = (Vehicle*)gcofGetNext(c);
        }
    }
    printf("========================================\n");
}

void inserirVeiculo(gCofo *c) {
    char modelo[30];
    int ano;
    float preco;
    
    printf("\n=== INSERIR VEICULO ===\n");
    
    printf("Modelo: ");
    fgets(modelo, 30, stdin);
    modelo[strcspn(modelo, "\n")] = '\0'; 
    
    printf("Ano: ");
    scanf("%d", &ano);
    
    printf("Preco: R$ ");
    scanf("%f", &preco);
    limparBuffer();
    
    Vehicle *v = vehicleCreate(modelo, ano, preco);
    if (v == NULL) {
        printf("ERRO: Falha ao criar veiculo!\n");
        return;
    }
    
    if (gcofInsert(c, v)) {
        printf(">>> Veiculo inserido com sucesso!\n");
    } else {
        printf("ERRO: Nao foi possivel inserir (colecao cheia?)!\n");
        free(v);
    }
}

void removerVeiculo(gCofo *c) {
    int opcao;
    Vehicle *removido = NULL;
    
    printf("\n=== REMOVER VEICULO ===\n");
    printf("Remover por:\n");
    printf("1. Modelo\n");
    printf("2. Ano\n");
    printf("3. Preco\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    limparBuffer();
    
    switch(opcao) {
        case 1: {
            char modelo[30];
            printf("Digite o modelo: ");
            fgets(modelo, 30, stdin);
            modelo[strcspn(modelo, "\n")] = '\0';
            
            removido = (Vehicle*)gcofRemove(c, modelo, cmpModel);
            break;
        }
        case 2: {
            int ano;
            printf("Digite o ano: ");
            scanf("%d", &ano);
            limparBuffer();
            
            removido = (Vehicle*)gcofRemove(c, &ano, cmpYear);
            break;
        }
        case 3: {
            float preco;
            printf("Digite o preco: R$ ");
            scanf("%f", &preco);
            limparBuffer();
            
            removido = (Vehicle*)gcofRemove(c, &preco, cmpPrice);
            break;
        }
        default:
            printf("Opcao invalida!\n");
            return;
    }
    
    if (removido != NULL) {
        printf(">>> Veiculo removido com sucesso:\n    ");
        printVehicle(removido);
        free(removido); 
    } else {
        printf(">>> Veiculo nao encontrado!\n");
    }
}

void consultarVeiculo(gCofo *c) {
    int opcao;
    Vehicle *encontrado = NULL;
    
    printf("\n=== CONSULTAR VEICULO ===\n");
    printf("Consultar por:\n");
    printf("1. Modelo\n");
    printf("2. Ano\n");
    printf("3. Preco\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    limparBuffer();
    
    switch(opcao) {
        case 1: {
            char modelo[30];
            printf("Digite o modelo: ");
            fgets(modelo, 30, stdin);
            modelo[strcspn(modelo, "\n")] = '\0';
            
            encontrado = (Vehicle*)gcofQuery(c, modelo, cmpModel);
            break;
        }
        case 2: {
            int ano;
            printf("Digite o ano: ");
            scanf("%d", &ano);
            limparBuffer();
            
            encontrado = (Vehicle*)gcofQuery(c, &ano, cmpYear);
            break;
        }
        case 3: {
            float preco;
            printf("Digite o preco: R$ ");
            scanf("%f", &preco);
            limparBuffer();
            
            encontrado = (Vehicle*)gcofQuery(c, &preco, cmpPrice);
            break;
        }
        default:
            printf("Opcao invalida!\n");
            return;
    }
    
    if (encontrado != NULL) {
        printf(">>> Veiculo ENCONTRADO:\n    ");
        printVehicle(encontrado);
    } else {
        printf(">>> Veiculo NAO encontrado!\n");
    }
}

void esvaziarConcessionaria(gCofo *c) {
    printf("\n=== ESVAZIAR CONCESSIONARIA ===\n");
    printf("Tem certeza? (s/n): ");
    char confirmacao;
    scanf("%c", &confirmacao);
    limparBuffer();
    
    if (confirmacao == 's' || confirmacao == 'S') {
        gcofClear(c, freeVehicle);
        printf(">>> Concessionaria esvaziada com sucesso!\n");
    } else {
        printf(">>> Operacao cancelada.\n");
    }
}

void mostrarMenu() {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   SISTEMA DE CONCESSIONARIA - MENU     ║\n");
    printf("╠════════════════════════════════════════╣\n");
    printf("║  1. Inserir veiculo                    ║\n");
    printf("║  2. Remover veiculo                    ║\n");
    printf("║  3. Consultar veiculo                  ║\n");
    printf("║  4. Listar todos os veiculos           ║\n");
    printf("║  5. Esvaziar concessionaria            ║\n");
    printf("║  6. Destruir concessionaria e sair     ║\n");
    printf("║  0. Sair (sem destruir)                ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("Opcao: ");
}

int main() {

     #ifdef _WIN32
        SetConsoleOutputCP(65001);
        SetConsoleCP(65001);
    #endif
    
    int opcao;
    int colecaoCriada = 0;
    int capacidade;
    
    printf("\n");
    printf("************************************************\n");
    printf("*    SISTEMA DE CONCESSIONARIA COM TAD         *\n");
    printf("************************************************\n");
    
    printf("     SELECIONE CAPACIDADE DE CARROS:            ");
    scanf("%d", &capacidade);
    printf("\n[INICIALIZANDO] Criando concessionaria...\n");
    gCofo *concessionaria = gcofCreate(capacidade);
    
    if (concessionaria == NULL) {
        printf("ERRO FATAL: Nao foi possivel criar a colecao!\n");
        return 1;
    }
    
    printf(">>> Concessionaria criada com sucesso! (Capacidade: %d)\n", capacidade);
    colecaoCriada = true;
  
    while (true) {
        mostrarMenu();
        scanf("%d", &opcao);
        limparBuffer();
        
        if (!colecaoCriada && opcao != 0) {
            printf("\nERRO: Concessionaria nao foi criada!\n");
            continue;
        }
        
        switch (opcao) {
            case 1:
                inserirVeiculo(concessionaria);
                break;
                
            case 2:
                removerVeiculo(concessionaria);
                break;
                
            case 3:
                consultarVeiculo(concessionaria);
                break;
                
            case 4:
                listarVeiculos(concessionaria);
                break;
                
            case 5:
                esvaziarConcessionaria(concessionaria);
                break;
                
            case 6:
                printf("\n=== DESTRUIR COLECAO ===\n");
                
                Vehicle *v = (Vehicle*)gcofGetFirst(concessionaria);
                if (v != NULL) {
                    printf("AVISO: A concessionaria ainda tem veiculos!\n");
                    printf("Deseja esvaziar antes de destruir? (s/n): ");
                    char confirma;
                    scanf("%c", &confirma);
                    limparBuffer();
                    
                    if (confirma == 's' || confirma == 'S') {
                        gcofClear(concessionaria, freeVehicle);
                        printf(">>> Concessionaria esvaziada.\n");
                    } else {
                        printf(">>> Operacao cancelada.\n");
                        break;
                    }
                }
                
                if (gcofDestroy(concessionaria)) {
                    printf(">>> Concessionaria destruida com sucesso!\n");
                    printf("\n************************************************\n");
                    printf("*         PROGRAMA FINALIZADO!                 *\n");
                    printf("************************************************\n\n");
                    return 0;
                } else {
                    printf("ERRO: Nao foi possivel destruir a colecao!\n");
                }
                break;
                
            case 0:
                printf("\n>>> Saindo sem destruir a colecao...\n");
                printf("AVISO: Memoria pode nao ter sido liberada!\n");
                printf("\n************************************************\n");
                printf("*         PROGRAMA FINALIZADO!                 *\n");
                printf("************************************************\n\n");
                return 0;
                
            default:
                printf("\n>>> Opcao invalida! Tente novamente.\n");
        }
        
        printf("\nPressione ENTER para continuar...");
        getchar();
    }
    
    return 0;
}