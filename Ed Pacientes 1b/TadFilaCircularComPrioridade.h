#define MAXFILA 10

// prioridade 1 = Urgente, 2 = Médio, 3 = Normal
struct TpElemento {
    char nome[50];
    int id;
    int prioridade;
    int entrada; // tempo de chegada
};

struct TpFila {
    int inicio, fim, quantidade;
    TpElemento fila[MAXFILA];
};

void inicializar(TpFila &F) {
    F.inicio = 0;
    F.fim = -1;
    F.quantidade = 0;
}

int cheia(int quantidade) {
    return quantidade == MAXFILA;
}

int vazia(int quantidade) {
    return quantidade == 0;
}

void inserir(TpFila &F, TpElemento elemento) {
    if (cheia(F.quantidade)) return;

    if (F.fim == MAXFILA - 1)
        F.fim = -1;

    F.fila[++F.fim] = elemento;
    F.quantidade++;

    // reorganiza por prioridade
    int i = F.fim;
    while (i != F.inicio) {
        int anterior = (i - 1 + MAXFILA) % MAXFILA;
        if (F.fila[i].prioridade < F.fila[anterior].prioridade) {
            TpElemento aux = F.fila[i];
            F.fila[i] = F.fila[anterior];
            F.fila[anterior] = aux;
            i = anterior;
        } else break;
    }
}

// retira do início
TpElemento excluir(TpFila &F) {
    TpElemento aux;
    if (vazia(F.quantidade)) {
        strcpy(aux.nome, ""); 
        aux.id = -1;
        aux.prioridade = 0;
        aux.entrada = -1;
        return aux;
    }
    aux = F.fila[F.inicio];
    F.inicio = (F.inicio + 1) % MAXFILA;
    F.quantidade--;
    return aux;
}

TpElemento elementofrente(TpFila F) {
    return F.fila[F.inicio];
}

TpElemento elementofundo(TpFila F) {
    return F.fila[F.fim];
}

void exibir(TpFila F) {
    int qtd = F.quantidade;
    int idx = F.inicio;
    while (qtd > 0) {
        printf("Paciente %s | ID: %d | Prioridade: %d\n",
               F.fila[idx].nome, F.fila[idx].id, F.fila[idx].prioridade);
        idx = (idx + 1) % MAXFILA;
        qtd--;
    }
}

