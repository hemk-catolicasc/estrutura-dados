/*
 * Trabalho de Grafos - Labirinto (busca em largura e Dijkstra)
 *
 * Decisoes:
 * a) Dimensoes: LINHAS 25 e COLUNAS 71. O labirinto fica no proprio programa,
 *    em lab[LINHAS][COLUNAS + 1]. Para trocar de labirinto, so muda esse vetor.
 * b) Validacao: cada linha tem COLUNAS casas mais o '\0'. Linha curta termina antes
 *    (strlen menor que COLUNAS); linha longa ocupa a posicao do '\0'
 *    (lab[i][COLUNAS] diferente de '\0'). Tambem confere se so aparecem ' ', '~', '#',
 *    'E' e 'S' e se existe exatamente um E e um S. Se for invalido, informa e nao
 *    executa as buscas. O arquivo e entregue como .c: compilado como C++ (.cpp),
 *    uma linha longa vira erro de compilacao e a validacao nem chega a rodar.
 * c) Modelo: cada casa livre (inclusive lama, E e S) e um vertice, de numero
 *    linha * COLUNAS + coluna. Duas casas livres vizinhas (cima, direita, baixo,
 *    esquerda) tem passagem. Na etapa 2 cada passagem vira dois arcos: o arco de u
 *    para v custa a entrada em v (lama 3, as outras 1). O custo do caminho nao conta
 *    a casa de entrada.
 * d) Representacao: grafo implicito. Os vizinhos nao ficam guardados, sao calculados
 *    na hora pelos deslocamentos deslocLinha e deslocColuna e pelos dois testes
 *    (limites e parede). A operacao que as buscas mais fazem e listar os vizinhos de
 *    uma casa, e aqui isso nao exige estrutura nenhuma. Uma matriz de adjacencia
 *    teria 1775 x 1775 posicoes, quase todas vazias, porque cada casa tem no maximo
 *    4 vizinhos.
 * e) Ordem dos vizinhos: cima, direita, baixo, esquerda. Empate no Dijkstra: fica a
 *    casa de menor numero.
 * f) Saida: casas como (linha, coluna), comecando em 0 e contando a borda, de E ate S.
 * g) Algoritmos: na etapa 1 todo passo vale o mesmo, e a busca em largura, por usar
 *    fila, alcanca as casas em ordem de distancia (0, 1, 2...); a primeira vez que
 *    uma casa e alcancada ja e pelo menor numero de passos. Na etapa 2 a lama faz
 *    o caminho mais curto nao ser necessariamente o mais barato, e a largura ignora
 *    custo. O Dijkstra garante o menor custo porque nenhum custo e negativo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LINHAS 25
#define COLUNAS 71
#define N (LINHAS * COLUNAS)
#define INF 99999
// fila em vetor simples, sem voltar ao inicio: cada casa entra no maximo uma vez,
// entao N posicoes bastam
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
// somar deslocLinha[dir] e deslocColuna[dir] leva ao vizinho na direcao dir:
// cima, direita, baixo, esquerda
int deslocLinha[4] = {-1, 0, 1, 0};
int deslocColuna[4] = {0, 1, 0, -1};
// prototipos
int validar(int *origem, int *destino);
int custoEntrada(int casa);
void criarFila(TFILA *f);
int filaVazia(TFILA *f);
void enfileirar(TFILA *f, int valor);
int desenfileirar(TFILA *f);
void buscaLargura(int origem, int pai[], int passos[]);
int menorCusto(int custo[], int definitivo[]);
void dijkstra(int origem, int pai[], int custo[]);
void exibirCaminho(int pai[], int casa);
int contarPassos(int pai[], int destino);
int custoCaminho(int pai[], int destino);
int mesmoCaminho(int paiA[], int paiB[], int destino);
int main(void){
    // variaveis
    int paiLargura[N], passosLargura[N];
    int paiDijkstra[N], custoDijkstra[N];
    int origem, destino, custoLargura;

    // entrada
    if(!validar(&origem, &destino)){
        printf("Labirinto invalido. Buscas nao executadas.\n");
        return 1;
    }

    // processamento
    buscaLargura(origem, paiLargura, passosLargura);
    dijkstra(origem, paiDijkstra, custoDijkstra);

    // saida
    printf("Etapa 1 - busca em largura (menos passos):\n");
    if(passosLargura[destino] == -1){
        printf("Sem caminho: a saida nao e alcancavel.\n");
    }else{
        exibirCaminho(paiLargura, destino);
        printf("\nPassos: %i\n", passosLargura[destino]);
        printf("Custo: %i\n", custoCaminho(paiLargura, destino));
    }

    printf("\nEtapa 2 - Dijkstra (menor custo):\n");
    if(custoDijkstra[destino] == INF){
        printf("Sem caminho: a saida nao e alcancavel.\n");
    }else{
        exibirCaminho(paiDijkstra, destino);
        printf("\nPassos: %i\n", contarPassos(paiDijkstra, destino));
        printf("Custo: %i\n", custoDijkstra[destino]);
    }

    // comparacao: so faz sentido se as duas buscas chegaram a saida
    if(passosLargura[destino] != -1 && custoDijkstra[destino] != INF){
        custoLargura = custoCaminho(paiLargura, destino);
        printf("\nComparacao:\n");
        printf("Largura:  %i passos, custo %i\n", passosLargura[destino], custoLargura);
        printf("Dijkstra: %i passos, custo %i\n", contarPassos(paiDijkstra, destino), custoDijkstra[destino]);
        if(mesmoCaminho(paiLargura, paiDijkstra, destino)){
            printf("Os dois caminhos sao a mesma sequencia de casas.\n");
        }else if(custoLargura == custoDijkstra[destino]){
            printf("Caminhos diferentes, com o mesmo custo.\n");
        }else{
            printf("Caminhos diferentes: o do Dijkstra tem custo menor.\n");
        }
    }
    return 0;
}
// confere tamanho das linhas, caracteres e quantidade de E e S; devolve 1 se valido.
// Para no primeiro erro: um labirinto invalido nao e buscado, e um erro so ja basta
// para corrigir.
int validar(int *origem, int *destino){
    int i, j, totalE, totalS;
    char ch;
    totalE = 0;
    totalS = 0;
    for(i = 0; i < LINHAS; i++){
        // a posicao do '\0' e testada antes do strlen: numa linha longa nao ha '\0'
        // e o strlen leria alem dela. O || nem chama o strlen nesse caso.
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
// peso do arco que chega na casa: lama 3, as outras 1. Depende so do destino do
// arco, por isso entrar na lama custa 3 e sair dela custa 1.
int custoEntrada(int casa){
    if(lab[casa / COLUNAS][casa % COLUNAS] == '~'){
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
// etapa 1: menor numero de passos da origem ate cada casa.
// A fila faz sair primeiro quem entrou primeiro, entao todas as casas a k passos
// saem antes de qualquer casa a k + 1. A casa e marcada (passos != -1) no momento
// em que e descoberta, e nao quando sai da fila: assim ela entra na fila uma vez so
// e fica com o primeiro pai, que e o de menos passos.
void buscaLargura(int origem, int pai[], int passos[]){
    TFILA f;
    int i, dir, linha, coluna, atual, vizinho;
    // passos -1 marca a casa ainda nao descoberta
    for(i = 0; i < N; i++){
        pai[i] = -1;
        passos[i] = -1;
    }
    criarFila(&f);
    passos[origem] = 0;
    enfileirar(&f, origem);
    while(!filaVazia(&f)){
        atual = desenfileirar(&f);
        for(dir = 0; dir < 4; dir++){
            linha = atual / COLUNAS + deslocLinha[dir];
            coluna = atual % COLUNAS + deslocColuna[dir];
            // primeiro os limites, depois a parede: nunca le fora da matriz
            if(linha >= 0 && linha < LINHAS && coluna >= 0 && coluna < COLUNAS){
                if(lab[linha][coluna] != '#'){
                    vizinho = linha * COLUNAS + coluna;
                    if(passos[vizinho] == -1){
                        passos[vizinho] = passos[atual] + 1;
                        pai[vizinho] = atual;
                        enfileirar(&f, vizinho);
                    }
                }
            }
        }
    }
}
// casa ainda nao definitiva de menor custo; -1 se nao sobrou nenhuma alcancavel.
// Varre todas as casas a cada chamada, o que basta para 1775 casas. O < estrito
// mantem a primeira encontrada no empate, que e a de menor numero. Casa com custo
// INF nunca e escolhida, porque o teste exige custo menor que INF.
int menorCusto(int custo[], int definitivo[]){
    int i, menor, indiceMenor;
    menor = INF;
    indiceMenor = -1;
    for(i = 0; i < N; i++){
        if(definitivo[i] == 0 && custo[i] < menor){
            menor = custo[i];
            indiceMenor = i;
        }
    }
    return indiceMenor;
}
// etapa 2: menor custo da origem ate cada casa.
// A cada rodada a casa mais barata ainda aberta vira definitiva: como nenhum custo
// e negativo, nenhum caminho que passe por outra casa aberta pode chegar nela mais
// barato. Depois, relaxa os arcos que saem dela: se ir por ela deixa a vizinha mais
// barata, atualiza custo e pai.
void dijkstra(int origem, int pai[], int custo[]){
    int definitivo[N];
    int i, dir, linha, coluna, atual, vizinho;
    for(i = 0; i < N; i++){
        custo[i] = INF;
        definitivo[i] = 0;
        pai[i] = -1;
    }
    custo[origem] = 0;
    for(i = 0; i < N; i++){
        atual = menorCusto(custo, definitivo);
        // nenhuma casa restante e alcancavel a partir da entrada
        if(atual == -1){
            break;
        }
        definitivo[atual] = 1;
        // relaxamento dos arcos que saem de atual
        for(dir = 0; dir < 4; dir++){
            linha = atual / COLUNAS + deslocLinha[dir];
            coluna = atual % COLUNAS + deslocColuna[dir];
            if(linha >= 0 && linha < LINHAS && coluna >= 0 && coluna < COLUNAS){
                if(lab[linha][coluna] != '#'){
                    vizinho = linha * COLUNAS + coluna;
                    if(definitivo[vizinho] == 0){
                        if(custo[atual] + custoEntrada(vizinho) < custo[vizinho]){
                            custo[vizinho] = custo[atual] + custoEntrada(vizinho);
                            pai[vizinho] = atual;
                        }
                    }
                }
            }
        }
    }
}
// os pais levam da saida a entrada. A recursao desce ate a entrada (pai -1) e so
// imprime na volta, entao as casas saem na ordem de E ate S sem vetor auxiliar.
void exibirCaminho(int pai[], int casa){
    if(pai[casa] != -1){
        exibirCaminho(pai, pai[casa]);
    }
    printf("(%i, %i) ", casa / COLUNAS, casa % COLUNAS);
}
// cada casa com pai e um passo; a entrada nao tem pai, por isso o laco para nela e
// o resultado e o numero de casas menos 1
int contarPassos(int pai[], int destino){
    int casa, passos;
    passos = 0;
    for(casa = destino; pai[casa] != -1; casa = pai[casa]){
        passos++;
    }
    return passos;
}
// mesma volta do contarPassos, somando a entrada em cada casa; o laco para antes
// da entrada, que nao entra no custo
int custoCaminho(int pai[], int destino){
    int casa, total;
    total = 0;
    for(casa = destino; pai[casa] != -1; casa = pai[casa]){
        total = total + custoEntrada(casa);
    }
    return total;
}
// segue o caminho de A da saida ate a entrada e confere se cada casa tem o mesmo
// pai em B. Se todas tem, B passa pelas mesmas casas na mesma ordem; se B desviasse
// em algum ponto, a casa onde ele volta ao caminho de A teria outro pai.
int mesmoCaminho(int paiA[], int paiB[], int destino){
    int casa;
    for(casa = destino; casa != -1; casa = paiA[casa]){
        if(paiA[casa] != paiB[casa]){
            return 0;
        }
    }
    return 1;
}
