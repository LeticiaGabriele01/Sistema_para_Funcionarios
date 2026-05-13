/*
 * ============================================================
 *   SISTEMA DE CONTROLE DE FUNCIONÁRIOS
 *   Disciplina: Laboratório de Programação
 *   Linguagem: C
 * ============================================================
 *
 *  Conceitos utilizados:
 *  - Structs
 *  - Vetores
 *  - Estruturas de decisão (if/else, switch)
 *  - Estruturas de repetição (while, for)
 *  - Manipulação de arquivos (.dat binário)
 *  - Modularização (funções separadas por responsabilidade)
 *  - Cadastro e consulta de informações
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

/* ============================================================
 *  CONSTANTES
 * ============================================================ */
#define MAX_FUNCIONARIOS 100
#define ARQUIVO_DADOS    "funcionarios.dat"
#define TAM_NOME         60
#define TAM_CARGO        40
#define TAM_DEPTO        40
#define TAM_CPF          15

/* ============================================================
 *  STRUCT PRINCIPAL
 * ============================================================ */
typedef struct {
    int    id;
    char   nome[TAM_NOME];
    char   cpf[TAM_CPF];
    char   cargo[TAM_CARGO];
    char   departamento[TAM_DEPTO];
    float  salario;
    int    ativo;   /* 1 = ativo, 0 = excluído (exclusão lógica) */
} Funcionario;

/* ============================================================
 *  VARIÁVEIS GLOBAIS
 * ============================================================ */
Funcionario funcionarios[MAX_FUNCIONARIOS];
int total = 0;          /* Quantidade carregada na memória */
int proximo_id = 1;     /* Próximo ID a ser atribuído      */

/* ============================================================
 *  PROTÓTIPOS
 * ============================================================ */
void   carregar_arquivo(void);
void   salvar_arquivo(void);
void   menu_principal(void);
void   cadastrar(void);
void   listar_todos(void);
void   buscar_por_nome(void);
void   buscar_por_id(void);
void   alterar(void);
void   excluir(void);
void   relatorio_departamento(void);
void   limpar_buffer(void);
void   cabecalho(const char *titulo);
int    encontrar_por_id(int id);
void   exibir_funcionario(const Funcionario *f);
int    validar_cpf_formato(const char *cpf);

/* ============================================================
 *  MAIN
 * ============================================================ */
int main(void) {
    setlocale(LC_ALL, "Portuguese");
    carregar_arquivo();
    menu_principal();
    return 0;
}

/* ============================================================
 *  MANIPULAÇÃO DE ARQUIVOS
 * ============================================================ */

/* Carrega todos os registros do arquivo binário para o vetor */
void carregar_arquivo(void) {
    FILE *fp = fopen(ARQUIVO_DADOS, "rb");
    if (fp == NULL) {
        /* Arquivo ainda não existe — primeira execução */
        total = 0;
        proximo_id = 1;
        return;
    }

    /* Primeiro inteiro gravado é o próximo ID */
    fread(&proximo_id, sizeof(int), 1, fp);

    total = 0;
    while (fread(&funcionarios[total], sizeof(Funcionario), 1, fp) == 1) {
        total++;
        if (total >= MAX_FUNCIONARIOS) break;
    }
    fclose(fp);
}

/* Persiste o vetor inteiro no arquivo binário */
void salvar_arquivo(void) {
    FILE *fp = fopen(ARQUIVO_DADOS, "wb");
    if (fp == NULL) {
        printf("\n  [ERRO] Nao foi possivel abrir o arquivo para gravacao.\n");
        return;
    }
    fwrite(&proximo_id, sizeof(int), 1, fp);
    fwrite(funcionarios, sizeof(Funcionario), total, fp);
    fclose(fp);
}

/* ============================================================
 *  UTILITÁRIOS
 * ============================================================ */

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cabecalho(const char *titulo) {
    printf("\n");
    printf("  ╔══════════════════════════════════════════════════╗\n");
    printf("  ║  %-48s║\n", titulo);
    printf("  ╚══════════════════════════════════════════════════╝\n");
}

/* Retorna índice no vetor para o ID dado, ou -1 se não encontrado */
int encontrar_por_id(int id) {
    int i;
    for (i = 0; i < total; i++) {
        if (funcionarios[i].id == id && funcionarios[i].ativo == 1) {
            return i;
        }
    }
    return -1;
}

