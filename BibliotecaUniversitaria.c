#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define MAX_LIVROS 200
#define MAX_USUARIOS 200
#define MAX_EMPRESTIMOS 500

#define ARQ_LIVROS "livros.txt"
#define ARQ_USUARIOS "usuarios.txt"
#define ARQ_EMPRESTIMOS "emprestimos.txt"

/* ----------------------- ESTRUTURAS ----------------------- */
typedef struct 
{   int dia, mes, ano; 
} Data;

typedef struct {
    int codigo;
    char titulo[100];
    char autor[80];
    int ano;
    int exemplares;
} Livro;

typedef struct {
    int matricula;
    char nome[100];
    char curso[50];
} Usuario;

typedef struct {
    int codigo;
    int matricula;
    int livro;
    Data retirada;
    Data devolucaoPrevista;
    int ativo;
} Emprestimo;

/* ---------------- ARMAZENAMENTO ------------------- */

Livro livros[MAX_LIVROS];
Usuario usuarios[MAX_USUARIOS];
Emprestimo emprestimos[MAX_EMPRESTIMOS];

int nLivros = 0;
int nUsuarios = 0;
int nEmprestimos = 0;

/* ---------------- FUNCOES DE DATA ---------------- */

Data hoje() {
    time_t t = time(NULL);
    struct tm *d = localtime(&t);
    Data x;
    x.dia = d->tm_mday;
    x.mes = d->tm_mon + 1;
    x.ano = d->tm_year + 1900;
    return x;
}

Data add7(Data d) {
    struct tm tmv;
    tmv.tm_mday = d.dia + 7;
    tmv.tm_mon = d.mes - 1;
    tmv.tm_year = d.ano - 1900;
    tmv.tm_hour = 12;
    tmv.tm_min = 0;
    tmv.tm_sec = 0;
    mktime(&tmv);
    Data r = { tmv.tm_mday, tmv.tm_mon + 1, tmv.tm_year + 1900 };
    return r;
}

/* ---------------- ARQUIVOS ---------------- */

void salvarLivros() {
    FILE *f = fopen(ARQ_LIVROS, "w");
    for (int i = 0; i < nLivros; i++)
        fprintf(f, "%d|%s|%s|%d|%d\n", livros[i].codigo, livros[i].titulo,
                livros[i].autor, livros[i].ano, livros[i].exemplares);
    fclose(f);
}

void salvarUsuarios() {
    FILE *f = fopen(ARQ_USUARIOS, "w");
    for (int i = 0; i < nUsuarios; i++)
        fprintf(f, "%d|%s|%s\n", usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso);
    fclose(f);
}

void salvarEmprestimos() {
    FILE *f = fopen(ARQ_EMPRESTIMOS, "w");
    for (int i = 0; i < nEmprestimos; i++)
        fprintf(f, "%d|%d|%d|%d/%d/%d|%d/%d/%d|%d\n",
                emprestimos[i].codigo,
                emprestimos[i].matricula,
                emprestimos[i].livro,
                emprestimos[i].retirada.dia, emprestimos[i].retirada.mes, emprestimos[i].retirada.ano,
                emprestimos[i].devolucaoPrevista.dia, emprestimos[i].devolucaoPrevista.mes, emprestimos[i].devolucaoPrevista.ano,
                emprestimos[i].ativo);
    fclose(f);
}

void pesquisarCodigoLivro() {
    int cod = lerInt("Digite o codigo do Livro:");
    int i = buscaLivro(cod);

    if (i < 0) {
        printf("Livro não encontrado!\n");
        return;
    }

    printf("\n--- Livro encontrado ---\n");
    printf("Código: %d\nTítulo: %s\nAutor: %s\nAno: %d\nExemplares: %d\n",
           livros[i].codigo, livros[i].titulo, livros[i].autor,
           livros[i].ano, livros[i].exemplares);
}

void pesquisarTituloAutor() {
    char termo[100];
    lerStr("Digite parte do título ou autor: ", termo, 100);

    printf("\n--- Resultados ---\n");
    int achou = 0;

    for (int i = 0; i < nLivros; i++) {
        if (strstr(livros[i].titulo, termo) || strstr(livros[i].autor, termo)) {
            achou = 1;
            printf("\nCódigo: %d\nTítulo: %s\nAutor: %s\nAno: %d\nExemplares: %d\n",
                   livros[i].codigo, livros[i].titulo, livros[i].autor,
                   livros[i].ano, livros[i].exemplares);
        }
    }
}

