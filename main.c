#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[100];
    char telefone[20];
    char email[100];
} Contato;

int validar_email(char *email) {
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') {
            return 1;
        }
    }
    return 0;
}

int contar_contatos(int total) {
    return total;
}

void exibir_contato(Contato c) {
    printf("Nome: %s\n", c.nome);
    printf("Telefone: %s\n", c.telefone);
    printf("E-mail: %s\n", c.email);
    printf("-----------------------------------\n");
}

void criar_contato(Contato **lista, int *total) {
    int novo_total = *total + 1;
    Contato *temp = (Contato *) malloc(novo_total * sizeof(Contato));

    if (temp == NULL) {
        return;
    }

    for (int i = 0; i < *total; i++) {
        temp[i] = (*lista)[i];
    }

    printf("\n--- Adicionar Novo Contato ---\n");
    printf("Nome: ");
    scanf(" %[^\n]s", temp[*total].nome);

    printf("Telefone: ");
    scanf(" %[^\n]s", temp[*total].telefone);

    int email_valido = 0;
    while (email_valido == 0) {
        printf("E-mail: ");
        scanf(" %[^\n]s", temp[*total].email);

        if (validar_email(temp[*total].email) == 1) {
            email_valido = 1;
        } else {
            printf("Erro: O email precisa conter '@'.\n");
        }
    }

    if (*lista != NULL) {
        free(*lista);
    }

    *lista = temp;
    *total = novo_total;

    printf("\nContato adicionado com sucesso!\n");
}

void listar_todos(Contato *lista, int total) {
    if (total == 0) {
        printf("\nA lista de contatos esta vazia.\n");
        return;
    }

    printf("\n--- Lista de Todos os Contatos (%d) ---\n", contar_contatos(total));
    for (int i = 0; i < total; i++) {
        printf("[%d] ", i + 1);
        exibir_contato(lista[i]);
    }
}

void buscar_contato(Contato *lista, int total) {
    if (total == 0) {
        printf("\nA lista esta vazia.\n");
        return;
    }

    char termo[100];
    printf("\nDigite o nome para buscar: ");
    scanf(" %[^\n]s", termo);

    int encontrados = 0;
    printf("\n--- Resultados da Busca ---\n");
    for (int i = 0; i < total; i++) {
        if (strstr(lista[i].nome, termo) != NULL) {
            printf("[%d] ", i + 1);
            exibir_contato(lista[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum contato encontrado.\n");
    }
}

void remover_contato(Contato **lista, int *total) {
    if (*total == 0) {
        printf("\nA lista esta vazia.\n");
        return;
    }

    listar_todos(*lista, *total);

    int indice;
    printf("Digite o numero do contato que deseja remover: ");
    scanf("%d", &indice);

    if (indice < 1 || indice > *total) {
        printf("Indice invalido!\n");
        return;
    }

    int pos_remover = indice - 1;
    int novo_total = *total - 1;

    Contato *temp = NULL;

    if (novo_total > 0) {
        temp = (Contato *) malloc(novo_total * sizeof(Contato));
        
        int j = 0;
        for (int i = 0; i < *total; i++) {
            if (i != pos_remover) {
                temp[j] = (*lista)[i];
                j++;
            }
        }
    }

    free(*lista);
    *lista = temp;
    *total = novo_total;

    printf("\nContato removido com sucesso!\n");
}

void liberar_memoria(Contato *lista) {
    if (lista != NULL) {
        free(lista);
    }
}

int main() {
    Contato *lista_contatos = NULL;
    int total_contatos = 0;
    int opcao;

    do {
        printf("\n======= GERENCIADOR DE CONTATOS =======\n");
        printf("1. Adicionar Contato\n");
        printf("2. Listar Todos os Contatos\n");
        printf("3. Buscar Contato pelo Nome\n");
        printf("4. Remover Contato\n");
        printf("5. Quantidade de Contatos Cadastrados\n");
        printf("0. Sair e Liberar Memoria\n");
        printf("=======================================\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                criar_contato(&lista_contatos, &total_contatos);
                break;
            case 2:
                listar_todos(lista_contatos, total_contatos);
                break;
            case 3:
                buscar_contato(lista_contatos, total_contatos);
                break;
            case 4:
                remover_contato(&lista_contatos, &total_contatos);
                break;
            case 5:
                printf("\nTotal de contatos cadastrados: %d\n", contar_contatos(total_contatos));
                break;
            case 0:
                liberar_memoria(lista_contatos);
                lista_contatos = NULL;
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}   