/* Exibe um funcionário formatado */
void exibir_funcionario(const Funcionario *f) {
    printf("  ┌──────────────────────────────────────────────────┐\n");
    printf("  │  ID          : %-34d│\n", f->id);
    printf("  │  Nome        : %-34s│\n", f->nome);
    printf("  │  CPF         : %-34s│\n", f->cpf);
    printf("  │  Cargo       : %-34s│\n", f->cargo);
    printf("  │  Departamento: %-34s│\n", f->departamento);
    printf("  │  Salario     : R$ %-31.2f│\n", f->salario);
    printf("  └──────────────────────────────────────────────────┘\n");
}

/* Verificação simples de formato de CPF: "XXX.XXX.XXX-XX" */
int validar_cpf_formato(const char *cpf) {
    if (strlen(cpf) != 14) return 0;
    int i;
    for (i = 0; i < 14; i++) {
        if (i == 3 || i == 7)  { if (cpf[i] != '.') return 0; }
        else if (i == 11)      { if (cpf[i] != '-') return 0; }
        else                   { if (cpf[i] < '0' || cpf[i] > '9') return 0; }
    }
    return 1;
}

/* ============================================================
 *  MENU PRINCIPAL
 * ============================================================ */
void menu_principal(void) {
    int opcao;

    while (1) {
        cabecalho("SISTEMA DE CONTROLE DE FUNCIONARIOS");
        printf("\n");
        printf("    1 - Cadastrar funcionario\n");
        printf("    2 - Listar todos os funcionarios\n");
        printf("    3 - Buscar por nome\n");
        printf("    4 - Buscar por ID\n");
        printf("    5 - Alterar funcionario\n");
        printf("    6 - Excluir funcionario\n");
        printf("    7 - Relatorio por departamento\n");
        printf("    0 - Sair\n");
        printf("\n  Opcao: ");
        scanf("%d", &opcao);
        limpar_buffer();

        switch (opcao) {
            case 1: cadastrar();              break;
            case 2: listar_todos();           break;
            case 3: buscar_por_nome();        break;
            case 4: buscar_por_id();          break;
            case 5: alterar();                break;
            case 6: excluir();                break;
            case 7: relatorio_departamento(); break;
            case 0:
                salvar_arquivo();
                printf("\n  Dados salvos. Ate logo!\n\n");
                return;
            default:
                printf("\n  [AVISO] Opcao invalida. Tente novamente.\n");
        }

        printf("\n  Pressione ENTER para continuar...");
        limpar_buffer();
    }
}

/* ============================================================
 *  1. CADASTRAR
 * ============================================================ */
void cadastrar(void) {
    cabecalho("CADASTRAR FUNCIONARIO");

    if (total >= MAX_FUNCIONARIOS) {
        printf("\n  [AVISO] Capacidade maxima atingida (%d registros).\n", MAX_FUNCIONARIOS);
        return;
    }

    Funcionario f;
    memset(&f, 0, sizeof(Funcionario));

    f.id = proximo_id;
    f.ativo = 1;

    printf("\n  Nome completo : ");
    fgets(f.nome, TAM_NOME, stdin);
    f.nome[strcspn(f.nome, "\n")] = '\0';

    /* Validação de CPF */
    do {
        printf("  CPF (XXX.XXX.XXX-XX): ");
        fgets(f.cpf, TAM_CPF, stdin);
        f.cpf[strcspn(f.cpf, "\n")] = '\0';
        if (!validar_cpf_formato(f.cpf)) {
            printf("  [AVISO] Formato invalido. Use XXX.XXX.XXX-XX\n");
        }
    } while (!validar_cpf_formato(f.cpf));

    printf("  Cargo         : ");
    fgets(f.cargo, TAM_CARGO, stdin);
    f.cargo[strcspn(f.cargo, "\n")] = '\0';

    printf("  Departamento  : ");
    fgets(f.departamento, TAM_DEPTO, stdin);
    f.departamento[strcspn(f.departamento, "\n")] = '\0';

    printf("  Salario (R$)  : ");
    scanf("%f", &f.salario);
    limpar_buffer();

    if (f.salario < 0) {
        printf("\n  [AVISO] Salario nao pode ser negativo. Cadastro cancelado.\n");
        return;
    }

    /* Confirmar */
    printf("\n  Confirmar cadastro? (S/N): ");
    char conf = getchar();
    limpar_buffer();

    if (conf == 'S' || conf == 's') {
        funcionarios[total] = f;
        total++;
        proximo_id++;
        salvar_arquivo();
        printf("\n  [OK] Funcionario cadastrado com ID %d.\n", f.id);
    } else {
        printf("\n  Cadastro cancelado.\n");
    }
}