void pesquisarMatricula() {
    int mat = lerInt("Digite a matrícula: ");
    int i = buscaUsuario(mat);

    if (i < 0) {
        printf("Pessoa não encontrada!\n");
        return;
    }

    printf("\n--- Pessoa encontrada ---\n");
    printf("Matrícula: %d\nNome: %s\nCurso: %s\n",
           usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso);
}

void pesquisarNome() {
    char termo[100];
    lerStr("Digite parte do nome: ", termo, 100);

    printf("\n--- Resultados ---\n");
    int achou = 0;

    for (int i = 0; i < nUsuarios; i++) {
        if (strstr(usuarios[i].nome, termo)) {
            achou = 1;
            printf("\nMatrícula: %d\nNome: %s\nCurso: %s\n",
                   usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso);
        }
    }

    if (!achou)
        printf("Nenhuma pessoa encontrada.\n");
}

void buscaAvancada() {
    int cod = lerInt("Codigo do livro: ");
    int idxLivro = buscaLivro(cod);

    if (idxLivro < 0) {
        printf("Livro nao encontrado!\n");
        return;
    }

    printf("\n===== Informacoes do Livro =====\n");
    printf("Codigo: %d\nTitulo: %s\nAutor: %s\nAno: %d\nExemplares disponiveis: %d\n",
           livros[idxLivro].codigo, livros[idxLivro].titulo, livros[idxLivro].autor,
           livros[idxLivro].ano, livros[idxLivro].exemplares);

    printf("\n===== Historico de Emprestimos =====\n");

    int achou = 0;

    for (int j = 0; j < nEmprestimos; j++) {
        if (emprestimos[j].livro != cod) continue;
        achou = 1;

        int iu = buscaUsuario(emprestimos[j].matricula);
        printf("\nEmprestimo %d\n", emprestimos[j].codigo);

        if (iu >= 0) {
            printf("Pessoa: %s (Mat %d)\n", usuarios[iu].nome, usuarios[iu].matricula);
        } else {
            printf("Pessoa: (matricula %d) - nao encontrada no cadastro\n", emprestimos[j].matricula);
        }

        printf("Retirada: %d/%d/%d\n",
               emprestimos[j].retirada.dia,
               emprestimos[j].retirada.mes,
               emprestimos[j].retirada.ano);

        printf("Prevista: %d/%d/%d\n",
               emprestimos[j].devolucaoPrevista.dia,
               emprestimos[j].devolucaoPrevista.mes,
               emprestimos[j].devolucaoPrevista.ano);

        if (emprestimos[j].ativo) {
            int atraso = diasAtraso(hoje(), emprestimos[j].devolucaoPrevista);
            if (atraso > 0) {
                printf("Status: EM ATRASO (%d dias)\n", atraso);
            } else {
                printf("Status: Em andamento (no prazo)\n");
            }
        } else {
            printf("Status: Finalizado\n");
        }
    }

    if (!achou) {
        printf("Nenhum emprestimo encontrado para este livro.\n");
    }
}

void carregarLivros() {
    FILE *f = fopen(ARQ_LIVROS, "r");
    if (!f) return;
    Livro L;
    while (fscanf(f, "%d|%99[^|]|%79[^|]|%d|%d\n", &L.codigo, L.titulo, L.autor, &L.ano, &L.exemplares) == 5)		
    {		                
		livros[nLivros++] = L;
    }
    fclose(f);
}

void carregarUsuarios() {
    FILE *f = fopen(ARQ_USUARIOS, "r");
    if (!f) return;
    Usuario U;
    while (fscanf(f, "%d|%99[^|]|%49[^\n]\n", &U.matricula, U.nome, U.curso) == 3)
	{
		usuarios[nUsuarios++] = U;
    }
    fclose(f);
}

void carregarEmprestimos() {
    FILE *f = fopen(ARQ_EMPRESTIMOS, "r");
    if (!f) return; 
        Emprestimo E;
        char r1[12], r2[12];
        while (fscanf(f, "%d|%d|%d|%11[^|]|%11[^|]|%d\n", &E.codigo, &E.matricula, &E.livro, r1, r2, &E.ativo) == 6)
        {
            sscanf(r1, "%d/%d/%d", &E.retirada.dia, &E.retirada.mes, &E.retirada.ano);
            sscanf(r2, "%d/%d/%d", &E.devolucaoPrevista.dia, &E.devolucaoPrevista.mes, &E.devolucaoPrevista.ano);
            emprestimos[nEmprestimos++] = E;
        }
    
    fclose(f);
}

/* --------------- FUNCOES AUXILIARES --------------- */

int lerInt(char *msg) {
    char t[50];
    int x;
    printf("%s", msg);
    fgets(t, 50, stdin);
    sscanf(t, "%d", &x);
    return x;
}

