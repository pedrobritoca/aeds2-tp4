#include <stdio.h>
#include <stdlib.h>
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

// Função que recebe um caractere e o retorna em minúsculo 
char minusculo(char c){
    return (c >= 'A' && c <= 'Z')? c + 32 : c;
}

// Função que compara duas strings ignorando maiúsculas e minúsculas e retorna negativo, zero ou positivo
int cmpStr(char *a, char *b){
    while(*a != '\0' && minusculo(*a) == minusculo(*b)){
        a++;
        b++;
    }
    return minusculo(*a) - minusculo(*b);
}

// Função que compara dois veículos pelo consumo na estrada e, em caso de empate, pela marca
// e retorna negativo, zero ou positivo
int comparar(veiculo *a, veiculo *b){
    return (a->consumoEstrada != b->consumoEstrada)? ((a->consumoEstrada < b->consumoEstrada)? -1: 1): cmpStr(a->marca, b->marca);
}

// Funçao que recebe um vetor de ponteiros para veiculos, os indices esq e dir e um inteiro k e faz o quicksort
// parcial usando o consumo na estrada como key e a marca como critério de desempate, ordenando só as k primeiras posições
void quicksortParcial(veiculo **r, int esq, int dir, int k){
    int i = esq, j = dir;
    veiculo *pivo = *(r + (esq + dir)/ 2), *tmp;
    while(i <= j){
        while(comparar(*(r + i), pivo) < 0) i++;
        while(comparar(*(r + j), pivo) > 0) j--;
        if(i <= j){
            tmp = *(r + i);
            *(r + i++) = *(r + j);
            *(r + j--) = tmp;
        }
    }
    if(esq < j) quicksortParcial(r, esq, j, k);
    if(i < k && i < dir) quicksortParcial(r, i, dir, k);
}

int main(void){
    int n = 500, k = 10;
    veiculo *v = lercsv("/tmp/veiculos.csv", &n);
    veiculo *r[500];
    int id = 0, m = 0;
    while(scanf("%d", &id) != EOF && id != -1){
        int j = 0;
        while(j < n && (v + j)->id != id) j++;
        if(j < n) *(r + m++) = v + j;
    }
    if(m > 0) quicksortParcial(r, 0, m - 1, k);
    for(int i = 0; i < m && i < k; i++){
        char res[500];
        formatVeiculo(*(r + i), res);
        printf("%s\n", res);
    }
    free(v);
}
