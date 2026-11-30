/*
 * Trabalho de Grafos - Labirinto (busca em largura e Dijkstra)
 *
 * Decisoes:
 * a) Dimensoes: LINHAS 25 e COLUNAS 71. O labirinto fica no proprio programa,
 *    em lab[LINHAS][COLUNAS + 1].
 * b) Validacao: cada linha tem COLUNAS casas mais o '\0'. Linha curta termina antes
 *    (strlen menor que COLUNAS); linha longa ocupa a posicao do '\0'
 *    (lab[i][COLUNAS] diferente de '\0'). Tambem confere se so aparecem ' ', '~', '#',
 *    'E' e 'S' e se existe exatamente um E e um S. Se for invalido, informa e nao
 *    executa as buscas.
 * c) Modelo: cada casa livre (inclusive lama, E e S) e um vertice, de numero
 *    linha * COLUNAS + coluna. Duas casas livres vizinhas (cima, direita, baixo,
 *    esquerda) tem passagem. Na etapa 2 cada passagem vira dois arcos: o arco de u
 *    para v custa a entrada em v (lama 3, as outras 1). O custo do caminho nao conta
 *    a casa de entrada.
 * d) Representacao: grafo implicito. Os vizinhos nao ficam guardados, sao calculados
 *    na hora pelos deslocamentos dl e dc e pelos dois testes (limites e parede).
 *    A operacao que as buscas mais fazem e listar os vizinhos de uma casa, e aqui isso
 *    nao exige estrutura nenhuma. Uma matriz de adjacencia teria 1775 x 1775 posicoes,
 *    quase todas vazias, porque cada casa tem no maximo 4 vizinhos.
 * e) Ordem dos vizinhos: cima, direita, baixo, esquerda. Empate no Dijkstra: fica a
 *    casa de menor numero.
 * f) Saida: casas como (linha, coluna), comecando em 0 e contando a borda, de E ate S.
 */
