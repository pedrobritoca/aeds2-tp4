#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Estrutura para tratamento de datas
typedef struct data{int dia, mes, ano;} data;

// Estrutura com as propriedades dos veiculos presentes nas tabelas
typedef struct veiculo{
    int id, ano, cilindros;
    char marca[32], modelo[32], categoria[32], combustivel[2][32], transmissao[32], tracao[32], turbo[8];
    double cilindrada, consumoCidade, consumoEstrada, co2;
    data dataRegistro;
} veiculo;

// Função que lê uma string e preenche corretamente os campos de uma estrutura "data" e a retorna
data parseData(char *s){
    data d;
    sscanf(s, "%d-%d-%d", &d.ano, &d.mes, &d.dia);
    return d;
}

// Função que recebe uma data e uma string e escreve a data na string com formato DD/MM/AAAA
void formatData(data d, char *s){
    sprintf(s, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

// Função que recebe uma linha do CSV e preenche uma estrutura "veículo" com cada campo e a retorna
veiculo* parseVeiculo(char *s){
    veiculo *v = malloc(sizeof(veiculo));
    char tmpCombustivel[70], tmpData[32];
    v->combustivel[1][0] = '\0';

    sscanf(s, "%d,%31[^,],%31[^,],%d,%31[^,],%31[^,],%d,%lf,%31[^,],%31[^,],%lf,%lf,%lf,%7[^,],%31[^,]",
            &v->id, v->marca, v->modelo, &v->ano, v->categoria, tmpCombustivel, &v->cilindros, &v->cilindrada,
            v->transmissao, v->tracao, &v->consumoCidade, &v->consumoEstrada, &v->co2, v->turbo, tmpData);

    v->dataRegistro = parseData(tmpData);
    sscanf(tmpCombustivel, "%31[^;];%31s", v->combustivel[0], v->combustivel[1]);
    return v;
}


//função que recebe uma string e um ponteiro de veiculo e atualiza a string no formato "[item ## item ## ... ## item]"
void formatVeiculo(veiculo *v, char *s){
    char tmpCombustivel[70], tmpData[32];
    formatData(v->dataRegistro, tmpData);
    (v->combustivel[1][0] == '\0')? sprintf(tmpCombustivel, "[%s]", v->combustivel[0]) :
        sprintf(tmpCombustivel, "[%s,%s]", v->combustivel[0], v->combustivel[1]);

    sprintf(s, "[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %.1lf ## %s ## %s ## %.2lf ## %.2lf ## %.1lf ## %s ## %s]",
            v->id, v->marca, v->modelo, v->ano, v->categoria, tmpCombustivel, v->cilindros, v->cilindrada,
            v->transmissao, v->tracao, v->consumoCidade, v->consumoEstrada, v->co2, v->turbo, tmpData);

}

// Função que recebe uma string path e um inteiro n e lê n linhas de um arquivo csv salvo em path,
// então, atuliza os campos de um vetor da estrutura veículos com os dados lidos
veiculo* lercsv(char* path, int* n){
    char linha[500];
    veiculo *v = malloc(*n* sizeof(veiculo));
    FILE *csv = fopen(path, "r");
    fscanf(csv, "%499[^\n]\n", linha);
    for(int i = 0; fscanf(csv, "%499[^\n]\n", linha) != EOF && i < *n; i++){
        veiculo *tmp = parseVeiculo(linha);
        *(v + i) = *tmp;
        free(tmp);
        }
    fclose(csv);
    return v;
}


// Estrutura para os nós da árvore bicolor, com um ponteiro para o veículo, a cor (1 se o nó estiver
// ligado ao pai como um 3-nó ou 4-nó e 0 caso contrário) e os filhos da esquerda e da direita
typedef struct no{veiculo *elemento; int cor; struct no *esq, *dir;} no;

// Estrutura para a árvore bicolor, que usa o modelo como chave
typedef struct arvore{no *raiz;} arvore;

// Função que cria uma árvore vazia e a retorna
arvore* criar(void){
    arvore *a = malloc(sizeof(arvore));
    a->raiz = NULL;
    return a;
}

// Função que recebe um ponteiro de veículo e uma cor e cria um nó sem filhos, retornando-o
no* novoNo(veiculo *x, int cor){
    no *i = malloc(sizeof(no));
    i->elemento = x;
    i->cor = cor;
    i->esq = i->dir = NULL;
    return i;
}

// Função que recebe dois nós e compara seus modelos, retornando negativo, zero ou positivo
int cmpNo(no *a, no *b){
    return strcmp(a->elemento->modelo, b->elemento->modelo);
}

// Função que recebe um nó, faz a rotação à direita e retorna a nova raiz da subárvore
no* rotacaoDir(no *i){
    no *noEsq = i->esq;
    i->esq = noEsq->dir;
    noEsq->dir = i;
    return noEsq;
}

// Função que recebe um nó, faz a rotação à esquerda e retorna a nova raiz da subárvore
no* rotacaoEsq(no *i){
    no *noDir = i->dir;
    i->dir = noDir->esq;
    noDir->esq = i;
    return noDir;
}

// Função que recebe uma árvore, o bisavô, o avô, o pai e um nó e, se o pai também tiver cor 1,
// rotaciona o avô, religa a subárvore ao bisavô e reestabelece as cores
void balancear(arvore *a, no *bisavo, no *avo, no *pai, no *i){
    if(pai->cor){
        if(cmpNo(pai, avo) > 0){
            if(cmpNo(i, pai) < 0) avo->dir = rotacaoDir(avo->dir);
            avo = rotacaoEsq(avo);
        }
        else{
            if(cmpNo(i, pai) > 0) avo->esq = rotacaoEsq(avo->esq);
            avo = rotacaoDir(avo);
        }
        if(bisavo == NULL) a->raiz = avo;
        else if(cmpNo(avo, bisavo) < 0) bisavo->esq = avo;
        else bisavo->dir = avo;
        avo->cor = 0;
        avo->esq->cor = avo->dir->cor = 1;
    }
}

// Função recursiva que recebe uma árvore, um ponteiro de veículo, o bisavô, o avô, o pai e um nó,
// fragmentando os 4-nós encontrados no caminho, e insere o veículo se o seu modelo ainda não estiver na árvore
void inserirRec(arvore *a, veiculo *x, no *bisavo, no *avo, no *pai, no *i){
    if(i == NULL){
        i = novoNo(x, 1);
        (strcmp(x->modelo, pai->elemento->modelo) < 0)? (pai->esq = i) : (pai->dir = i);
        if(pai->cor) balancear(a, bisavo, avo, pai, i);
    }
    else{
        if(i->esq != NULL && i->dir != NULL && i->esq->cor && i->dir->cor){
            i->cor = 1;
            i->esq->cor = i->dir->cor = 0;
            if(i == a->raiz) i->cor = 0;
            else if(pai->cor) balancear(a, bisavo, avo, pai, i);
        }
        int c = strcmp(x->modelo, i->elemento->modelo);
        if(c < 0) inserirRec(a, x, avo, pai, i, i->esq);
        else if(c > 0) inserirRec(a, x, avo, pai, i, i->dir);
    }
}

// Função que recebe uma árvore e um ponteiro de veículo e insere o veículo, tratando à parte
// os casos em que a árvore tem menos de três elementos
void inserir(arvore *a, veiculo *x){
    no *r = a->raiz;
    if(r == NULL) a->raiz = novoNo(x, 0);
    else if(r->esq == NULL && r->dir == NULL){
        if(strcmp(x->modelo, r->elemento->modelo) < 0) r->esq = novoNo(x, 1);
        else if(strcmp(x->modelo, r->elemento->modelo) > 0) r->dir = novoNo(x, 1);
    }
    else if(r->esq == NULL){
        if(strcmp(x->modelo, r->elemento->modelo) < 0) r->esq = novoNo(x, 0);
        else if(strcmp(x->modelo, r->dir->elemento->modelo) < 0){
            r->esq = novoNo(r->elemento, 0);
            r->elemento = x;
        }
        else{
            r->esq = novoNo(r->elemento, 0);
            r->elemento = r->dir->elemento;
            r->dir->elemento = x;
        }
        r->esq->cor = r->dir->cor = 0;
    }
    else if(r->dir == NULL){
        if(strcmp(x->modelo, r->elemento->modelo) > 0) r->dir = novoNo(x, 0);
        else if(strcmp(x->modelo, r->esq->elemento->modelo) > 0){
            r->dir = novoNo(r->elemento, 0);
            r->elemento = x;
        }
        else{
            r->dir = novoNo(r->elemento, 0);
            r->elemento = r->esq->elemento;
            r->esq->elemento = x;
        }
        r->esq->cor = r->dir->cor = 0;
    }
    else inserirRec(a, x, NULL, NULL, NULL, r);
    a->raiz->cor = 0;
}

// Função que recebe um modelo e um nó e pesquisa o modelo na subárvore desse nó,
// mostrando o caminho percorrido, e retorna 1 se ele existe e 0 caso contrário
int pesquisarRec(char *modelo, no *i){
    if(i == NULL) return 0;
    int c = strcmp(modelo, i->elemento->modelo);
    if(c == 0) return 1;
    printf((c < 0)? "esq " : "dir ");
    return pesquisarRec(modelo, (c < 0)? i->esq : i->dir);
}

// Função que recebe uma árvore e um modelo e pesquisa o modelo a partir da raiz
int pesquisar(arvore *a, char *modelo){
    printf("raiz ");
    return pesquisarRec(modelo, a->raiz);
}

// Função que recebe um nó e mostra os veículos da sua subárvore usando caminhamento em ordem
void caminharCentral(no *i){
    if(i != NULL){
        char res[500];
        caminharCentral(i->esq);
        formatVeiculo(i->elemento, res);
        printf("%s\n", res);
        caminharCentral(i->dir);
    }
}

int main(void){
    int n = 500;
    veiculo *v = lercsv("/tmp/veiculos.csv", &n);
    arvore *a = criar();
    int id = 0;
    while(scanf("%d", &id) != EOF && id != -1){
        int j = 0;
        while(j < n && (v + j)->id != id) j++;
        if(j < n) inserir(a, v + j);
    }
    char modelo[500];
    while(scanf(" %499[^\n]", modelo) != EOF && strcmp(modelo, "FIM") != 0) printf("%s\n", pesquisar(a, modelo)? "SIM" : "NAO");
    caminharCentral(a->raiz);
    free(v);
}