void lerStr(char *msg, char *buf, int tam) {
    printf("%s", msg);
    fgets(buf, tam, stdin);
    buf[strcspn(buf, "\n")] = 0;
}

int buscaLivro(int cod) {
    for (int i = 0; i < nLivros; i++)
        if (livros[i].codigo == cod) return i;
    return -1;
}

int buscaUsuario(int mat) {
    for (int i = 0; i < nUsuarios; i++)
        if (usuarios[i].matricula == mat) return i;
    return -1;
}

/* --------------- AREA DE LIVROS --------------- */

void cadastrarLivro() {
    Livro L;
    L.codigo = lerInt("Codigo: ");
    lerStr("Titulo: ", L.titulo, 100);
    lerStr("Autor: ", L.autor, 80);
    L.ano = lerInt("Ano: ");
    L.exemplares = lerInt("Exemplares: ");
    livros[nLivros++] = L;
    salvarLivros();
    printf("Livro registrado!\n");
}

void listarLivros() {
    printf("\n-- Lista de Livros --\n");
    for (int i = 0; i < nLivros; i++)
        printf("Cod %d - %s (%d) [%d]\n",
               livros[i].codigo, livros[i].titulo, livros[i].ano, livros[i].exemplares);
}

/* ----------- AREA DE PESSOAS ----------- */

void cadastrarUsuario() {
    Usuario U;
    U.matricula = lerInt("Matricula: ");
    lerStr("Nome: ", U.nome, 100);
    lerStr("Curso: ", U.curso, 50);
    usuarios[nUsuarios++] = U;
    salvarUsuarios();
    printf("Pessoa cadastrada!\n");
}

void listarUsuarios() {
    printf("\n-- Lista de Pessoas --\n");
    for (int i = 0; i < nUsuarios; i++)
        printf("%d - %s (%s)\n", usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso);
}

/* ----------- MOVIMENTACOES (Emprestimo/Devolucao) ----------- */

void emprestar() {
    Emprestimo E;

    E.codigo = lerInt("Codigo do emprestimo: ");
    E.matricula = lerInt("Matricula: ");
    int iu = buscaUsuario(E.matricula);
    if (iu < 0) { printf("Pessoa nao encontrada!\n"); return; }

    E.livro = lerInt("Codigo do livro: ");
    int il = buscaLivro(E.livro);
    if (il < 0) { printf("Livro nao encontrado!\n"); return; }

    if (livros[il].exemplares <= 0) { printf("Sem exemplares!\n"); return; }

    E.retirada = hoje();
    E.devolucaoPrevista = add7(E.retirada);
    E.ativo = 1;

    livros[il].exemplares--;
    emprestimos[nEmprestimos++] = E;

    salvarLivros();
    salvarEmprestimos();

    printf("Emprestimo realizado!\n");
}

void devolver() {
    int cod = lerInt("Codigo do emprestimo: ");
    for (int i = 0; i < nEmprestimos; i++) {
        if (emprestimos[i].codigo == cod && emprestimos[i].ativo) {
            emprestimos[i].ativo = 0;

            int il = buscaLivro(emprestimos[i].livro);
            if (il >= 0) livros[il].exemplares++;

            salvarLivros();
            salvarEmprestimos();

            printf("Devolucao realizada!\n");
            return;
        }
    }
    printf("Emprestimo nao encontrado!\n");
}

/* ---------------------- MENUS ---------------------- */

void menuLivros() {
    int op;
    do {
        printf("\n---- Area de Livros ----\n");
        printf("1 - Cadastrar Livro\n");
        printf("2 - Listar livros\n");
        printf("3 - Pesquisar por codigo\n");
        printf("4 - Pesquisar por titulo/autor\n");
        printf("0 - Voltar\n");
        op = lerInt("Opcao:");
        if (op == 1) cadastrarLivro();
        if (op == 2) listarLivros();
        if (op == 3) pesquisarCodigoLivro();
        if (op == 4) pesquisarTituloAutor();  
    } while (op != 0);
}

void menuUsuarios() {
    int op;
    do {
        printf("\n---- Area de Pessoas ----\n");
        printf("1 - Cadastrar usuario\n");
        printf("2 - Listar usuarios\n");
        printf("3 - Pesquisar por matricula\n");
        printf("4 - Pesquisar por nome\n");
        printf("0 - Voltar\n");
        op = lerInt("Opcao: ");
        if (op == 1) cadastrarUsuario();
        if (op == 2) listarUsuarios();
        if (op == 3) pesquisarMatricula();
        if (op == 4) pesquisarNome();
    } while (op != 0);
}

