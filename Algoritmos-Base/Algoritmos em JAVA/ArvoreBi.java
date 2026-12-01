class ArvoreBi {
    




}
class No {
    private int elemento;
    private No esq;
    private No dir;

    public No(int elemento) {
        this.elemento = elemento;
        this.esq = null;
        this.dir = null;
    }
    public No() {
        elemento = 0;
        esq = null;
        dir = null;
    }
    
    public int getElemento() {
        return elemento;
    }
    public void setElemento(int elemento) {
        this.elemento = elemento;
    }

    public No getEsq() {
        return esq;
    }
    public void setEsq(No esq) {
        this.esq = esq;
    }

    public No getDir() {
        return dir;
    }
    public void setDir(No dir) {
        this.dir = dir;
    }

class Arvore{
    private No raiz;

    public Arvore() {
        raiz = null;
    }

    public void inserir(int elemento) {
        raiz = inserirRecursivo(raiz, elemento);
    }
    
    public No inserirRecursivo(No no, int elemento) {
        if (no == null) {
            return new No(elemento);
        }

        if (elemento < no.getElemento()) {
            no.setEsq(inserirRecursivo(no.getEsq(), elemento));
        } else if (elemento > no.getElemento()) {
            no.setDir(inserirRecursivo(no.getDir(), elemento));
        }

        return no;
    }




}
}
