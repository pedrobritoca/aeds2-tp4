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


// Estrutura para a tabela hash direta com rehash, com um vetor de ponteiros para veículos e o seu tamanho
typedef struct hash{veiculo *tabela[83]; int tamTab;} hash;

// Função que cria uma tabela vazia de tamanho 83 e a retorna
hash* criar(void){
    hash *t = malloc(sizeof(hash));
    t->tamTab = 83;
    for(int i = 0; i < t->tamTab; i++) t->tabela[i] = NULL;
    return t;
}

// Função que recebe uma string e retorna a soma dos códigos ASCII dos seus caracteres
int ascii(char *s){
    int soma = 0;
    while(*s != '\0') soma += *s++;
    return soma;
}

// Função que recebe uma tabela e um ponteiro de veículo e o insere na posição dada por h1 ou, se houver colisão,
// na posição dada por h2; se as duas estiverem ocupadas, mostra o modelo do veículo
void inserir(hash *t, veiculo *x){
    int pos = ascii(x->modelo) % t->tamTab;
    if(t->tabela[pos] != NULL) pos = (ascii(x->modelo) + 1) % t->tamTab;
    if(t->tabela[pos] == NULL) t->tabela[pos] = x;
    else printf("%s\n", x->modelo);
}

// Função que recebe uma tabela e um modelo e retorna a posição do modelo na tabela ou -1 se ele não estiver nela
int pesquisar(hash *t, char *modelo){
    int pos = ascii(modelo) % t->tamTab;
    if(t->tabela[pos] != NULL && strcmp(t->tabela[pos]->modelo, modelo) == 0) return pos;
    pos = (ascii(modelo) + 1) % t->tamTab;
    if(t->tabela[pos] != NULL && strcmp(t->tabela[pos]->modelo, modelo) == 0) return pos;
    return -1;
}

int main(void){
    int n = 500;
    veiculo *v = lercsv("/tmp/veiculos.csv", &n);
    hash *t = criar();
    int id = 0;
    while(scanf("%d", &id) != EOF && id != -1){
        int j = 0;
        while(j < n && (v + j)->id != id) j++;
        if(j < n) inserir(t, v + j);
    }
    char modelo[500];
    while(scanf(" %499[^\n]", modelo) != EOF && strcmp(modelo, "FIM") != 0){
        int pos = pesquisar(t, modelo);
        if(pos == -1) printf("-1\n");
        else{
            char res[500];
            formatVeiculo(t->tabela[pos], res);
            printf("%d %s\n", pos, res);
        }
    }
    free(t);
    free(v);
}
