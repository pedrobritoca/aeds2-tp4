import java.io.File;
import java.util.Scanner;

// Classe para tratamento de datas
class Data {
    private int dia, mes, ano;
    // Construtor que inicializa a data com zeros
    public Data(){this(0, 0, 0);}
    // Construtor que recebe dia, mês e ano
    public Data(int dia, int mes, int ano){
        this.dia = dia;
        this.mes = mes;
        this.ano = ano;
    }

    // Métodos get dos atributos
    public int getDia(){return dia;}
    public int getMes(){return mes;}
    public int getAno(){return ano;}

    // Método que lê uma string no formato AAAA-MM-DD e retorna um objeto "Data" preenchido
    public static Data parseData(String s){
        String[] p = s.split("-");
        return new Data(Integer.parseInt(p[2]), Integer.parseInt(p[1]), Integer.parseInt(p[0]));
    }

    // Método que retorna a data em uma string com formato DD/MM/AAAA
    public String format(){
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }
}
// Classe com as propriedades dos veículos presentes nas tabelas
class Veiculo {
    private int id, ano, cilindros;
    private String marca, modelo, categoria, transmissao, tracao;
    private String[] combustivel;
    private boolean turbo;
    private double cilindrada, consumoCidade, consumoEstrada, co2;
    private Data dataRegistro;

    // Construtor que recebe todos os atributos do veículo
    public Veiculo(int id, String marca, String modelo, int ano, String categoria,
                   String[] combustivel, int cilindros, double cilindrada,
                   String transmissao, String tracao, double consumoCidade,
                   double consumoEstrada, double co2, boolean turbo, Data dataRegistro){
        this.id = id;
        this.marca = marca;
        this.modelo = modelo;
        this.ano = ano;
        this.categoria = categoria;
        this.combustivel = copiar(combustivel);
        this.cilindros = cilindros;
        this.cilindrada = cilindrada;
        this.transmissao = transmissao;
        this.tracao = tracao;
        this.consumoCidade = consumoCidade;
        this.consumoEstrada = consumoEstrada;
        this.co2 = co2;
        this.turbo = turbo;
        this.dataRegistro = dataRegistro;
    }

    // Métodos get dos atributos
    public int getId(){return id;}
    public String getMarca(){return marca;}
    public String getModelo(){return modelo;}
    public int getAno(){return ano;}
    public String getCategoria(){return categoria;}
    public String[] getCombustivel(){return copiar(combustivel);}
    public int getCilindros(){return cilindros;}
    public double getCilindrada(){return cilindrada;}
    public String getTransmissao(){return transmissao;}
    public String getTracao(){return tracao;}
    public double getConsumoCidade(){return consumoCidade;}
    public double getConsumoEstrada(){return consumoEstrada;}
    public double getCo2(){return co2;}
    public boolean isTurbo(){return turbo;}
    public Data getDataRegistro(){return dataRegistro;}

    // Método que copia um vetor de strings elemento a elemento e retorna a cópia
    private static String[] copiar(String[] v){
        String[] r = new String[v.length];
        for (int i = 0; i < v.length; i++) r[i] = v[i];
        return r;
    }

    // Método que recebe uma linha do CSV, preenche um objeto "Veiculo" com cada campo e o retorna
    public static Veiculo ler(String linha){
        String[] c = linha.split(",");
        return new Veiculo(Integer.parseInt(c[0]), c[1], c[2], Integer.parseInt(c[3]), c[4],
                c[5].split(";"), Integer.parseInt(c[6]), Double.parseDouble(c[7]),
                c[8], c[9], Double.parseDouble(c[10]), Double.parseDouble(c[11]),
                Double.parseDouble(c[12]), c[13].equals("true"), Data.parseData(c[14]));
    }

    // Método que retorna o veículo em uma string no formato [item ## item ## ... ## item]
    public String format(){
        String comb = "[" + combustivel[0];
        for (int i = 1; i < combustivel.length; i++) comb += "," + combustivel[i];
        comb += "]";

        return String.format("[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %s]",
                id, marca, modelo, ano, categoria, comb, cilindros, cilindrada,
                transmissao, tracao, consumoCidade, consumoEstrada, co2, turbo, dataRegistro.format());
    }
}

public class Quatro{
    // Função que converte uma string em inteiro; se for vazia ou inválida, retorna 0
    static int paraInt(String s){
        int i = 0, n = s.length(), sinal = 1, r = 0;
        if (n > 0 && s.charAt(0) == '-') {
            sinal = -1;
            i = 1;}
        if (i >= n) return 0;
        while(i < n){
            char ch = s.charAt(i);
            if (ch < '0' || ch > '9') return 0;
            r = r * 10 + (ch - '0');
            i++;
        }
        return sinal * r;
    }

