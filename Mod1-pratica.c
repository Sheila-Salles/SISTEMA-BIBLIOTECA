//==============================================================================
// PRÁTICA: SISTEMA DE BIBLIOTECA - NIVEL AVENTUREIRO
//
// OBJETIVO :
// Além de registrar informações básicas de cada livro (nome, autor,    
// editora e edição), o sistema também permitirá que usuários realizem e
// consultem empréstimos. Para isso, você utilizará ponteiros, alocação 
// dinâmica de memória com malloc e calloc e gerenciará a memória com free.
//=========================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//---Constantes Globais---
#define TAM_STRING 100
#define TAM_NOME_USUARIO 50
#define CAPACIDADE_INICIAL 5 // Capacidade inicial para teste (será alocada dinamicamente)

//---Definição da Estrutura (Struct)---
struct Livro {
    char nome[TAM_STRING];
    char autor[TAM_STRING];
    char editora[TAM_STRING];
    int edicao;

    // Informações de Empréstimo
    int emprestado;               // 0 = Disponível, 1 = Emprestado
    char *nomeUsuario;            // Ponteiro para nome do usuário (Alocação dinâmica)
};

//---PROTÓTIPOS DAS FUNÇÕES---
void limparBufferEntrada();
void cadastrarLivro(struct Livro **biblioteca_ptr, int *total, int *capacidade);
void realizarEmprestimo(struct Livro *biblioteca, int total);
void devolverLivro(struct Livro *biblioteca, int total);
void listarLivros(struct Livro *biblioteca, int total);
void liberarMemoria(struct Livro *biblioteca, int total);

//---Implementação da Função de Limpeza do Buffer---
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//---1. FUNÇÃO DE CADASTRO (usa realloc para redimensionar a lista)---
void cadastrarLivro(struct Livro **biblioteca_ptr, int *total, int *capacidade) {
    // 1. Verificar e Redimensionar (se necessário)
    if (*total == *capacidade) {
        *capacidade += CAPACIDADE_INICIAL; // Aumenta a capacidade
        
        // Usa realloc para aumentar o tamanho do array alocado
        struct Livro *novo_ptr = (struct Livro *)realloc(*biblioteca_ptr, *capacidade * sizeof(struct Livro));
        
        if (novo_ptr == NULL) {
            printf("\nERRO: Falha na realocação de memória para novos livros!\n");
            return;
        }
        *biblioteca_ptr = novo_ptr;
        printf("\nBiblioteca redimensionada! Nova capacidade: %d\n", *capacidade);
    }
    
    // 2. Coletar dados do novo livro
    struct Livro *novoLivro = &(*biblioteca_ptr)[*total];

    printf("\n--- Cadastro de Novo Livro %d ---\n", *total + 1);

    printf("Digite o nome do livro: ");
    fgets(novoLivro->nome, TAM_STRING, stdin);
    novoLivro->nome[strcspn(novoLivro->nome, "\n")] = 0;

    printf("Digite o autor: ");
    fgets(novoLivro->autor, TAM_STRING, stdin);
    novoLivro->autor[strcspn(novoLivro->autor, "\n")] = 0;

    printf("Digite a editora: ");
    fgets(novoLivro->editora, TAM_STRING, stdin);
    novoLivro->editora[strcspn(novoLivro->editora, "\n")] = 0;

    printf("Digite a edicao (numero): ");
    scanf("%d", &novoLivro->edicao);
    limparBufferEntrada();

    // 3. Inicializar Status de Empréstimo (NOVO)
    novoLivro->emprestado = 0;      // Inicia como disponível
    novoLivro->nomeUsuario = NULL; // Ponteiro nulo (sem alocação inicial)

    (*total)++;
    printf("\n Livro cadastrado com sucesso!\n");
}


//---2. FUNÇÃO DE EMPRÉSTIMO (usa malloc para o nome do usuário)---
void realizarEmprestimo(struct Livro *biblioteca, int total) {
    int id;
    printf("\n--- REALIZAR EMPRÉSTIMO ---\n");
    if (total == 0) {
        printf("Nenhum livro cadastrado para emprestar.\n");
        return;
    }

    printf("Digite o ID do livro (1 a %d): ", total);
    scanf("%d", &id);
    limparBufferEntrada();

    if (id < 1 || id > total) {
        printf("ID de livro inválido.\n");
        return;
    }

    struct Livro *livro = &biblioteca[id - 1];

    if (livro->emprestado == 1) {
        printf("ERRO: O livro '%s' já está emprestado para: %s\n", livro->nome, livro->nomeUsuario);
        return;
    }

    // Alocação dinâmica de memória para armazenar o nome do usuário
    livro->nomeUsuario = (char *)malloc(TAM_NOME_USUARIO * sizeof(char));
    if (livro->nomeUsuario == NULL) {
        printf("ERRO: Falha na alocação de memória para o nome do usuário.\n");
        return;
    }

    printf("Digite o nome do usuário que fará o empréstimo: ");
    fgets(livro->nomeUsuario, TAM_NOME_USUARIO, stdin);
    livro->nomeUsuario[strcspn(livro->nomeUsuario, "\n")] = 0;

    livro->emprestado = 1;
    printf("\nEmpréstimo de '%s' para %s realizado com sucesso!\n", livro->nome, livro->nomeUsuario);
}


