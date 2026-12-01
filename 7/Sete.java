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

// Classe para os nós da árvore AVL, com um veículo, os filhos da esquerda e da direita e o nível do nó
class No {
    public Veiculo elemento;
    public No esq, dir;
    public int nivel;

    // Construtor que recebe o veículo do nó
    public No(Veiculo elemento){
        this.elemento = elemento;
        esq = dir = null;
        nivel = 1;
    }

    // Método que atualiza o nível do nó a partir dos níveis dos filhos
    public void setNivel(){nivel = 1 + Math.max(getNivel(esq), getNivel(dir));}

    // Método que recebe um nó e retorna o seu nível ou 0 se for nulo
    public static int getNivel(No no){return (no == null)? 0 : no.nivel;}
}

// Classe da árvore AVL que usa o modelo como chave
class AVL {
    private No raiz;

    // Construtor que cria uma árvore vazia
    public AVL(){raiz = null;}

    // Método que insere um veículo na árvore, se o seu modelo ainda não estiver nela
    public void inserir(Veiculo x){raiz = inserir(x, raiz);}

    // Método recursivo que recebe um veículo e um nó, insere o veículo na subárvore desse nó
    // e retorna o nó balanceado
    private No inserir(Veiculo x, No i){
        if (i == null) i = new No(x);
        else if (x.getModelo().compareTo(i.elemento.getModelo()) < 0) i.esq = inserir(x, i.esq);
        else if (x.getModelo().compareTo(i.elemento.getModelo()) > 0) i.dir = inserir(x, i.dir);
        return balancear(i);
    }

    // Método que recebe um nó, faz as rotações necessárias se ele estiver desbalanceado e retorna o novo nó
    private No balancear(No no){
        int fator = No.getNivel(no.dir) - No.getNivel(no.esq);
        if (fator == 2){
            if (No.getNivel(no.dir.dir) - No.getNivel(no.dir.esq) == -1) no.dir = rotacionarDir(no.dir);
            no = rotacionarEsq(no);
        }
        else if (fator == -2){
            if (No.getNivel(no.esq.dir) - No.getNivel(no.esq.esq) == 1) no.esq = rotacionarEsq(no.esq);
            no = rotacionarDir(no);
        }
        else no.setNivel();
        return no;
    }

    // Método que recebe um nó, faz a rotação à direita e retorna a nova raiz da subárvore
    private No rotacionarDir(No no){
        No noEsq = no.esq;
        no.esq = noEsq.dir;
        noEsq.dir = no;
        no.setNivel();
        noEsq.setNivel();
        return noEsq;
    }

    // Método que recebe um nó, faz a rotação à esquerda e retorna a nova raiz da subárvore
    private No rotacionarEsq(No no){
        No noDir = no.dir;
        no.dir = noDir.esq;
        noDir.esq = no;
        no.setNivel();
        noDir.setNivel();
        return noDir;
    }

    // Método que pesquisa um modelo na árvore, mostrando o caminho percorrido, e retorna se ele existe
    public boolean pesquisar(String modelo){
        System.out.print("raiz ");
        return pesquisar(modelo, raiz);
    }

    // Método recursivo que recebe um modelo e um nó e pesquisa o modelo na subárvore desse nó
    private boolean pesquisar(String modelo, No i){
        if (i == null) return false;
        int c = modelo.compareTo(i.elemento.getModelo());
        if (c == 0) return true;
        System.out.print((c < 0)? "esq " : "dir ");
        return pesquisar(modelo, (c < 0)? i.esq : i.dir);
    }

    // Método que mostra os veículos da árvore usando caminhamento em ordem
    public void caminharCentral(){caminharCentral(raiz);}

    // Método recursivo que recebe um nó e mostra os veículos da sua subárvore em ordem
    private void caminharCentral(No i){
        if (i != null){
            caminharCentral(i.esq);
            System.out.println(i.elemento.format());
            caminharCentral(i.dir);
        }
    }
}

public class Sete{
    // Função que converte uma string em inteiro; se for vazia ou inválida, retorna 0
    static int paraInt(String s){
        int i = 0, n = s.length(), sinal = 1, r = 0;
        if (n > 0 && s.charAt(0) == '-'){
            sinal = -1;
            i = 1;
        }
        if (i >= n) return 0;
        for (; i < n; i++){
            char ch = s.charAt(i);
            if (ch < '0' || ch > '9') return 0;
            r = r * 10 + (ch - '0');
        }
        return sinal * r;
    }

    // Função que lê o CSV (ignorando o cabeçalho) e retorna um vetor com até n veículos
    static Veiculo[] lerCsv(String path, int n) throws Exception{
        Veiculo[] v = new Veiculo[n];
        Scanner sc = new Scanner(new File(path));
        if (sc.hasNextLine()) sc.nextLine();
        int i = 0;
        while(i < n && sc.hasNextLine()) {
            String linha = sc.nextLine();
            if (linha.length() > 0) v[i++] = Veiculo.ler(linha);
        }
        sc.close();
        return v;
    }

    // Lê ids da entrada padrão até -1 e insere os veículos na árvore; depois lê modelos até FIM,
    // mostrando o caminho de cada pesquisa e, no final, os veículos da árvore em ordem
    public static void main(String[] args) throws Exception{
        Veiculo[] v = lerCsv("/tmp/veiculos.csv", 500);
        AVL arvore = new AVL();
        Scanner sc = new Scanner(System.in);
        int id;
        while (sc.hasNextLine() && (id = paraInt(sc.nextLine())) != -1){
            int j = 0;
            while (j < v.length && v[j] != null && v[j].getId() != id) j++;
            if (j < v.length && v[j] != null) arvore.inserir(v[j]);
        }
        String modelo;
        while (sc.hasNextLine() && !(modelo = sc.nextLine()).equals("FIM")) System.out.println(arvore.pesquisar(modelo)? "SIM" : "NAO");
        arvore.caminharCentral();
        sc.close();
    }
}
