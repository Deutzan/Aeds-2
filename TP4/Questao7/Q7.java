import java.io.BufferedReader;
import java.io.FileReader;
import java.io.InputStreamReader;

public class Q7 {

    public static void main(String[] args) throws Exception {

        // Le todos os veiculos do arquivo CSV
        Veiculo[] todos = LerCSV.ler("/tmp/veiculos.csv");

        Arvore arvore = new Arvore();

        BufferedReader entrada = new BufferedReader(
            new InputStreamReader(System.in)
        );

        String linha;

        // INSERCAO DOS VEICULOS
        while ((linha = entrada.readLine()) != null && !linha.equals("-1")) {

            int id = Integer.parseInt(linha);

            Veiculo veiculo = LerCSV.buscarPorId(todos, id);

            if (veiculo != null) {
                arvore.inserir(veiculo);
            }
        }

        // PESQUISA DOS MODELOS
        while ((linha = entrada.readLine()) != null && !linha.equals("FIM")) {

            boolean encontrado = arvore.pesquisar(linha);

            if (encontrado) {
                System.out.println("SIM");
            } else {
                System.out.println("NAO");
            }
        }

        // CAMINHAMENTO CENTRAL
        arvore.caminharCentral();
    }
}

// LerCSV
class LerCSV {

    public static Veiculo[] ler(String carro) {

        Veiculo[] veiculos = new Veiculo[501];
        int quantidade = 0;

        try {
            BufferedReader arquivo = new BufferedReader(new FileReader(carro));

            // Ignora o cabecalho
            arquivo.readLine();

            String linha;

            while ((linha = arquivo.readLine()) != null) {
                Veiculo veiculo = Veiculo.ParseVeiculo(linha);
                veiculos[quantidade] = veiculo;
                quantidade++;
            }

            arquivo.close();

        } catch (Exception e) {
            System.out.println("Erro ao ler o arquivo.");
            e.printStackTrace();
        }

        return veiculos;
    }

    // Busca um veiculo pelo ID
    public static Veiculo buscarPorId(Veiculo[] veiculos, int id) {

        for (int i = 0; i < veiculos.length; i++) {
            if (veiculos[i] != null && veiculos[i].getId() == id) {
                return veiculos[i];
            }
        }
        return null;
    }

    // Imprime a quantidade de veiculos
    public static void printCarro(Veiculo[] veiculos, int quantidade) {
        for (int i = 0; i < quantidade; i++) {
            if (veiculos[i] != null) {
                System.out.println(veiculos[i].format());
            }
        }
    }
}

// Data
class Data {

    private int dia;
    private int mes;
    private int ano;

    public Data() {
        this.dia = 0;
        this.mes = 0;
        this.ano = 0;
    }

    public Data(int dia, int mes, int ano) {
        this.dia = dia;
        this.mes = mes;
        this.ano = ano;
    }

    public int getDia() {
        return dia;
    }

    public void setDia(int dia) {
        this.dia = dia;
    }

    public int getMes() {
        return mes;
    }

    public void setMes(int mes) {
        this.mes = mes;
    }

    public int getAno() {
        return ano;
    }

    public void setAno(int ano) {
        this.ano = ano;
    }

    public static Data ParseDia(String dataRegistro) {

        String[] data = dataRegistro.split("-");

        int anoData = Integer.parseInt(data[0]);
        int mesData = Integer.parseInt(data[1]);
        int diaData = Integer.parseInt(data[2]);

        return new Data(diaData, mesData, anoData);
    }

    public String format() {
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }
}

// Veiculo
class Veiculo {

    private int id;
    private String marca;
    private String modelo;
    private int ano;
    private String categoria;
    private String combustivel;
    private int cilindros;
    private double cilindrada;
    private String transmissao;
    private String tracao;
    private double consumo_cidade;
    private double consumo_estrada;
    private double co2;
    private boolean turbo;
    private Data data_registro;

    public Veiculo(
        int id,
        String marca,
        String modelo,
        int ano,
        String categoria,
        String combustivel,
        int cilindros,
        double cilindrada,
        String transmissao,
        String tracao,
        double consumo_cidade,
        double consumo_estrada,
        double co2,
        boolean turbo,
        Data data_registro
    ) {

        this.id = id;
        this.marca = marca;
        this.modelo = modelo;
        this.ano = ano;
        this.categoria = categoria;
        this.combustivel = combustivel;
        this.cilindros = cilindros;
        this.cilindrada = cilindrada;
        this.transmissao = transmissao;
        this.tracao = tracao;
        this.consumo_cidade = consumo_cidade;
        this.consumo_estrada = consumo_estrada;
        this.co2 = co2;
        this.turbo = turbo;
        this.data_registro = data_registro;
    }

    public int getId() {
        return id;
    }

    public String getMarca() {
        return marca;
    }

    public String getModelo() {
        return modelo;
    }

    public int getAno() {
        return ano;
    }

    public String getCategoria() {
        return categoria;
    }

    public String getCombustivel() {
        return combustivel;
    }

    public int getCilindros() {
        return cilindros;
    }

    public double getCilindrada() {
        return cilindrada;
    }

    public String getTransmissao() {
        return transmissao;
    }

    public String getTracao() {
        return tracao;
    }

    public double getConsumo_cidade() {
        return consumo_cidade;
    }