void menuEmprestimos() {
    int op;
    do {
        printf("\n---- Movimentacoes ----\n");
        printf("1 - Emprestar\n");
        printf("2 - Devolver\n");
        printf("0 - Voltar\n");
        op = lerInt("Opcao: ");
        if (op == 1) emprestar();
        if (op == 2) devolver();
    } while (op != 0);
}

void menuRelatorios() {
    int op;
    do {
        printf("\n---- Relatorios ----\n");
        printf("1 - Livros mais emprestados\n");
        printf("2 - Pessoas com atraso\n");
        printf("3 - Emprestimos ativos\n");
        printf("4 - Busca Avancada\n");
        printf("0 - Voltar\n");
        op = lerInt("Opcao: ");

        if (op == 1) relatorioLivrosMaisEmprestados();
        if (op == 2) relatorioAtrasados();
        if (op == 3) relatorioEmprestimosAtivos();
        if (op == 4) buscaAvancada();

    } while (op != 0); 
}


/* ---------------------- RELATORIOS ---------------------- */

int diasAtraso(Data hoje, Data prevista) {
    struct tm a, b;
    a.tm_mday = prevista.dia;
    a.tm_mon  = prevista.mes - 1;
    a.tm_year = prevista.ano - 1900;
    a.tm_hour = 12; a.tm_min = 0; a.tm_sec = 0;

    b.tm_mday = hoje.dia;
    b.tm_mon  = hoje.mes - 1;
    b.tm_year = hoje.ano - 1900;
    b.tm_hour = 12; b.tm_min = 0; b.tm_sec = 0;

    time_t ta = mktime(&a);
    time_t tb = mktime(&b);

    int dif = (tb - ta) / (60*60*24);
    return dif;
}

void relatorioLivrosMaisEmprestados() {
    printf("\n---- Relatorio: Livros mais emprestados ----\n");

    int cont[MAX_LIVROS] = {0};

    for (int i = 0; i < nEmprestimos; i++) {
        int idx = buscaLivro(emprestimos[i].livro);
        if (idx >= 0)
            cont[idx]++;
    }

    for (int i = 0; i < nLivros; i++) {
        printf("Livro %d - %s : %d emprestimos\n",
            livros[i].codigo, livros[i].titulo, cont[i]);
    }
}

void relatorioAtrasados() {
    printf("\n---- Relatorio: Devolucoes atrasadas ----\n");

    Data d = hoje();
    int achou = 0;

    for (int i = 0; i < nEmprestimos; i++) {
        if (emprestimos[i].ativo) {
            int atraso = diasAtraso(d, emprestimos[i].devolucaoPrevista);
            if (atraso > 0) {
                achou = 1;

                int iu = buscaUsuario(emprestimos[i].matricula);
                int il = buscaLivro(emprestimos[i].livro);

                printf("\nPessoa: %s  (Mat %d)\n",
                    usuarios[iu].nome, usuarios[iu].matricula);

                printf("Livro: %s  (Cod %d)\n",
                    livros[il].titulo, livros[il].codigo);

                printf("Dias de atraso: %d\n", atraso);
            }
        }
    }

    if (!achou)
        printf("Nenhuma devolucao atrasada.\n");
}

void relatorioEmprestimosAtivos() {
    printf("\n---- Relatorio: Emprestimos Ativos ----\n");

    for (int i = 0; i < nEmprestimos; i++) {
        if (emprestimos[i].ativo) {
            printf("\nEmprestimo %d\n", emprestimos[i].codigo);
            printf("Matricula: %d\n", emprestimos[i].matricula);
            printf("Livro: %d\n", emprestimos[i].livro);
            printf("Prevista: %d/%d/%d\n",
                emprestimos[i].devolucaoPrevista.dia,
                emprestimos[i].devolucaoPrevista.mes,
                emprestimos[i].devolucaoPrevista.ano);
        }
    }
}


/* ---------------- MAIN ---------------- */


int main() {
    carregarLivros();
    carregarUsuarios();
    carregarEmprestimos();

    int op;
    do {
        printf("\n====== Sistema da Biblioteca Universitaria ======\n");
        printf("1 - Area de Livros\n");
        printf("2 - Area de Usuarios\n");
        printf("3 - Emprestimos\n");
        printf("4 - Relatorios\n");
        printf("5 - Busca avancada\n");
        printf("0 - Sair\n");
        op = lerInt("Opcao: ");
        
        if (op == 1) menuLivros();
        if (op == 2) menuUsuarios();
        if (op == 3) menuEmprestimos();
        if (op == 4) menuRelatorios();
        if (op == 5) buscaAvancada();
    } while (op != 0);

    printf("Saindo...\n");
    return 0;
}