#include <stdio.h>
#include <string.h>
#define LINHAS 25
#define COLUNAS 71
#define N (LINHAS * COLUNAS)
#define INF 99999
typedef struct fila{
    int dados[N];
    int inicio;
    int fim;
}TFILA;
char lab[LINHAS][COLUNAS + 1] = {
    "#######################################################################",
    "#E  #                 #         #       #             ~       #       #",
    "###~# ### # ### ### # # ####### ##### ### ######### ##~## ### ####### #",
    "#       # #   # #   #   #        ~~ # ~ ~ #   #  ~  #  ~#   #~  #   # #",
    "# ### ###~### # # ##### # #### ####~##### ### # ##### # ### ### # # # #",
    "#   #~#   #   # #     # #   #~    #~~ # ~   ~   #     # ~ #   # ~ #   #",
    "### #~# ### ### ##### # ### # ### ### ### # ##### ####### # #~####### #",
    "# #   # #  ~  #   #   #     #   # #     # #         #       #     #   #",
    "# # # # ##### ##### ########### # #####~##### ####### ##### # #~# # ###",
    "# # # # #   #    ~#  ~          #     #     # # #     #       #~# ~   #",
    "# # # # # # ### # #####~#### ######## ##### # # # ##### ####### ##### #",
    "#   #  ~# # ~ # # #     #           # #   # #  ~#   # #  ~# #   #  ~ ~#",
    "# ### # # ### # #~# # # ##### ####### # ### # # ### # ### # # #~# #####",
    "#   # #   #~# #~#   # # #     #   ~ # # ~   # #  ~# # ~ # # # # #     #",
    "### # ##### # # ##### # # #####~### # #~##### # # # # ### # # ##### #~#",
    "# # ~       # #~    # #~  #   ~ # #       #     # # # #   # # #   # # #",
    "# # # ####### # ###~# ##### ## ## ####### ####### # #~# ###   # # #~#~#",
    "#   #  ~~ # ~ #   # # #   # #     #     #   #   # # #       #   # # # #",
    "#~### # # # ### # ### #~# # ### # # #~# ### ### # # #### ##~#####   # #",
    "#   # # #   # # #   #   #   #~ ~# # # #   # ~ # # #   #~  # #     # # #",
    "### # # ##### # ### ######### ### # # ####### #~#~### # # # #~##### # #",
    "# #~~ # #    ~  #~  ~     #  ~#     #     #       ~ #~  # # #   #   # #",
    "# # ###   ####### ###~##### # # ###### ## # ############# # ### # #####",
    "#      ~#           #    ~  #   ~    ~   ~   ~~           #   #  ~   S#",
    "#######################################################################"
};
int dl[4] = {-1, 0, 1, 0};   /* cima, direita, baixo, esquerda */
int dc[4] = {0, 1, 0, -1};
/* prototipos */
int validar(int *origem, int *destino);
int custo(int numero);
void criarFila(TFILA *f);
int filaVazia(TFILA *f);
void enfileirar(TFILA *f, int valor);
int desenfileirar(TFILA *f);
void caminhoMinimo(int origem, int pai[], int distancia[]);
int menorDistancia(int dist[], int visitado[]);
void dijkstra(int origem, int dist[], int pai[]);
void exibirCaminho(int pai[], int vertice);
int contarPassos(int pai[], int destino);
int custoCaminho(int pai[], int destino);
int mesmoCaminho(int pai1[], int pai2[], int destino);
int main(void){
    /* variaveis */
    int paiLargura[N], distancia[N];
    int paiDijkstra[N], dist[N];
    int origem, destino, custoLargura;

    /* entrada */
    if(!validar(&origem, &destino)){
        printf("Labirinto invalido. Buscas nao executadas.\n");
        return 1;
    }

    /* processamento */
    caminhoMinimo(origem, paiLargura, distancia);
    dijkstra(origem, dist, paiDijkstra);

    /* saida */
    printf("Etapa 1 - busca em largura (menos passos):\n");
    if(distancia[destino] == -1){
        printf("Sem caminho: a saida nao e alcancavel.\n");
    }else{
        exibirCaminho(paiLargura, destino);
        printf("\nPassos: %i\n", distancia[destino]);
        printf("Custo: %i\n", custoCaminho(paiLargura, destino));
    }

    printf("\nEtapa 2 - Dijkstra (menor custo):\n");
    if(dist[destino] == INF){
        printf("Sem caminho: a saida nao e alcancavel.\n");
    }else{
        exibirCaminho(paiDijkstra, destino);
        printf("\nPassos: %i\n", contarPassos(paiDijkstra, destino));
        printf("Custo: %i\n", dist[destino]);
    }

    if(distancia[destino] != -1 && dist[destino] != INF){
        custoLargura = custoCaminho(paiLargura, destino);
        printf("\nComparacao:\n");
        printf("Largura:  %i passos, custo %i\n", distancia[destino], custoLargura);
        printf("Dijkstra: %i passos, custo %i\n", contarPassos(paiDijkstra, destino), dist[destino]);
        if(mesmoCaminho(paiLargura, paiDijkstra, destino)){
            printf("Os dois caminhos sao a mesma sequencia de casas.\n");
        }else if(custoLargura == dist[destino]){
            printf("Caminhos diferentes, com o mesmo custo.\n");
        }else{
            printf("Caminhos diferentes: o do Dijkstra tem custo menor.\n");
        }
    }
    return 0;
}
int validar(int *origem, int *destino){
    int i, j, totalE, totalS;
    char ch;
    totalE = 0;
    totalS = 0;
    for(i = 0; i < LINHAS; i++){
        /* sem o '\0' na ultima posicao, a linha passou do tamanho */
        if(lab[i][COLUNAS] != '\0' || strlen(lab[i]) != COLUNAS){
            printf("Erro: a linha %i nao tem %i casas.\n", i, COLUNAS);
            return 0;
        }
        for(j = 0; j < COLUNAS; j++){
            ch = lab[i][j];
            if(ch == 'E'){
                totalE++;
                *origem = i * COLUNAS + j;
            }else if(ch == 'S'){
                totalS++;
                *destino = i * COLUNAS + j;
            }else if(ch != ' ' && ch != '~' && ch != '#'){
                printf("Erro: caractere invalido '%c' em (%i, %i).\n", ch, i, j);
                return 0;
            }
        }
    }
    if(totalE != 1 || totalS != 1){
        printf("Erro: precisa de um E e um S (tem %i E e %i S).\n", totalE, totalS);
        return 0;
    }
    return 1;
}
int custo(int numero){
    if(lab[numero / COLUNAS][numero % COLUNAS] == '~'){
        return 3;
    }
    return 1;
}
void criarFila(TFILA *f){
    f->inicio = 0;
    f->fim = 0;
}
int filaVazia(TFILA *f){
    return f->inicio == f->fim;
}
void enfileirar(TFILA *f, int valor){
    f->dados[f->fim] = valor;
    f->fim++;
}
int desenfileirar(TFILA *f){
    int valor;
    valor = f->dados[f->inicio];
    f->inicio++;
    return valor;
}
void caminhoMinimo(int origem, int pai[], int distancia[]){
    TFILA f;
    int i, d, l, c, atual, vizinho;
    /* distancia -1 marca a casa ainda nao descoberta */
    for(i = 0; i < N; i++){
        pai[i] = -1;
        distancia[i] = -1;
    }
    criarFila(&f);
    distancia[origem] = 0;
    enfileirar(&f, origem);
    while(!filaVazia(&f)){
        atual = desenfileirar(&f);
        for(d = 0; d < 4; d++){
            l = atual / COLUNAS + dl[d];
            c = atual % COLUNAS + dc[d];
            /* primeiro os limites, depois a parede */
            if(l >= 0 && l < LINHAS && c >= 0 && c < COLUNAS){
                if(lab[l][c] != '#'){
                    vizinho = l * COLUNAS + c;
                    if(distancia[vizinho] == -1){
                        distancia[vizinho] = distancia[atual] + 1;
                        pai[vizinho] = atual;
                        enfileirar(&f, vizinho);
                    }
                }
            }
        }
    }
}
int menorDistancia(int dist[], int visitado[]){
    int i, menor, indiceMenor;
    menor = INF;
    indiceMenor = -1;
    for(i = 0; i < N; i++){
        if(visitado[i] == 0 && dist[i] < menor){
            menor = dist[i];
            indiceMenor = i;
        }
    }
    return indiceMenor;
}
void dijkstra(int origem, int dist[], int pai[]){
    int visitado[N];
    int i, d, l, c, u, vizinho;
    for(i = 0; i < N; i++){
        dist[i] = INF;
        visitado[i] = 0;
        pai[i] = -1;
    }
    dist[origem] = 0;
    for(i = 0; i < N; i++){
        u = menorDistancia(dist, visitado);
        /* nenhuma casa restante e alcancavel a partir da entrada */
        if(u == -1){
            break;
        }
        visitado[u] = 1;
        /* relaxamento das passagens que saem de u */
        for(d = 0; d < 4; d++){
            l = u / COLUNAS + dl[d];
            c = u % COLUNAS + dc[d];
            if(l >= 0 && l < LINHAS && c >= 0 && c < COLUNAS){
                if(lab[l][c] != '#'){
                    vizinho = l * COLUNAS + c;
                    if(visitado[vizinho] == 0){
                        if(dist[u] + custo(vizinho) < dist[vizinho]){
                            dist[vizinho] = dist[u] + custo(vizinho);
                            pai[vizinho] = u;
                        }
                    }
                }
            }
        }
    }
}
void exibirCaminho(int pai[], int vertice){
    /* os pais levam da saida a entrada; a recursao inverte a ordem */
    if(pai[vertice] != -1){
        exibirCaminho(pai, pai[vertice]);
    }
    printf("(%i, %i) ", vertice / COLUNAS, vertice % COLUNAS);
}
int contarPassos(int pai[], int destino){
    int v, passos;
    passos = 0;
    for(v = destino; pai[v] != -1; v = pai[v]){
        passos++;
    }
    return passos;
}
int custoCaminho(int pai[], int destino){
    int v, total;
    total = 0;
    /* para antes da entrada, que nao entra no custo */
    for(v = destino; pai[v] != -1; v = pai[v]){
        total = total + custo(v);
    }
    return total;
}
int mesmoCaminho(int pai1[], int pai2[], int destino){
    int v;
    /* segue o caminho do primeiro e confere se cada casa tem o mesmo pai no segundo */
    for(v = destino; v != -1; v = pai1[v]){
        if(pai1[v] != pai2[v]){
            return 0;
        }
    }
    return 1;
}
