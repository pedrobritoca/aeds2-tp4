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


// Estrutura para os nós da árvore binária, com um ponteiro para o veículo e os filhos da esquerda e da direita
typedef struct no{veiculo *elemento; struct no *esq, *dir;} no;

// Estrutura para a árvore binária de pesquisa, que usa o modelo como chave
typedef struct arvore{no *raiz;} arvore;

// Função que cria uma árvore vazia e a retorna
arvore* criar(void){
    arvore *a = malloc(sizeof(arvore));
    a->raiz = NULL;
    return a;
}

// Função que recebe um ponteiro de veículo e um nó, insere o veículo na subárvore desse nó
// se o seu modelo ainda não estiver nela e retorna o nó
no* inserirRec(veiculo *x, no *i){
    if(i == NULL){
        i = malloc(sizeof(no));
        i->elemento = x;
        i->esq = i->dir = NULL;
    }
    else if(strcmp(x->modelo, i->elemento->modelo) < 0) i->esq = inserirRec(x, i->esq);
    else if(strcmp(x->modelo, i->elemento->modelo) > 0) i->dir = inserirRec(x, i->dir);
    return i;
}

// Função que recebe uma árvore e um ponteiro de veículo e insere o veículo a partir da raiz
void inserir(arvore *a, veiculo *x){
    a->raiz = inserirRec(x, a->raiz);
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
