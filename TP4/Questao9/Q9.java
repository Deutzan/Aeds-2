import java.io.BufferedReader;
import java.io.FileReader;
import java.io.InputStreamReader;

public class Q9 {

    public static void main(String[] args) throws Exception {

        // Le todos os veiculos do arquivo CSV
        Veiculo[] todos = LerCSV.ler("/tmp/veiculos.csv");

        TabelaHash tabela = new TabelaHash();

        BufferedReader entrada = new BufferedReader(
            new InputStreamReader(System.in)
        );

        String linha;

        // INSERCAO DOS VEICULOS
        while ((linha = entrada.readLine()) != null && !linha.equals("-1")) {

            int id = Integer.parseInt(linha);

            Veiculo veiculo = LerCSV.buscarPorId(todos, id);

            if (veiculo != null) {
                tabela.inserir(veiculo);
            }
        }

        // PESQUISA DOS MODELOS
        while ((linha = entrada.readLine()) != null && !linha.equals("FIM")) {

            int pos = tabela.pesquisar(linha);

            if (pos == -1) {
                System.out.println(-1);
            } else {
                System.out.println(pos + " " + tabela.obter(pos).format());
            }
        }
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

// TabelaHash direta com reserva
class TabelaHash {

    private static final int TAM_TAB = 31;
    private static final int TAM_RESERVA = 19;

    private Veiculo[] tabela;
    private Veiculo[] reserva;
    private int qtdReserva;

    public TabelaHash() {
        tabela = new Veiculo[TAM_TAB];
        reserva = new Veiculo[TAM_RESERVA];
        qtdReserva = 0;
    }

    // Funcao de transformacao: (soma dos codigos ASCII do modelo) mod tamTab
    private int hash(String modelo) {
        int soma = 0;
        for (int i = 0; i < modelo.length(); i++) {
            soma += (int) modelo.charAt(i);
        }
        return soma % TAM_TAB;
    }

    // INSERCAO
    public void inserir(Veiculo elemento) {
        int pos = hash(elemento.getModelo());

        if (tabela[pos] == null) {
            // posicao da hash livre
            tabela[pos] = elemento;

        } else if (qtdReserva < TAM_RESERVA) {
            // colisao: vai para a area de reserva
            reserva[qtdReserva] = elemento;
            qtdReserva++;

        } else {
            // colisao e reserva cheia: nao insere, imprime o modelo
            System.out.println(elemento.getModelo());
        }
    }

    // PESQUISA: retorna a posicao (0 a 49) ou -1 se nao encontrar
    public int pesquisar(String modelo) {
        int pos = hash(modelo);

        // procura na posicao da hash
        if (tabela[pos] != null && tabela[pos].getModelo().equals(modelo)) {
            return pos;
        }

        // procura na area de reserva
        for (int i = 0; i < qtdReserva; i++) {
            if (reserva[i].getModelo().equals(modelo)) {
                return TAM_TAB + i;
            }
        }

        return -1;
    }

    // Retorna o veiculo de uma posicao (0 a 49)
    public Veiculo obter(int pos) {
        if (pos < TAM_TAB) {
            return tabela[pos];
        }
        return reserva[pos - TAM_TAB];
    }
}