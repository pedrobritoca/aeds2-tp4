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

// Classe para as células da lista encadeada, com um veículo e a próxima célula
class Celula {
    public Veiculo elemento;
    public Celula prox;

    // Construtor que recebe o veículo da célula
    public Celula(Veiculo elemento){
        this.elemento = elemento;
        prox = null;
    }
}

// Classe da lista simplesmente encadeada, com célula cabeça e ponteiro para a última célula
class Lista {
    private Celula primeiro, ultimo;

    // Construtor que cria uma lista vazia com a célula cabeça
    public Lista(){primeiro = ultimo = new Celula(null);}

    // Método que insere um veículo na última posição da lista
    public void inserirFim(Veiculo x){ultimo = ultimo.prox = new Celula(x);}

    // Método que recebe um modelo e retorna o veículo da lista com esse modelo ou null
    public Veiculo pesquisar(String modelo){
        for (Celula i = primeiro.prox; i != null; i = i.prox) if (i.elemento.getModelo().equals(modelo)) return i.elemento;
        return null;
    }
}

// Classe da tabela hash indireta com lista simples, que usa o modelo como chave
class Hash {
    private Lista[] tabela;
    private int tamTab;

    // Construtor que cria uma tabela de tamanho 31
    public Hash(){this(31);}

    // Construtor que recebe o tamanho da tabela e cria uma lista vazia em cada posição
    public Hash(int tamTab){
        this.tamTab = tamTab;
        tabela = new Lista[tamTab];
        for (int i = 0; i < tamTab; i++) tabela[i] = new Lista();
    }

    // Método que recebe um modelo e retorna a soma dos códigos ASCII dos seus caracteres mod tamTab
    public int h(String modelo){
        int soma = 0;
        for (int i = 0; i < modelo.length(); i++) soma += modelo.charAt(i);
        return soma % tamTab;
    }

    // Método que insere um veículo no fim da lista da sua posição
    public void inserir(Veiculo x){tabela[h(x.getModelo())].inserirFim(x);}

    // Método que recebe um modelo e retorna o veículo com esse modelo ou null se ele não estiver na tabela
    public Veiculo pesquisar(String modelo){return tabela[h(modelo)].pesquisar(modelo);}
}

public class Onze{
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

    // Lê ids da entrada padrão até -1 e insere os veículos na tabela; depois lê modelos até FIM,
    // mostrando a posição de cada um na tabela seguida do veículo, ou -1 se não estiver nela
    public static void main(String[] args) throws Exception{
        Veiculo[] v = lerCsv("/tmp/veiculos.csv", 500);
        Hash hash = new Hash();
        Scanner sc = new Scanner(System.in);
        int id;
        while (sc.hasNextLine() && (id = paraInt(sc.nextLine())) != -1){
            int j = 0;
            while (j < v.length && v[j] != null && v[j].getId() != id) j++;
            if (j < v.length && v[j] != null) hash.inserir(v[j]);
        }
        String modelo;
        while (sc.hasNextLine() && !(modelo = sc.nextLine()).equals("FIM")){
            Veiculo x = hash.pesquisar(modelo);
            System.out.println((x == null)? "-1" : hash.h(modelo) + " " + x.format());
        }
        sc.close();
    }
}