//---3. FUNÇÃO DE DEVOLUÇÃO (usa free para liberar a memória do nome do usuário)---
void devolverLivro(struct Livro *biblioteca, int total) {
    int id;
    printf("\n--- DEVOLVER LIVRO ---\n");
    if (total == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    printf("Digite o ID do livro (1 a %d) para devolução: ", total);
    scanf("%d", &id);
    limparBufferEntrada();

    if (id < 1 || id > total) {
        printf("ID de livro inválido.\n");
        return;
    }

    struct Livro *livro = &biblioteca[id - 1];

    if (livro->emprestado == 0) {
        printf("ERRO: O livro '%s' já está disponível.\n", livro->nome);
        return;
    }

    // Libera a memória alocada para o nome do usuário
    free(livro->nomeUsuario);
    livro->nomeUsuario = NULL; // Evita ponteiros dangling
    livro->emprestado = 0;

    printf("\nDevolução de '%s' concluída com sucesso. Livro disponível.\n", livro->nome);
}


//---4. FUNÇÃO DE LISTAGEM (com status de empréstimo)---
void listarLivros(struct Livro *biblioteca, int total) {
    if (total == 0) {
        printf("\nNenhum livro cadastrado!\n");
        return;
    }
    printf("\n--- LISTAGEM DE LIVROS CADASTRADOS ---\n");
    for (int i = 0; i < total; i++) {
        printf("ID: %d\n", i + 1);
        printf(" Nome: %s\n", biblioteca[i].nome);
        printf(" Autor: %s\n", biblioteca[i].autor);
        
        printf(" Status: %s", (biblioteca[i].emprestado == 1) ? "EMPRESTADO" : "DISPONÍVEL");
        
        // Se estiver emprestado, mostra para quem
        if (biblioteca[i].emprestado == 1) {
            printf(" (para: %s)", biblioteca[i].nomeUsuario);
        }
        printf("\n-------------------------\n");
    }
    printf("Pressione Enter para continuar...");
    getchar();
}

//---5. FUNÇÃO PARA LIBERAR TODA A MEMÓRIA ALOCADA (Crucial)---
void liberarMemoria(struct Livro *biblioteca, int total) {
    // 1. Libera a memória alocada para o nome do usuário em CADA livro.
    for (int i = 0; i < total; i++) {
        // Verifica se o ponteiro existe e se o livro estava emprestado
        if (biblioteca[i].nomeUsuario != NULL) {
            free(biblioteca[i].nomeUsuario);
            biblioteca[i].nomeUsuario = NULL;
        }
    }
    
    // 2. Libera a memória alocada para o array principal de structs.
    free(biblioteca);
    printf("\nMemória da biblioteca liberada com sucesso!\n");
}


//---Função Principal (main)---
int main() {
    // Alocação dinâmica do array de structs usando ponteiro
    struct Livro *biblioteca = (struct Livro *)calloc(CAPACIDADE_INICIAL, sizeof(struct Livro));
    
    // Verifica se a alocação inicial falhou
    if (biblioteca == NULL) {
        printf("ERRO FATAL: Falha na alocação inicial de memória.\n");
        return 1;
    }
    
    int totalLivros = 0;
    int capacidade = CAPACIDADE_INICIAL;
    int opcao;

    //---Laço Principal do Menu---
    do {
        printf("\n===============================\n");
        printf("BIBLIOTECA - GESTÃO DE EMPRÉSTIMOS\n");
        printf("===============================\n");
        printf("1. Cadastrar novo Livro\n");
        printf("2. Listar todos os Livros\n");
        printf("3. Realizar Empréstimo\n"); // NOVO
        printf("4. Devolver Livro\n");      // NOVO
        printf("0. Sair e Liberar Memória\n");
        printf("===============================\n");
        printf("Escolha uma opcao: ");

        scanf("%d", &opcao);
        limparBufferEntrada();

        switch (opcao) {
            case 1:
                // Passa o endereço do ponteiro de biblioteca (ponteiro duplo) para permitir realloc
                cadastrarLivro(&biblioteca, &totalLivros, &capacidade);
                break;
            case 2:
                listarLivros(biblioteca, totalLivros);
                break;
            case 3: // NOVO: Empréstimo
                realizarEmprestimo(biblioteca, totalLivros);
                break;
            case 4: // NOVO: Devolução
                devolverLivro(biblioteca, totalLivros);
                break;
            case 0:
                printf("\nSaindo do sistema...");
                break;
            default:
                printf("\nOpção inválida! Pressione Enter para tentar novamente.");
                getchar();
                break;
        }
    } while (opcao != 0);

    // CRUCIAL: Libera toda a memória antes de encerrar o programa
    liberarMemoria(biblioteca, totalLivros);

    return 0;
}

