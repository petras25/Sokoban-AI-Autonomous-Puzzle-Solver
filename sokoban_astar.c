#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 9
#define MAX_CAIXAS 3
#define PAREDE 1
#define SEM_CAIXA -1
#define ALVO 4
#define INF 1000000
#define MAX_VISITADOS 500000

typedef struct estado {
    int jogador;
    int caixas[MAX_CAIXAS];
    int qtd_caixas;
} Estado;

typedef struct no{
    Estado estado;
    struct no *pai;
    struct no *prox;
    int g;
    int f;
} No;

typedef struct fila{
    No *inicio;
    No *fim;
} Fila;

// chaves dos estados ja fechados, sempre em ordem crescente
int visitados[MAX_VISITADOS];
int qtd_visitados = 0;

int tem_prioridade(No *a, No *b){
    if(a->f < b->f){
        return 1;
    }
    else if(a->f == b->f && a->g > b->g){
        return 1;
    }
    return 0;
}

void fila_iniciar(Fila *f){
    f->inicio = NULL;
    f->fim = NULL;
}

int fila_vazia(Fila *f){
    if (f->inicio == NULL){
        return 1;
    }
    return 0;
}

void fila_inserir(Fila *f, No *novo){
    if (fila_vazia(f) == 1){
        f->inicio = novo;
        f->fim = novo;
    } else if(tem_prioridade(novo, f->inicio) == 1){
        novo->prox = f->inicio;
        f->inicio = novo;
    } else if (tem_prioridade(novo, f->fim) == 0){
        f->fim->prox = novo;
        f->fim = novo;
    } else {
        No *atual = f->inicio;
        while(tem_prioridade(novo, atual->prox) == 0){
            atual = atual->prox;
        }
        novo->prox = atual->prox;
        atual->prox = novo;
    }
}

No *fila_remover(Fila *f){
    No *removido = f->inicio;
    if (fila_vazia(f) == 1){
        printf("Fila vazia, nao ha elementos para remover\n");
        return NULL;
    }
    if (f->inicio == f->fim){
        f->inicio = NULL;
        f->fim = NULL;
    } else {
        f->inicio = removido->prox;
    }
    removido->prox = NULL;
    return removido;
}

No *criar_no(Estado e, No *pai, int custo_passo){
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL){
        printf("Sem memoria para o malloc\n");
        exit(1);
    }
    novo->estado = e;
    novo->pai = pai;
    novo->prox = NULL;
    if (pai != NULL){
        novo->g = pai->g + custo_passo;
    }
    else {
        novo->g = custo_passo;
    }
    novo->f = novo->g;

    return novo;
}

void ordenar_caixas(Estado *e){
    int i, j, temp;
    for (i = 0; i < e->qtd_caixas - 1; i++){
        for (j = 0; j < e->qtd_caixas - i - 1; j++){
            if (e->caixas[j] > e->caixas[j+1]){
                temp = e->caixas[j];
                e->caixas[j] = e->caixas[j+1];
                e->caixas[j+1] = temp;
            }
        }
    }
}

