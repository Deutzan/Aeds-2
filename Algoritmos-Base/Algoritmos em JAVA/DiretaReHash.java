class DiretaReHash{
    public static void main(String[] args) throws Exception {
    DiretaReHash hash = new DiretaReHash();

    int Numtabela = 7;

    int[] tabela = new int[Numtabela];

    // Inicializar posições vazias com -1
    for(int i = 0; i < tabela.length; i++){
        tabela[i] = -1;
    }
    hash.Mostrar(tabela);

    }
//-----------------------------------------------------------------------------------------------------------------------

    public int ReHash(int x,int i){
        return (x+i) % 7; 
    }

    public void Inserir(int x, int[] tabela,DiretaReHash hash)throws Exception {
    if (x < 0 || hash.Pesquisar(x,tabela) != -1) throw new Exception("Erro!");
    
    for (int i = 0; i < tabela.length; i++){
        int pos = ReHash(x, i);
        if (tabela[pos] == -1 || tabela[pos] == -2){
            tabela[pos] = x;
        return;
            }
        }
        throw new Exception("Tabela cheia!");
    }

    public int Pesquisar(int x, int[] tabela)throws Exception {
        for(int j = 0; j < tabela.length; j++){
            int pos = ReHash(x, j);
            if (tabela[pos] == -1) return -1;
            if (tabela[pos] == x) return pos;
        }
        return -1;
    }

    void remover (int x,int[] tabela, DiretaReHash hash) throws Exception {
    int pos = hash.Pesquisar(x,tabela);
    
    if (pos == -1) throw new Exception("Erro!");
    tabela[pos] = -2; // lápide: não quebra as sequências de sondagem

    }

    public void Mostrar(int[] tabela){
        for(int i = 0; i < tabela.length; i++){
            System.out.println("Hash na Posição " + i + ": " + tabela[i]);
        }
    }

}

























