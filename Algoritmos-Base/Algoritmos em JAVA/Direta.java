class Direta{
    public static void main(String[] args) throws Exception {
    Direta hash = new Direta();

    int Numtabela = 7;
    int TamanhoReserva = 3;
    int NumReserva = 0;

    int[] tabela = new int[Numtabela + TamanhoReserva];

    // Inicializar posições vazias com -1
    for(int i = 0; i < tabela.length; i++){
        tabela[i] = -1;
    }

    // Inserir
    hash.Inserir(10, tabela, NumReserva, TamanhoReserva, Numtabela);
    NumReserva++;

    hash.Inserir(17, tabela, NumReserva, TamanhoReserva, Numtabela);
    NumReserva++;

    hash.Inserir(24, tabela, NumReserva, TamanhoReserva, Numtabela);
    NumReserva++;

    // Mostrar
    hash.Mostrar(tabela);

    // Pesquisar
    System.out.println("Posição: " +
        hash.Pesquisar(17, tabela, NumReserva, TamanhoReserva, Numtabela));

    // Remover
    hash.Remover(17, tabela, NumReserva, TamanhoReserva, Numtabela);
    NumReserva--;

    // Mostrar novamente
    hash.Mostrar(tabela); 
    }

//-----------------------------------------------------------------------------------------------------------------------
    public int Hash(int x){
        return x % 7; 
    }

    public void Inserir(int x, int[] tabela,int NumReserva,int TamanhoReserva,int Numtabela)throws Exception {
        int i = Hash(x);

        if(x == -1){
            throw new Exception("Valor inválido");
        }
        else if(tabela[i] == -1){
            tabela[i] = x;
        }
        else if(NumReserva < TamanhoReserva){
            tabela[Numtabela + NumReserva] = x;
            NumReserva++;
        }
        else{
            throw new Exception("Tabela cheia");
        }
    }

    public int Pesquisar(int x, int[] tabela,int NumReserva,int TamanhoReserva,int Numtabela){
        int i = Hash(x);

        if(tabela[i] == x){
            return i;
        }
        else{
            for(int j = 0; j < NumReserva; j++){
                if(tabela[Numtabela + j] == x){
                    return Numtabela + j;
                }
            }
        }
        return -1;
    }

    public void Remover(int x, int[] tabela,int NumReserva,int TamanhoReserva,int Numtabela)throws Exception {
        int i = Pesquisar(x, tabela, NumReserva, TamanhoReserva, Numtabela);
        
        if(i == -1){
            throw new Exception("Valor não encontrado");
        }
        if(i < Numtabela){
            tabela[i] = -1;
        for(int j = 0; j < NumReserva; j++){
            if(tabela[Numtabela + j] != -1){
                tabela[i] = tabela[Numtabela + j];
                tabela[Numtabela + j] = -1;
                break;
            }
        }
        }
        if(i >= Numtabela){
            for (int k = i; k < Numtabela + NumReserva - 1; k++)
                tabela[k] = tabela[k + 1];
                NumReserva--;
                tabela[Numtabela + NumReserva] = -1;
        }
        
        }


    public void Mostrar(int[] tabela){
        for(int i = 0; i < tabela.length; i++){
        if(i < 7){
            System.out.println("Hash na Posição " + i + ": " + tabela[i]);
        }
        else{
            System.out.println("Reserva na Posição " + (i - 7) + ": " + tabela[i]);
        }
        }
    }

}
