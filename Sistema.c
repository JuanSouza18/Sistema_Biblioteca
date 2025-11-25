#include <stdio.h>
#include <string.h>

#define max_livros 100
#define max_pessoas 100
#define max_exemplares 10

typedef struct {
    char nome[50];
    char cpf[15];
} Pessoa;

typedef struct {
    char nome[50];
    char autor[50];
    int ano_publicacao;
    int id;
    int qtd_disponivel;
    Pessoa emprestimos[max_pessoas];
    int total_emprestimos;
} Livro;

typedef struct {
    Livro livros[max_livros];
    int total_livros;
} Biblioteca;

// FUNÇÃO ESSENCIAL PARA EVITAR ERROS DE INPUT (LIMPEZA DE BUFFER)
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cadastrarLivro(Biblioteca *b) {
    if (b->total_livros >= max_livros) {
        printf("Limite máximo de livros atingido!\n");
        return;
    }

    Livro novo;
    printf("\n=== Cadastro de Livro ===\n");
    printf("ID do livro: ");
    if (scanf("%d", &novo.id) != 1) { // Verifica se a leitura foi bem-sucedida
        printf("ERRO: ID inválido!\n");
        limparBuffer();
        return;
    }
    limparBuffer(); // Corrigido: Limpeza após scanf

    for (int i = 0; i < b->total_livros; i++) {
        if (b->livros[i].id == novo.id) {
            printf("ERRO: Já existe um livro com essa ID!\n");
            return;
        }
    }

    printf("Nome do livro: ");
    // getchar() removido, substituído por limparBuffer() antes
    fgets(novo.nome, 50, stdin);
    novo.nome[strcspn(novo.nome, "\n")] = 0;

    printf("Autor do livro: ");
    fgets(novo.autor, 50, stdin);
    novo.autor[strcspn(novo.autor, "\n")] = 0;

    printf("Ano de publicação: ");
    scanf("%d", &novo.ano_publicacao);
    limparBuffer(); // Corrigido: Limpeza após scanf

    printf("Quantidade disponível (máx. %d): ", max_exemplares);
    scanf("%d", &novo.qtd_disponivel);
    limparBuffer(); // Corrigido: Limpeza após scanf

    if (novo.qtd_disponivel > max_exemplares)
        novo.qtd_disponivel = max_exemplares;

    novo.total_emprestimos = 0;
    b->livros[b->total_livros++] = novo;

    printf("Livro cadastrado com sucesso!\n");
}

void exibirLivros(Biblioteca *b) {
    if (b->total_livros == 0) {
        printf("Nenhum livro cadastrado!\n");
        return;
    }

    printf("\n=== LIVROS CADASTRADOS ===\n");
    for (int i = 0; i < b->total_livros; i++) {
        Livro l = b->livros[i];
        printf("\nID: %d\nNome: %s\nAutor: %s\nAno: %d\nDisponíveis: %d\n",
               l.id, l.nome, l.autor, l.ano_publicacao, l.qtd_disponivel);
    }
}

void buscarLivro(Biblioteca *b) {
    if (b->total_livros == 0) {
        printf("Nenhum livro cadastrado!\n");
        return;
    }

    int id;
    printf("Digite o ID do livro: ");
    scanf("%d", &id);
    limparBuffer(); // Corrigido: Limpeza após scanf

    for (int i = 0; i < b->total_livros; i++) {
        if (b->livros[i].id == id) {
            Livro l = b->livros[i];
            printf("\n=== LIVRO ENCONTRADO ===\n");
            printf("Nome: %s\nAutor: %s\nAno: %d\nDisponíveis: %d\n",
                   l.nome, l.autor, l.ano_publicacao, l.qtd_disponivel);
            return;
        }
    }
    printf("Livro não encontrado!\n");
}

