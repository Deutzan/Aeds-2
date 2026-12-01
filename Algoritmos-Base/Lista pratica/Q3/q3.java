class q3 {
    





}
class No{
    int elemento;
    No esq,dir;
    boolean cor; //preto é false,vermelho é true

    public No(int x){
        this.elemento = x;
        cor = false;
        esq = dir = null;
    }

    public No(){
        this.elemento = 0;
        cor = false;
        esq = dir = null;
    }

    public No(int x,boolean cor){
        this.elemento = x;
        this.cor = cor;
        esq = dir = null;
    }

    public No(int x,boolean cor,No ESQ, No DIR){
        this.elemento = x;
        this.cor = cor;
        this.esq = ESQ;
        this.dir = DIR;
    }
}

class Bicolor{
    No raiz;

    public Bicolor(){
        raiz = null;
    }

    public void Inserir(int x,No i){
        if(i == null){
            raiz = new No(x);
        }
        else{
            Inserir(x,null,null,null,raiz);
        }
    }

    public void Inserir(int x,No Bi,No avo,No pai,No i){



    }

    public void fragmentar(No i){
        i.cor = true;
        i.esq.cor = i.dir.cor = false;
    }

    public boolean IsTipoQuatro(No i){// le se o da esquerda e o da direita não são nulos e são vermelhos
        return (i.dir != null && i.esq != null && i.dir.cor == true && i.esq.cor == true);
    }

    public void CaminhaCentral(No i){
        if(i != null){
            CaminhaCentral(i.esq);
            System.out.println(i.elemento);
            CaminhaCentral(i.dir);
        }
    }

    public void CaminhaPos(No i){
        if(i != null){
            CaminhaPos(i.esq);
            CaminhaPos(i.dir);
            System.out.println(i.elemento + "(" + (i.cor ? "V" : "P") + ") ");
        }
    }








}