void criar_mapa(int mapa[N][N], int nivel){
    int j, i;

    for(i=0; i<N; i++){
        for(j=0; j<N; j++){
            mapa[i][j] = 0;
        }
    }

    if (nivel == 1){
        for(i=0; i<N; i++){
            for(j=0; j<N; j++){
                if((i==0)&&(j>=2)&&(j<8)){
                    mapa[i][j] = PAREDE;
                }
                if((i==1)&&(j<=2)){
                    mapa[i][j] = PAREDE;
                }
                if((i>=2)&&(i<=8)&&(j==0)){
                    mapa[i][j] = PAREDE;
                }
                if((i==8)&&(j<=8)){
                    mapa[i][j] = PAREDE;
                }
                if((i>=4)&&(i<=8)&&(j==8)){
                    mapa[i][j] = PAREDE;
                }
                if((i>=1)&&(i<=4)&&(j==7)){
                    mapa[i][j] = PAREDE;
                }
                if((i==3)&&(j<=2)){
                    mapa[i][j] = PAREDE;
                }
                if((i>=4)&&(i<=5)&&(j==2)){
                    mapa[i][j] = PAREDE;
                }
                if((i==4)&&(j==3)){
                    mapa[i][j] = PAREDE;
                }
            }
        }

        // Jogador
        mapa[4][4] = 2;

        // Caixas
        mapa[3][4] = 3;
        mapa[5][5] = 3;

        // Alvos
        mapa[2][1] = 4;
        mapa[6][2] = 4;
    }

    else if(nivel == 2){
        for(i=0; i<N; i++){
            for(j=0; j<N; j++){
                if(i==0 || i==8 || j==0 || j==8){
                    mapa[i][j] = PAREDE;
                }
            }
        }

        // Paredes internas
        mapa[2][2] = PAREDE;
        mapa[2][3] = PAREDE;
        mapa[2][4] = PAREDE;

        mapa[4][4] = PAREDE;
        mapa[5][4] = PAREDE;

        mapa[6][2] = PAREDE;
        mapa[6][3] = PAREDE;

        // Jogador
        mapa[7][1] = 2;

        // Caixas
        mapa[3][2] = 3;
        mapa[3][5] = 3;

        // Alvos
        mapa[1][2] = 4;
        mapa[1][5] = 4;
    }

    else if(nivel == 3){
        for(i=0; i<N; i++){
            for(j=0; j<N; j++){
                if(i==0 || i==8 || j==0 || j==8){
                    mapa[i][j] = PAREDE;
                }
            }
        }

        // Paredes internas
        mapa[2][3] = PAREDE;
        mapa[3][3] = PAREDE;
        mapa[4][3] = PAREDE;

        mapa[4][5] = PAREDE;
        mapa[5][5] = PAREDE;

        mapa[6][2] = PAREDE;
        mapa[6][3] = PAREDE;

        // Jogador
        mapa[7][7] = 2;

        // Caixas
        mapa[3][6] = 3;
        mapa[5][6] = 3;

        // Alvos
        mapa[1][6] = 4;
        mapa[6][6] = 4;
    }

    else if(nivel == 4){
        for(i=0; i<N; i++){
            for(j=0; j<N; j++){
                if(i==0 || i==8 || j==0 || j==8){
                    mapa[i][j] = PAREDE;
                }
            }
        }

        // Paredes internas
        mapa[2][2] = PAREDE;
        mapa[2][3] = PAREDE;

        mapa[3][5] = PAREDE;
        mapa[4][5] = PAREDE;

        mapa[5][2] = PAREDE;
        mapa[5][3] = PAREDE;

        // Jogador
        mapa[7][1] = 2;

        // Caixas
        mapa[2][5] = 3;
        mapa[6][6] = 3;

        // Alvos
        mapa[1][5] = 4;
        mapa[7][6] = 4;
    }

    else{
        for(i=0; i<N; i++){
            for(j=0; j<N; j++){
                // paredes que circulam o mapa
                if(i==0 || i==8 || j==0 || j==8){
                    mapa[i][j] = PAREDE;
                }
            }
        }

        // Paredes internas
        mapa[2][2] = PAREDE;
        mapa[2][3] = PAREDE;

        mapa[3][5] = PAREDE;
        mapa[4][5] = PAREDE;
        mapa[6][5] = PAREDE;

        mapa[4][2] = PAREDE;

        mapa[5][2] = PAREDE;
        mapa[5][3] = PAREDE;

        // Jogador
        mapa[7][1] = 2;

        // Caixas
        mapa[3][3] = 3;
        mapa[4][4] = 3;
        mapa[5][6] = 3;

        // Alvos
        mapa[1][1] = 4;
        mapa[1][7] = 4;
        mapa[7][7] = 4;
    }
}