/* ============================================================
 *  2. LISTAR TODOS
 * ============================================================ */
void listar_todos(void) {
    cabecalho("LISTA DE FUNCIONARIOS");

    int encontrados = 0;
    int i;
    for (i = 0; i < total; i++) {
        if (funcionarios[i].ativo == 1) {
            exibir_funcionario(&funcionarios[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("\n  Nenhum funcionario cadastrado.\n");
    } else {
        printf("\n  Total de funcionarios ativos: %d\n", encontrados);
    }
}

/* ============================================================
 *  3. BUSCAR POR NOME
 * ============================================================ */
void buscar_por_nome(void) {
    cabecalho("BUSCAR POR NOME");

    char termo[TAM_NOME];
    printf("\n  Digite parte do nome: ");
    fgets(termo, TAM_NOME, stdin);
    termo[strcspn(termo, "\n")] = '\0';

    /* Converte termo para minúsculas para busca case-insensitive */
    char termo_lower[TAM_NOME];
    int k;
    for (k = 0; termo[k]; k++) {
        termo_lower[k] = (char)(termo[k] >= 'A' && termo[k] <= 'Z'
                                ? termo[k] + 32 : termo[k]);
    }
    termo_lower[k] = '\0';

    int encontrados = 0;
    int i;
    for (i = 0; i < total; i++) {
        if (funcionarios[i].ativo != 1) continue;

        char nome_lower[TAM_NOME];
        int j;
        for (j = 0; funcionarios[i].nome[j]; j++) {
            nome_lower[j] = (char)(funcionarios[i].nome[j] >= 'A' && funcionarios[i].nome[j] <= 'Z'
                                   ? funcionarios[i].nome[j] + 32 : funcionarios[i].nome[j]);
        }
        nome_lower[j] = '\0';

        if (strstr(nome_lower, termo_lower) != NULL) {
            exibir_funcionario(&funcionarios[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("\n  Nenhum resultado para \"%s\".\n", termo);
    } else {
        printf("\n  %d resultado(s) encontrado(s).\n", encontrados);
    }
}

/* ============================================================
 *  4. BUSCAR POR ID
 * ============================================================ */
void buscar_por_id(void) {
    cabecalho("BUSCAR POR ID");

    int id;
    printf("\n  ID do funcionario: ");
    scanf("%d", &id);
    limpar_buffer();

    int idx = encontrar_por_id(id);
    if (idx == -1) {
        printf("\n  Funcionario com ID %d nao encontrado.\n", id);
    } else {
        exibir_funcionario(&funcionarios[idx]);
    }
}

/* ============================================================
 *  5. ALTERAR
 * ============================================================ */
void alterar(void) {
    cabecalho("ALTERAR FUNCIONARIO");

    int id;
    printf("\n  ID do funcionario a alterar: ");
    scanf("%d", &id);
    limpar_buffer();

    int idx = encontrar_por_id(id);
    if (idx == -1) {
        printf("\n  Funcionario com ID %d nao encontrado.\n", id);
        return;
    }

    printf("\n  Funcionario encontrado:\n");
    exibir_funcionario(&funcionarios[idx]);

    printf("\n  --- Novos dados (ENTER para manter o valor atual) ---\n");

    /* Nome */
    char buf[TAM_NOME];
    printf("  Nome [%s]: ", funcionarios[idx].nome);
    fgets(buf, TAM_NOME, stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf) > 0) strncpy(funcionarios[idx].nome, buf, TAM_NOME - 1);

    /* Cargo */
    printf("  Cargo [%s]: ", funcionarios[idx].cargo);
    fgets(buf, TAM_CARGO, stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf) > 0) strncpy(funcionarios[idx].cargo, buf, TAM_CARGO - 1);

    /* Departamento */
    printf("  Departamento [%s]: ", funcionarios[idx].departamento);
    fgets(buf, TAM_DEPTO, stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf) > 0) strncpy(funcionarios[idx].departamento, buf, TAM_DEPTO - 1);

    /* Salário */
    printf("  Salario [%.2f] (0 = manter): ", funcionarios[idx].salario);
    float novo_sal;
    scanf("%f", &novo_sal);
    limpar_buffer();
    if (novo_sal > 0) funcionarios[idx].salario = novo_sal;

    salvar_arquivo();
    printf("\n  [OK] Dados atualizados com sucesso.\n");
}

/* ============================================================
 *  6. EXCLUIR (exclusão lógica)
 * ============================================================ */
void excluir(void) {
    cabecalho("EXCLUIR FUNCIONARIO");

    int id;
    printf("\n  ID do funcionario a excluir: ");
    scanf("%d", &id);
    limpar_buffer();

    int idx = encontrar_por_id(id);
    if (idx == -1) {
        printf("\n  Funcionario com ID %d nao encontrado.\n", id);
        return;
    }

    printf("\n  Funcionario encontrado:\n");
    exibir_funcionario(&funcionarios[idx]);

    printf("  Confirmar exclusao? (S/N): ");
    char conf = getchar();
    limpar_buffer();

    if (conf == 'S' || conf == 's') {
        funcionarios[idx].ativo = 0;   /* Marca como inativo */
        salvar_arquivo();
        printf("\n  [OK] Funcionario excluido.\n");
    } else {
        printf("\n  Exclusao cancelada.\n");
    }
}

/* ============================================================
 *  7. RELATÓRIO POR DEPARTAMENTO
 *     Usa vetor de strings (matriz) para agrupar departamentos
 * ============================================================ */
void relatorio_departamento(void) {
    cabecalho("RELATORIO POR DEPARTAMENTO");

    /* Coleta departamentos únicos — usa matriz de strings */
    char deptos[MAX_FUNCIONARIOS][TAM_DEPTO];
    int  n_deptos = 0;
    int  i, j;

    for (i = 0; i < total; i++) {
        if (funcionarios[i].ativo != 1) continue;

        int existe = 0;
        for (j = 0; j < n_deptos; j++) {
            if (strcmp(deptos[j], funcionarios[i].departamento) == 0) {
                existe = 1;
                break;
            }
        }
        if (!existe) {
            strncpy(deptos[n_deptos], funcionarios[i].departamento, TAM_DEPTO - 1);
            n_deptos++;
        }
    }

    if (n_deptos == 0) {
        printf("\n  Nenhum funcionario cadastrado.\n");
        return;
    }

    /* Para cada departamento, exibe resumo */
    for (j = 0; j < n_deptos; j++) {
        int    qtd    = 0;
        float  total_sal = 0.0f;
        float  maior  = -1.0f;
        float  menor  = -1.0f;

        printf("\n  ═══════════════════════════════════════════════════\n");
        printf("  Departamento: %s\n", deptos[j]);
        printf("  ───────────────────────────────────────────────────\n");

        for (i = 0; i < total; i++) {
            if (funcionarios[i].ativo != 1) continue;
            if (strcmp(funcionarios[i].departamento, deptos[j]) != 0) continue;

            printf("    [ID %d] %-30s  R$ %.2f\n",
                   funcionarios[i].id,
                   funcionarios[i].nome,
                   funcionarios[i].salario);

            total_sal += funcionarios[i].salario;
            qtd++;

            if (maior < 0 || funcionarios[i].salario > maior) maior = funcionarios[i].salario;
            if (menor < 0 || funcionarios[i].salario < menor) menor = funcionarios[i].salario;
        }

        printf("  ───────────────────────────────────────────────────\n");
        printf("  Funcionarios : %d\n", qtd);
        printf("  Folha total  : R$ %.2f\n", total_sal);
        printf("  Media salarial: R$ %.2f\n", qtd > 0 ? total_sal / qtd : 0.0f);
        printf("  Maior salario: R$ %.2f\n", maior);
        printf("  Menor salario: R$ %.2f\n", menor);
    }
}