    public double getConsumo_estrada() {
        return consumo_estrada;
    }

    public double getCo2() {
        return co2;
    }

    public boolean isTurbo() {
        return turbo;
    }

    public Data getData_registro() {
        return data_registro;
    }

    // Parse do veiculo
    public static Veiculo ParseVeiculo(String linha) {

        String[] dados = linha.split(",(?=(?:[^\\[]*\\[[^\\]]*\\])*[^\\]]*$)");

        int id = Integer.parseInt(dados[0]);
        String marca = dados[1];
        String modelo = dados[2];
        int ano = Integer.parseInt(dados[3]);
        String categoria = dados[4];
        String combustivel = dados[5];
        int cilindros = Integer.parseInt(dados[6]);
        double cilindrada = Double.parseDouble(dados[7]);
        String transmissao = dados[8];
        String tracao = dados[9];
        double consumoCidade = Double.parseDouble(dados[10]);
        double consumoEstrada = Double.parseDouble(dados[11]);
        double co2 = Double.parseDouble(dados[12]);
        boolean turbo = Boolean.parseBoolean(dados[13]);
        Data dataRegistro = Data.ParseDia(dados[14]);

        return new Veiculo(
            id,
            marca,
            modelo,
            ano,
            categoria,
            combustivel,
            cilindros,
            cilindrada,
            transmissao,
            tracao,
            consumoCidade,
            consumoEstrada,
            co2,
            turbo,
            dataRegistro
        );
    }

    // Format
    public String format() {

        String s = String.format(
            "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %b ## ",
            id,
            marca,
            modelo,
            ano,
            categoria,
            combustivel,
            cilindros,
            cilindrada,
            transmissao,
            tracao,
            consumo_cidade,
            consumo_estrada,
            co2,
            turbo
        );

        s += data_registro.format();
        s += "]";

        return s;
    }
}

// No
class No {

    Veiculo elemento;
    No esq;
    No dir;
    int altura; // altura do no (folha = 1)

    public No(Veiculo elemento) {
        this.elemento = elemento;
        this.esq = null;
        this.dir = null;
        this.altura = 1;
    }
}

// Arvore AVL
class Arvore {
    private No raiz;

    public Arvore() {
        raiz = null;
    }

    
    private int altura(No i) {
        return (i == null) ? 0 : i.altura;
    }
    
    private void atualizarAltura(No i) {
        i.altura = 1 + Math.max(altura(i.esq), altura(i.dir));
    }
    
    // fator de balanceamento = altura(esq) - altura(dir)
    private int fatorBalanceamento(No i) {
        return (i == null) ? 0 : altura(i.esq) - altura(i.dir);
    }

    // ---------- ROTACOES ----------

    private No rotacionarDir(No no) {
        No noEsq = no.esq;
        No noEsqDir = noEsq.dir;

        noEsq.dir = no;
        no.esq = noEsqDir;

        atualizarAltura(no);
        atualizarAltura(noEsq);

        return noEsq;
    }

    private No rotacionarEsq(No no) {
        No noDir = no.dir;
        No noDirEsq = noDir.esq;

        noDir.esq = no;
        no.dir = noDirEsq;

        atualizarAltura(no);
        atualizarAltura(noDir);

        return noDir;
    }

    private No balancear(No i) {
        atualizarAltura(i);
        int fb = fatorBalanceamento(i);

        // Desbalanceado para a esquerda
        if (fb > 1) {
            // Caso esquerda-direita: rotacao dupla
            if (fatorBalanceamento(i.esq) < 0) {
                i.esq = rotacionarEsq(i.esq);
            }
            return rotacionarDir(i);
        }

        // Desbalanceado para a direita
        if (fb < -1) {
            // Caso direita-esquerda: rotacao dupla
            if (fatorBalanceamento(i.dir) > 0) {
                i.dir = rotacionarDir(i.dir);
            }
            return rotacionarEsq(i);
        }

        return i;
    }


    public void inserir(Veiculo elemento) throws Exception {
        raiz = inserir(elemento, raiz);
    }

    private No inserir(Veiculo elemento, No i) throws Exception {
        if (i == null) {
            return new No(elemento);
        }

        int cmp = elemento.getModelo().compareTo(i.elemento.getModelo());

        if (cmp < 0) {
            i.esq = inserir(elemento, i.esq);
        } else if (cmp > 0) {
            i.dir = inserir(elemento, i.dir);
        } else {
            return i; // modelo repetido: ignora
        }

        return balancear(i);
    }

    // ---------- PESQUISA ----------

    public boolean pesquisar(String modelo) {
        System.out.print("raiz ");
        return pesquisar(modelo, raiz);
    }

    private boolean pesquisar(String modelo, No i) {

        if (i == null) {
            return false;

        } else if (modelo.equals(i.elemento.getModelo())) {
            return true;

        } else if (modelo.compareTo(i.elemento.getModelo()) < 0) {
            System.out.print("esq ");
            return pesquisar(modelo, i.esq);

        } else {
            System.out.print("dir ");
            return pesquisar(modelo, i.dir);
        }
    }

    public void caminharCentral() {
        caminharCentral(raiz);
    }

    private void caminharCentral(No i) {
        if (i != null) {
            caminharCentral(i.esq);
            System.out.println(i.elemento.format());
            caminharCentral(i.dir);
        }
    }
}