Estado ler_estado_inicial(int mapa[N][N]){
    Estado e;
    int i, j;

    e.qtd_caixas = 0;

    for(i=0; i<N; i++){
        for(j=0; j<N; j++){
            if (mapa[i][j] == 2){
                mapa[i][j] = 0;
                e.jogador = i * N + j;
            }
            if (mapa[i][j] == 3){
                mapa[i][j] = 0;
                e.caixas[e.qtd_caixas] = i * N + j;
                e.qtd_caixas++;
            }
        }
    }

    return e;
}

int eh_parede(int mapa[N][N], int destino){
    int linha, coluna;
    linha = destino / N;
    coluna = destino % N;
    if (mapa[linha][coluna] == PAREDE){
        return PAREDE;
    }
    return 0;
}

int achar_caixa(Estado e, int posicao){
    int k;
    for(k = 0; k < e.qtd_caixas; k++){
        if(posicao == e.caixas[k]){
            return k;
        }
    }
    return SEM_CAIXA;
}

int tentar_mover(Estado atual, int mapa[N][N], int d, Estado *novo){
    int destino, k;

    *novo = atual;
    destino = atual.jogador + d;

    if (eh_parede(mapa, destino) == PAREDE){
        return 0;
    }

    k = achar_caixa(atual, destino);
    if (k != SEM_CAIXA){
        int atras = destino + d;
        if(eh_parede(mapa, atras) == PAREDE || achar_caixa(atual, atras) != SEM_CAIXA){
            return 0;
        }
        novo->caixas[k] = atras;
        ordenar_caixas(novo);
    }
    novo->jogador = destino;
    return 1;
}

int gerar_sucessores(Estado atual, int mapa[N][N], Estado filhos[4]){
    int desloc[4] = {-N, N, -1, 1};
    int qtd = 0, i;

    for(i = 0; i < 4; i++){
        if(tentar_mover(atual, mapa, desloc[i], &filhos[qtd]) == 1){
            qtd++;
        }
    }
    return qtd;
}

int eh_objetivo(Estado e, int mapa[N][N]){
    for(int i = 0; i < e.qtd_caixas; i++){
        int posicao = e.caixas[i];
        int linha = posicao / N;
        int coluna = posicao % N;
        if (mapa[linha][coluna] != ALVO){
            return 0;
        }
    }
    return 1;
}

//função para achar as posição dos alvos//
int achar_alvos(int mapa[N][N], int alvos[]){
    int qtd = 0;
    int i, j;

    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            if (mapa[i][j] == ALVO){
                alvos[qtd] = i * N + j;
                qtd++;
            }
        }
    }
    return qtd;
}

//calula a distancia entre as caixas e os alvos //
int distancia(int pos1, int pos2){
    int linha1 = pos1 / N;
    int coluna1 = pos1 % N;
    int linha2 = pos2 / N;
    int coluna2 = pos2 % N;

    int dif_linha = abs(linha1 - linha2);
    int dif_coluna = abs(coluna1 - coluna2);

    return dif_linha + dif_coluna;
}

//calcula a heuristica//
int heuristica(Estado e, int alvos[], int qtd_alvos){
    int total = 0;
    int k, a;

    for(k = 0; k < e.qtd_caixas; k++){
        int menor = 1000;

        for(a = 0; a < qtd_alvos; a++){
            int d = distancia(e.caixas[k], alvos[a]);
            if(d < menor){
                menor = d;
            }
        }
        total = total + menor;
    }

    return total;
}

int parede_segura(int mapa[N][N], int pos){
    // 1 se pos estiver fora do mapa ou for parede
    if (pos < 0 || pos >= N * N) {
        return 1; // Fora do mapa
    }
    if (mapa[pos / N][pos % N] == PAREDE) {
        return 1; // É uma parede
    }

    return 0;
}