void emprestarLivro(Biblioteca *b) {
    int id;
    printf("Digite o ID do livro para empréstimo: ");
    scanf("%d", &id);
    limparBuffer(); // Corrigido: Limpeza após scanf

    for (int i = 0; i < b->total_livros; i++) {
        if (b->livros[i].id == id) {
            Livro *l = &b->livros[i];

            if (l->qtd_disponivel == 0) {
                printf("Nenhum exemplar disponível!\n");
                return;
            }

            Pessoa p;
            // getchar() removido, substituído por limparBuffer() antes
            printf("Nome da pessoa: ");
            fgets(p.nome, 50, stdin);
            p.nome[strcspn(p.nome, "\n")] = 0;
            printf("CPF: ");
            fgets(p.cpf, 15, stdin);
            p.cpf[strcspn(p.cpf, "\n")] = 0;

            for (int j = 0; j < l->total_emprestimos; j++) {
                if (strcmp(l->emprestimos[j].cpf, p.cpf) == 0) {
                    printf("Essa pessoa já pegou este livro!\n");
                    return;
                }
            }

            l->emprestimos[l->total_emprestimos++] = p;
            l->qtd_disponivel--;
            printf("Empréstimo realizado com sucesso!\n");
            return;
        }
    }
    printf("Livro não encontrado!\n");
}

void devolverLivro(Biblioteca *b) {
    int id;
    char cpf[15];
    printf("Digite o ID do livro para devolução: ");
    scanf("%d", &id);
    limparBuffer(); // Corrigido: Limpeza após scanf
    // getchar() removido, substituído por limparBuffer() antes

    printf("Digite o CPF da pessoa: ");
    fgets(cpf, 15, stdin);
    cpf[strcspn(cpf, "\n")] = 0;

    for (int i = 0; i < b->total_livros; i++) {
        if (b->livros[i].id == id) {
            Livro *l = &b->livros[i];

            for (int j = 0; j < l->total_emprestimos; j++) {
                if (strcmp(l->emprestimos[j].cpf, cpf) == 0) {
                    for (int k = j; k < l->total_emprestimos - 1; k++)
                        l->emprestimos[k] = l->emprestimos[k + 1];
                    l->total_emprestimos--;
                    l->qtd_disponivel++;
                    printf("Devolução registrada!\n");
                    return;
                }
            }
            printf("Essa pessoa não tinha este livro!\n");
            return;
        }
    }
    printf("Livro não encontrado!\n");
}

void removerLivro(Biblioteca *b) {
    int id;
    printf("Digite o ID do livro para remover: ");
    scanf("%d", &id);
    limparBuffer(); // Corrigido: Limpeza após scanf

    for (int i = 0; i < b->total_livros; i++) {
        if (b->livros[i].id == id) {
            for (int j = i; j < b->total_livros - 1; j++)
                b->livros[j] = b->livros[j + 1];
            b->total_livros--;
            printf("Livro removido com sucesso!\n");
            return;
        }
    }
    printf("Livro não encontrado!\n");
}

int main() {
    Biblioteca biblioteca = {.total_livros = 0};
    int opcao;

    do {
        printf("\n====== MENU BIBLIOTECA ======\n");
        printf("1 - Cadastrar livro\n");
        printf("2 - Listar livros\n");
        printf("3 - Buscar livro por ID\n");
        printf("4 - Emprestar livro\n");
        printf("5 - Devolver livro\n");
        printf("6 - Remover livro\n");
        printf("7 - Encerrar\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limparBuffer(); // Corrigido: Limpeza após scanf da opção

        switch (opcao) {
            case 1: cadastrarLivro(&biblioteca); break;
            case 2: exibirLivros(&biblioteca); break;
            case 3: buscarLivro(&biblioteca); break;
            case 4: emprestarLivro(&biblioteca); break;
            case 5: devolverLivro(&biblioteca); break;
            case 6: removerLivro(&biblioteca); break;
            case 7: printf("Encerrando...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 7);

    return 0;
}