    // Função que lê o CSV (ignorando o cabeçalho) e retorna um vetor com até n veículos
    static Veiculo[] lerCsv(String path, int n) throws Exception{
        Veiculo[] v = new Veiculo[n];
        Scanner sc = new Scanner(new File(path));
        if (sc.hasNextLine()) sc.nextLine();
        int i = 0; 
        while(i < n && sc.hasNextLine()){
            String linha = sc.nextLine();
            if (linha.length() > 0) v[i++] = Veiculo.ler(linha);
        }
        sc.close();
        return v;
    }

    // Função que recebe um caractere e o retorna em minúsculo
    static char minusculo(char c){
        return (c >= 'A' && c <= 'Z')? (char)(c + 32) : c;
    }

    // Função que compara duas strings ignorando maiúsculas e minúsculas e retorna negativo, zero ou positivo
    static int cmpStr(String a, String b){
        int i = 0;
        while (i < a.length() && i < b.length() && minusculo(a.charAt(i)) == minusculo(b.charAt(i))) i++;
        if (i == a.length() || i == b.length()) return a.length() - b.length();
        return minusculo(a.charAt(i)) - minusculo(b.charAt(i));
    }

    // Função que compara dois veículos pelo co2 e, em caso de empate, pela transmissão
    // e retorna negativo, zero ou positivo
    static int comparar(Veiculo a, Veiculo b){
        return (a.getCo2() != b.getCo2())? ((a.getCo2() < b.getCo2())? -1 : 1) : cmpStr(a.getTransmissao(), b.getTransmissao());
    }

    // Função que recebe um vetor de veículos e dois índices a e b e troca os elementos dessas posições
    static void trocar(Veiculo[] r, int a, int b){ 
        Veiculo tmp = r[a];
        r[a] = r[b];
        r[b] = tmp; 
        }

    // Função que recebe um vetor de veículos e o índice do último elemento inserido no heap
    // e o sobe até sua posição correta
    static void construir(Veiculo[] r, int tam){
        for (int i = tam; i > 0 && comparar(r[i], r[(i - 1) / 2]) > 0; i = (i - 1) / 2) trocar(r, i, (i - 1)/ 2);
    }

    // Função que recebe um vetor de veículos, o índice de um nó pai e o número de elementos do heap
    // e reconstroi o heap descendo o nó pai até sua posição correta
    static void reconstruir(Veiculo[] r, int pai, int n){
    for (int filho = 2 * pai + 1; filho < n; filho = 2 * pai + 1){
        if (filho + 1 < n && comparar(r[filho + 1], r[filho]) > 0) filho++;
        if (comparar(r[filho], r[pai]) > 0){
            trocar(r, pai, filho);
            pai = filho;
        }
        else pai = n;
    }
}
    // Função que recebe um vetor de veículos, o número de elementos e um inteiro k e faz o heapsort parcial
    // usando o co2 como key e a transmissão como critério de desempate, ordenando só as k primeiras posições
    static void heapsortParcial(Veiculo[] r, int n, int k){
        if (k > n) k = n;
        for(int i = 1; i < k; i++) construir(r, i);
        for(int i = k; i < n; i++){
            if (comparar(r[i], r[0]) < 0){
                trocar(r, i, 0);
                reconstruir(r, 0, k);
            }
        }
        for(int fim = k - 1; fim > 0; fim--){
            trocar(r, 0, fim);
            reconstruir(r, 0, fim);
        }
    }

    // Lê ids da entrada padrão até -1 e imprime os k primeiros veículos encontrados ordenados pelo co2
    public static void main(String[] args) throws Exception{
        Veiculo[] v = lerCsv("/tmp/veiculos.csv", 500);
        Veiculo[] r = new Veiculo[500];
        Scanner sc = new Scanner(System.in);
        int id, m = 0, k = 10;
        while (sc.hasNextLine() && (id = paraInt(sc.nextLine())) != -1){
            int j = 0;
            while (j < v.length && v[j] != null && v[j].getId() != id) j++;
            if (j < v.length && v[j] != null) r[m++] = v[j];
        }
        heapsortParcial(r, m, k);
        for (int i = 0; i < m && i < k; i++) System.out.println(r[i].format());
        sc.close();
    }
}