int eh_deadlock(Estado e, int mapa[N][N]){
    // 1 se alguma caixa fora de um alvo estiver presa em um canto
    for (int i = 0; i < e.qtd_caixas; i++){
        int pos = e.caixas[i];
        int linha = pos / N;
        int coluna = pos % N;
        if (mapa[linha][coluna] != ALVO){
            // Verifica se a caixa está em um canto
            if ((parede_segura(mapa, pos - 1) && parede_segura(mapa, pos - N)) || // Canto superior esquerdo
                (parede_segura(mapa, pos + 1) && parede_segura(mapa, pos - N)) || // Canto superior direito
                (parede_segura(mapa, pos - 1) && parede_segura(mapa, pos + N)) || // Canto inferior esquerdo
                (parede_segura(mapa, pos + 1) && parede_segura(mapa, pos + N))) { // Canto inferior direito
                return 1; // Deadlock encontrado
            }
        }
    }
    return 0;
}

//transforma o estado em um numero unico
int chave_estado(Estado e){
    int k = e.jogador;
    for (int i = 0; i < e.qtd_caixas; i++){
        k = k * (N * N) + e.caixas[i];
    }
    return k;
}

// busca binaria: posicao onde a chave esta (ou onde entraria)
int buscar(int k){
    int ini = 0, fim = qtd_visitados;
    while(ini < fim){
        int meio = (ini + fim) / 2;
        if(visitados[meio] < k){
            ini = meio + 1;
        } else {
            fim = meio;
        }
    }
    return ini;
}

int ja_visitado(Estado e){
    int k = chave_estado(e);
    int pos = buscar(k);
    return pos < qtd_visitados && visitados[pos] == k;
}

void marca_visitado(Estado e){
    int k = chave_estado(e);
    int pos = buscar(k);
    if(qtd_visitados == MAX_VISITADOS){
        printf("Vetor de visitados cheio, aumente MAX_VISITADOS\n");
        exit(1);
    }
    // abre espaco deslocando para a direita tudo que e maior que k
    for(int i = qtd_visitados; i > pos; i--){
        visitados[i] = visitados[i - 1];
    }
    visitados[pos] = k;
    qtd_visitados++;
}

