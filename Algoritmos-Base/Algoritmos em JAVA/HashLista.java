class HashLista {
    public static void main(String[] args) throws Exception {

    HashLista hash = new HashLista(7);

    // Inserir elementos
    hash.inserir(10);
    hash.inserir(17);
    hash.inserir(24);
    hash.inserir(5);
    hash.inserir(12);

    // Pesquisar
    System.out.println("Pesquisar 17: " + hash.pesquisar(17));
    System.out.println("Pesquisar 30: " + hash.pesquisar(30));

    // Remover
    hash.remover(17);

    // Pesquisar novamente
    System.out.println("Pesquisar 17 após remoção: " + hash.pesquisar(17));
}
    private Lista[] tabela;
    private int tamTabela;

    public HashLista(int tamTabela) {
        this.tamTabela = tamTabela;
        tabela = new Lista[tamTabela];
        for (int i = 0; i < tamTabela; i++)
            tabela[i] = new Lista();
    }

    private int hash(int x) {
        return x % tamTabela;
    }

    public void inserir(int x) throws Exception {
        if (pesquisar(x) == true) {
            throw new Exception("Erro: " + x + " já existe!");
        } else {
            tabela[hash(x)].inserir(x);
        }
    }

    public boolean pesquisar(int x) {
        return tabela[hash(x)].pesquisar(x);
    }

    public void remover(int x) throws Exception {
        tabela[hash(x)].remover(x);
    }
}

class Celula {
    int elemento;
    Celula prox;

    Celula(int elemento) {
        this.elemento = elemento;
        prox = null;
    }
}

class Lista {
    private Celula primeiro, ultimo;        // primeiro é a célula cabeça

    public Lista() {
        primeiro = new Celula(-1);
        ultimo = primeiro;
    }

    public void inserir(int x) {            // insere no fim
        ultimo.prox = new Celula(x);
        ultimo = ultimo.prox;
    }

    public boolean pesquisar(int x) {
        for (Celula i = primeiro.prox; i != null; i = i.prox)
            if (i.elemento == x)
                return true;
        return false;
    }

    public void remover(int x) throws Exception {
        Celula i = primeiro;
        while (i.prox != null && i.prox.elemento != x)
            i = i.prox;
        if (i.prox == null) {
            throw new Exception("Erro: " + x + " não encontrado!");
        }
        if (i.prox == ultimo)
            ultimo = i;
        i.prox = i.prox.prox;               // a célula de x sai da lista
    }
}