void imprimir_mapa(int mapa[N][N]){
    int i, j;

    printf("   ");
    for(j = 0; j < N; j++){
        printf("%2d ", j);
    }
    printf("\n");

    for(i = 0; i < N; i++){
        printf("%2d ", i);
        for(j = 0; j < N; j++){
            if(mapa[i][j] == PAREDE){
                printf(" ##");
            } else if(mapa[i][j] == 2){
                printf(" @ ");
            } else if(mapa[i][j] == 3){
                printf(" $ ");
            } else if(mapa[i][j] == ALVO){
                printf(" . ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

// imprime o tabuleiro com o jogador (2) e as caixas (3) por cima do mapa
void imprimir_estado(Estado e, int mapa[N][N]){
    int copia[N][N];
    int i, j;

    // copia o mapa para nao alterar o original (que fica so com 0, 1 e 4)
    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            copia[i][j] = mapa[i][j];
        }
    }

    // coloca as caixas (3) e o jogador (2) na copia
    for(i = 0; i < e.qtd_caixas; i++){
        copia[e.caixas[i] / N][e.caixas[i] % N] = 3;
    }
    copia[e.jogador / N][e.jogador % N] = 2;

   imprimir_mapa(copia);
}

void resolver_astar(Estado inicial, int mapa[N][N]){
    Fila fila;
    No *fechados = NULL;
    No *raiz, *atual, *novo, *solucao = NULL;
    Estado filhos[4];
    int alvos[MAX_CAIXAS];
    int qtd_alvos, qtd_filhos, i;
    int expandidos = 0, gerados = 0;
    clock_t inicio_tempo = clock();

    // zera o vetor de visitados (permite chamar a funcao mais de uma vez)
    qtd_visitados = 0;

    // as caixas precisam estar sempre em ordem para comparar estados
    ordenar_caixas(&inicial);

    // acha os alvos uma vez so, e reaproveita na heuristica
    qtd_alvos = achar_alvos(mapa, alvos);

    // inicia a fila, cria a raiz com f = g + h e insere
    fila_iniciar(&fila);
    raiz = criar_no(inicial, NULL, 0);
    raiz->f = raiz->g + heuristica(inicial, alvos, qtd_alvos);
    fila_inserir(&fila, raiz);
    gerados++;

    // laco: remove o de menor f da fila
    while(fila_vazia(&fila) == 0){
        atual = fila_remover(&fila);

        // se esse estado ja foi expandido antes, descarta
        if(ja_visitado(atual->estado) == 1){
            free(atual);
            continue;
        }

        // fecha o no (coloca no inicio da lista de fechados)
        atual->prox = fechados;
        fechados = atual;
        marca_visitado(atual->estado);
        expandidos++;

        // testa se chegou no objetivo
        if(eh_objetivo(atual->estado, mapa) == 1){
            solucao = atual;
            break;
        }

        // gera os filhos
        qtd_filhos = gerar_sucessores(atual->estado, mapa, filhos);
        for(i = 0; i < qtd_filhos; i++){
            // pula estados sem solucao e estados ja fechados
            if(eh_deadlock(filhos[i], mapa) == 1){
                continue;
            }
            if(ja_visitado(filhos[i]) == 1){
                continue;
            }
            novo = criar_no(filhos[i], atual, 1);
            novo->f = novo->g + heuristica(filhos[i], alvos, qtd_alvos);
            fila_inserir(&fila, novo);
            gerados++;
        }
    }

    double tempo_ms = (double)(clock() - inicio_tempo) * 1000.0 / CLOCKS_PER_SEC;

    if(solucao == NULL){
        printf("\nNao existe solucao para este mapa\n");
    } else {
        int passos = solucao->g;

        printf("\nSolucao encontrada!\n");
        printf("Passos: %d\n", passos);
        printf("Custo: %d\n", solucao->g);
        printf("Nos expandidos: %d\n", expandidos);
        printf("Nos gerados: %d\n", gerados);
        printf("Tempo: %.2f ms\n", tempo_ms);

        // reconstroi o caminho seguindo o pai, do objetivo ate o inicio
        // (guarda de tras para frente para ficar na ordem certa)
        No **caminho = (No**) malloc((passos + 1) * sizeof(No*));
        if (caminho == NULL){
            printf("Sem memoria para o malloc\n");
            exit(1);
        }
        No *p = solucao;
        for(i = passos; i >= 0; i--){
            caminho[i] = p;
            p = p->pai;
        }

        // imprime cada passo com o tabuleiro
        for(i = 0; i <= passos; i++){
            if(i == 0){
                printf("\nEstado inicial:\n");
            } else {
                int d = caminho[i]->estado.jogador - caminho[i-1]->estado.jogador;
                printf("\nPasso %d: ", i);
                if(d == -N){
                    printf("cima\n");
                } else if(d == N){
                    printf("baixo\n");
                } else if(d == -1){
                    printf("esquerda\n");
                } else {
                    printf("direita\n");
                }
            }
            imprimir_estado(caminho[i]->estado, mapa);
        }

        free(caminho);
    }

    // libera os fechados e o que sobrou na fila
    while(fechados != NULL){
        No *proximo = fechados->prox;
        free(fechados);
        fechados = proximo;
    }
    while(fila_vazia(&fila) == 0){
        free(fila_remover(&fila));
    }
}

int main(){

    // Codigos: 0 = chao | 1 = parede | 2 = jogador | 3 = caixa | 4 = alvo

    int tabuleiro[N][N];
    int escolha;
    Estado e;

    printf("===== MENU DE MAPAS =====\n");
    for(int m = 1; m <= 5; m++){
        printf("%d - Mapa %d\n", m, m);
    }

    printf("Escolha um mapa: ");
    scanf("%d", &escolha);

    if(escolha < 1 || escolha > 5){
        printf("Opcao invalida!\n");
        return 0;
    }

    printf("\nMapa %d\n", escolha);
    criar_mapa(tabuleiro, escolha);

    printf("\nTabuleiro inicial:\n");
    imprimir_mapa(tabuleiro);

    e = ler_estado_inicial(tabuleiro);

    printf("Jogador: %d\n", e.jogador);
    printf("Quantidade de caixas: %d\n", e.qtd_caixas);

    resolver_astar(e, tabuleiro);

    return 0;
}
