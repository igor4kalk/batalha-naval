#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>

#include "Lue.hpp"

using namespace std;


/* =========================================================
   ESTRUTURA DO JOGADOR
   ========================================================= */
struct Jogador{
    string nome;
    char** tabuleiro;
    char** ataques;
    Lista embarcacoes;
};


/* =========================================================
   LIMPAR TELA
   ========================================================= */
void limparTela(){
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}


/* =========================================================
   PAUSAR
   ========================================================= */
void pressionarEnter(){
    cout << endl;
    cout << "Pressione ENTER para continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


/* =========================================================
   CRIAR MATRIZ DINAMICA
   ========================================================= */
char** criarMatriz(int linhas, int colunas, char valor){
    char** matriz = new char*[linhas];
    // Percorre cada linha da matriz e aloca espaço para suas colunas
    for (int i = 0; i < linhas; i++){
        matriz[i] = new char[colunas];
        // Preenche todas as posições da linha com o valor inicial
        for (int j = 0; j < colunas; j++){
            matriz[i][j] = valor;
        }
    }
    return matriz;
}


/* =========================================================
   DESTRUIR MATRIZ
   ========================================================= */
void destruirMatriz(char** matriz, int linhas){
    if (matriz == NULL){
        return; // Matriz não existe ainda
    }

    for (int i = 0; i < linhas; i++){
        delete[] matriz[i];//vai deletando cada linha da matriz
    }

    delete[] matriz;
}


/* =========================================================
   MOSTRAR TABULEIRO
   ========================================================= */
void mostrarTabuleiro(char** tabuleiro, int linhas, int colunas){
    cout << endl;
    cout << "     ";

    for (int j = 0; j < colunas; j++){ // Exibe as letras das colunas
        cout << char('A' + j) << " ";
    }

    cout << endl;

    for (int i = 0; i < linhas; i++){ // Exibe os números das linhas
        if (i + 1 < 10)
            cout << " ";

        cout << i + 1 << "   ";

        for (int j = 0; j < colunas; j++){ // Exibe todo o tabuleiro/matriz
            cout << tabuleiro[i][j] << " ";
        }

        cout << endl;
    }

    cout << endl;
}


/* =========================================================
   MOSTRAR TABULEIRO DO JOGADOR
   ========================================================= */
void mostrarTabuleiroJogador(Jogador* jogador, int linhas, int colunas){
    cout << "TABULEIRO DE " << jogador->nome << endl;

    mostrarTabuleiro(jogador->tabuleiro, linhas, colunas); // aproveita a função de mostrarTabuleiro
    //mostrarLista(&jogador->embarcacoes); // mostra a lista das embarcações
    cout << endl;
}


/* =========================================================
   MOSTRAR TABULEIRO DE ATAQUE
   ========================================================= */
void mostrarTabuleiroAtaque(Jogador* jogador, int linhas, int colunas){
    cout << "TABULEIRO DE ATAQUE" << endl;

    mostrarTabuleiro(jogador->ataques, linhas, colunas);
}


/* =========================================================
   CONVERTER COLUNA
   ========================================================= */
int converterColuna(char coluna){
    if (coluna >= 'a' && coluna <= 'z'){ // Faz com que seja possível o user informer tanto a letra minúscula quanto maiúscula
        coluna = coluna - 'a' + 'A';
    }

    return coluna - 'A';
}


/* =========================================================
   VALIDAR COORDENADA
   ========================================================= */
bool validarCoordenada(int linha, int coluna, int linhas, int colunas){
    if (linha < 0 || linha >= linhas){ //Verifica se informou uma linha existente
        return false;
    }

    if (coluna < 0 || coluna >= colunas){ //Verifica se informou uma coluna existente
        return false;
    }

    return true;
}


/* =========================================================
   VALIDAR ORIENTACAO
   ========================================================= */
bool validarOrientacao(char orientacao){
    if (orientacao == 'H' || orientacao == 'h'){ //Garante que seja o "H" ou "h"
        return true;
    }

    if (orientacao == 'V' || orientacao == 'v'){//Garante que seja o "V" ou "v"
        return true;
    }

    return false;
}


/* =========================================================
   VERIFICAR POSICIONAMENTO
   ========================================================= */
bool validarPosicionamento(char** tabuleiro, int linhas, int colunas, int linha, int coluna, int tamanho, char orientacao){ //Valida as informações das posições "atiradas"
    if (!validarCoordenada(linha, coluna, linhas, colunas)){
        return false;
    }

    if (!validarOrientacao(orientacao)){
        return false;
    }

    if (orientacao == 'H' || orientacao == 'h'){ //Horizontal
        if (coluna + tamanho > colunas){
            return false;
        }

        for (int i = 0; i < tamanho; i++){
            if (tabuleiro[linha][coluna + i] != '.'){//Verifica se é lugar vazio
                return false;
            }
        }
    }
    else{
        if (linha + tamanho > linhas){ //Vertical
            return false;
        }

        for (int i = 0; i < tamanho; i++){
            if (tabuleiro[linha + i][coluna] != '.'){//Verifica se é lugar vazio
                return false;
            }
        }
    }

    return true;
}


/* =========================================================
   COLOCAR EMBARCACAO NO TABULEIRO
   ========================================================= */
void colocarEmbarcacao(char** tabuleiro, int linha, int coluna, int tamanho, char orientacao){
    if (orientacao == 'H' || orientacao == 'h'){
        for (int i = 0; i < tamanho; i++){
            tabuleiro[linha][coluna + i] = 'O';
        }
    }
    else{
        for (int i = 0; i < tamanho; i++){
            tabuleiro[linha + i][coluna] = 'O';
        }
    }
}


/* =========================================================
   CRIAR EMBARCACAO
   ========================================================= */
Embarcacao criarEmbarcacao(string nome, int tamanho){
    Embarcacao embarcacao;

    embarcacao.nome = nome;
    embarcacao.tamanho = tamanho;
    embarcacao.vidas = tamanho;
    embarcacao.afundada = false;
    embarcacao.orientacao = ' ';
    embarcacao.posicoes = new Posicao[tamanho];

    return embarcacao;
}


/* =========================================================
   MOSTRAR MENU DE EMBARCACOES
   ========================================================= */
void mostrarMenuEmbarcacoes(Lista* lista){
    cout << endl;
    cout << "EMBARCACOES DISPONIVEIS" << endl;
    cout << "========================" << endl;

    int numero = 1;

    No* atual = lista->inicio;

    while (atual != NULL){
        cout << numero << " - " << atual->embarcacao.nome << " (Tamanho: " << atual->embarcacao.tamanho << ")";

        if (atual->embarcacao.posicoes[0].linha != -1){// Verifica se a embarcação já possui uma posição definida
            cout << " - JA POSICIONADA";
        }

        cout << endl;

        numero++;
        atual = atual->proximo;
    }
}


/* =========================================================
   BUSCAR EMBARCACAO POR NUMERO
   ========================================================= */
No* buscarPorNumero(Lista* lista, int numero){
    if (numero < 1){
        return NULL;
    }

    No* atual = lista->inicio;

    int contador = 1;

    while (atual != NULL){
        if (contador == numero){
            return atual;
        }

        contador++;
        atual = atual->proximo;
    }

    return NULL;
}


/* =========================================================
   VERIFICAR SE EMBARCACAO JA FOI POSICIONADA
   ========================================================= */
bool embarcacaoPosicionada(No* no){
    if (no == NULL){
        return false;
    }

    return no->embarcacao.posicoes[0].linha != -1;
}


/* =========================================================
   POSICIONAR EMBARCACAO MANUALMENTE
   ========================================================= */
void posicionarEmbarcacoesManual(Jogador* jogador, int linhas, int colunas){
    int quantidadeEmbarcacoes = 5;

    for (int i = 0; i < quantidadeEmbarcacoes; i++){
        while (true){
            limparTela();

            cout << "========================================" << endl;
            cout << "       POSICIONAMENTO - "<< jogador->nome << endl;
            cout << "========================================" << endl;

            mostrarTabuleiroJogador(jogador, linhas, colunas);

            mostrarMenuEmbarcacoes(&jogador->embarcacoes);

            cout << endl;
            cout << "Escolha a embarcacao: ";

            int escolha;
            cin >> escolha;

            No* no = buscarPorNumero(&jogador->embarcacoes, escolha);

            if (no == NULL){
                cout << "Embarcacao invalida!" << endl;
                pressionarEnter();
                continue;
            }

            if (embarcacaoPosicionada(no)){
                cout << "Essa embarcacao ja foi posicionada!" << endl;
                pressionarEnter();
                continue;
            }

            int linha;
            char colunaLetra;
            char orientacao;

            cout << "Escolha a linha: ";
            while(!(cin >> linha)){
                cout << "Entrada invalida! Digite apenas numeros inteiros: ";

                cin.clear(); // Limpa o estado de erro do cin
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Descarta o texto incorreto
            }

            cout << "Escolha a coluna: ";
            cin >> colunaLetra;

            cout << "Orientacao (H/V): ";
            cin >> orientacao;

            linha--;

            int coluna = converterColuna(colunaLetra);

            if (!validarPosicionamento(jogador->tabuleiro, linhas, colunas, linha, coluna, no->embarcacao.tamanho, orientacao)){
                cout << endl;
                cout << "Posicionamento invalido!" << endl;
                cout << "Verifique limites, orientacao e colisao." << endl;

                pressionarEnter();
                continue;
            }

            colocarEmbarcacao(jogador->tabuleiro, linha, coluna,no->embarcacao.tamanho, orientacao);

            no->embarcacao.orientacao = orientacao;

            for (int p = 0; p < no->embarcacao.tamanho; p++){
                if (orientacao == 'H' || orientacao == 'h'){
                    no->embarcacao.posicoes[p].linha =
                        linha;

                    no->embarcacao.posicoes[p].coluna =
                        coluna + p;
                }
                else{
                    no->embarcacao.posicoes[p].linha =
                        linha + p;

                    no->embarcacao.posicoes[p].coluna =
                        coluna;
                }
            }

            break;
        }
    }
}


/* =========================================================
   POSICIONAMENTO AUTOMATICO
   ========================================================= */
void posicionarEmbarcacoesAutomatico(Jogador* jogador, int linhas, int colunas){
    No* atual = jogador->embarcacoes.inicio;

    while (atual != NULL){
        while (!embarcacaoPosicionada(atual)){
            int linha = rand() % linhas;
            int coluna = rand() % colunas;

            char orientacao;

            if (rand() % 2 == 0){
                orientacao = 'H';
            }
            else{
                orientacao = 'V';
            }

            if (validarPosicionamento(jogador->tabuleiro, linhas, colunas, linha, coluna, atual->embarcacao.tamanho, orientacao)){
                colocarEmbarcacao(jogador->tabuleiro, linha, coluna, atual->embarcacao.tamanho, orientacao);

                atual->embarcacao.orientacao = orientacao;

                for (int p = 0; p < atual->embarcacao.tamanho; p++){
                    if (orientacao == 'H'){
                        atual->embarcacao.posicoes[p].linha = linha;

                        atual->embarcacao.posicoes[p].coluna = coluna + p;
                    }
                    else{
                        atual->embarcacao.posicoes[p].linha = linha + p;

                        atual->embarcacao.posicoes[p].coluna = coluna;
                    }
                }
            }
        }

        atual = atual->proximo;
    }
}


/* =========================================================
   ESCOLHER TIPO DE POSICIONAMENTO
   ========================================================= */
void posicionarEmbarcacoes(Jogador* jogador, int linhas, int colunas){
    while (true){
        limparTela();

        cout << "========================================" << endl;
        cout << "      POSICIONAMENTO DE EMBARCACOES" << endl;
        cout << "========================================" << endl;

        cout << endl;
        cout << "1 - Posicionar manualmente" << endl;
        cout << "2 - Posicionar automaticamente" << endl;
        cout << endl;
        cout << "Escolha: ";

        int escolha;
        cin >> escolha;

        if (escolha == 1){
            posicionarEmbarcacoesManual(jogador, linhas, colunas);

            break;
        }
        else if (escolha == 2){
            posicionarEmbarcacoesAutomatico(jogador, linhas, colunas);

            break;
        }
        else{
            cout << "Opcao invalida!" << endl;
            pressionarEnter();
        }
    }
}


/* =========================================================
   MOSTRAR REGRAS
   ========================================================= */
void mostrarInstrucoes(){
    limparTela();

    cout << "========================================" << endl;
    cout << "             INSTRUCOES" << endl;
    cout << "========================================" << endl;
    cout << "Trabalho Batalha Naval - Estrutura de Dados" << endl;
    cout << "Aluno: Igor Kalkmann Tomazoni - Data 08/09/2026" << endl;
    cout << endl;
    cout << "1. Cada jogador possui seu proprio tabuleiro." << endl;
    cout << "2. As embarcacoes devem ser posicionadas antes da batalha." << endl;
    cout << "3. O jogador pode posicionar manualmente ou automaticamente." << endl;
    cout << "4. Durante os ataques, o tabuleiro adversario permanece oculto." << endl;
    cout << "5. Cada jogador escolhe uma coordenada por turno." << endl;
    cout << "6. Uma posicao nao pode ser atacada duas vezes." << endl;
    cout << "7. Vence quem afundar todas as embarcacoes adversarias." << endl;

    cout << endl;

    cout << "SIMBOLOS" << endl;
    cout << "O = Embarcacao" << endl;
    cout << "X = Acerto" << endl;
    cout << "~ = Agua" << endl;
    cout << ". = Agua / desconhecido" << endl;

    pressionarEnter();
}


/* =========================================================
   ATACAR
   ========================================================= */
bool realizarAtaque(Jogador* atacante,Jogador* defensor, int linhas, int colunas){
    int linha;
    char colunaLetra;

    while (true){
        cout << endl;

        cout << "Digite a coluna: ";
        cin >> colunaLetra;

        cout << "Digite a linha: ";
        cin >> linha;

        linha--;

        int coluna = converterColuna(colunaLetra);

        if (!validarCoordenada(linha, coluna, linhas, colunas)){
            cout << endl;
            cout << "Coordenada invalida!" << endl;
            continue;
        }

        if (atacante->ataques[linha][coluna] != '.'){
            cout << endl;
            cout << "Essa posicao ja foi atacada!" << endl;
            continue;
        }

        No* embarcacao = buscarEmbarcacaoPorPosicao(&defensor->embarcacoes, linha, coluna);

        if (embarcacao == NULL){
            cout << endl;
            cout << "AGUA!" << endl;
            cout << "Nenhuma embarcacao foi atingida." << endl;

            atacante->ataques[linha][coluna] = '~';

            return false;
        }

        atacante->ataques[linha][coluna] = 'X';

        embarcacao->embarcacao.vidas--;

        cout << endl;
        cout << "ACERTO!" << endl;
        cout << "Voce atingiu um " << embarcacao->embarcacao.nome << "!" << endl;

        if (embarcacao->embarcacao.vidas <= 0){
            embarcacao->embarcacao.vidas = 0;
            embarcacao->embarcacao.afundada = true;

            cout << endl;
            cout << "ACERTO!" << endl;
            cout << "Voce afundou o " << embarcacao->embarcacao.nome << "!" << endl;
        }

        return true;
    }
}


/* =========================================================
   CRIAR EMBARCACOES
   ========================================================= */
void criarEmbarcacoes(Jogador* jogador){
    inicializarLista(&jogador->embarcacoes);

    Embarcacao portaAvioes = criarEmbarcacao("Porta-avioes", 5);

    Embarcacao encouracado = criarEmbarcacao("Encouracado", 4);

    Embarcacao cruzador = criarEmbarcacao("Cruzador", 3);

    Embarcacao submarino = criarEmbarcacao("Submarino", 3);

    Embarcacao destroyer = criarEmbarcacao("Destroyer", 2);

    // Define todas as posições inicialmente como inválidas
    // Até que sejam posicionadas no tabuleiro
    for (int i = 0; i < portaAvioes.tamanho; i++){
        portaAvioes.posicoes[i].linha = -1;
        portaAvioes.posicoes[i].coluna = -1;
    }

    for (int i = 0; i < encouracado.tamanho; i++){
        encouracado.posicoes[i].linha = -1;
        encouracado.posicoes[i].coluna = -1;
    }

    for (int i = 0; i < cruzador.tamanho; i++){
        cruzador.posicoes[i].linha = -1;
        cruzador.posicoes[i].coluna = -1;
    }

    for (int i = 0; i < submarino.tamanho; i++){
        submarino.posicoes[i].linha = -1;
        submarino.posicoes[i].coluna = -1;
    }

    for (int i = 0; i < destroyer.tamanho; i++){
        destroyer.posicoes[i].linha = -1;
        destroyer.posicoes[i].coluna = -1;
    }

    inserirEmbarcacao(&jogador->embarcacoes, portaAvioes);
    inserirEmbarcacao(&jogador->embarcacoes, encouracado);
    inserirEmbarcacao(&jogador->embarcacoes, cruzador);
    inserirEmbarcacao(&jogador->embarcacoes, submarino);
    inserirEmbarcacao(&jogador->embarcacoes, destroyer);
}


/* =========================================================
   INICIALIZAR JOGADOR
   ========================================================= */
void inicializarJogador(Jogador* jogador, string nome, int linhas, int colunas){
    jogador->nome = nome;

    jogador->tabuleiro = criarMatriz(linhas, colunas, '.');

    jogador->ataques = criarMatriz(linhas, colunas, '.');

    criarEmbarcacoes(jogador);
}


/* =========================================================
   DESTRUIR JOGADOR
   ========================================================= */
void liberarJogador(Jogador* jogador, int linhas){
    destruirMatriz(jogador->tabuleiro, linhas);

    destruirMatriz(jogador->ataques, linhas);

    liberarLista(&jogador->embarcacoes);

    jogador->tabuleiro = NULL;
    jogador->ataques = NULL;
}


/* =========================================================
   TURNO
   ========================================================= */
bool executarTurno(Jogador* atacante, Jogador* defensor, int linhas, int colunas){
    limparTela();

    cout << "========================================" << endl;
    cout << "             BATALHA NAVAL" << endl;
    cout << "========================================" << endl;

    cout << endl;

    cout << atacante->nome << " - SEU TURNO" << endl;

    cout << endl;

    mostrarTabuleiroJogador(atacante, linhas, colunas);
    mostrarLista(&atacante->embarcacoes); // mostra a lista das embarcações

    mostrarTabuleiroAtaque(atacante, linhas, colunas);

    realizarAtaque(atacante, defensor, linhas, colunas);

    cout << endl;

    if (todasAfundadas(&defensor->embarcacoes)){
        return true;
    }

    pressionarEnter();

    return false;
}


/* =========================================================
   TROCA DE JOGADOR
   ========================================================= */
void mensagemTrocaJogador(string jogador){
    limparTela();

    cout << "========================================" << endl;
    cout << "         FIM DO TURNO DE " << jogador     << endl;
    cout << "========================================" << endl;

    cout << endl;

    cout << "Passe o computador para o proximo jogador." << endl;

    pressionarEnter();
}


/* =========================================================
   JOGAR
   ========================================================= */
void iniciarJogo(){
    limparTela();

    cout << "========================================" << endl;
    cout << "           CONFIGURACAO DO JOGO" << endl;
    cout << "========================================" << endl;

    int linhas = 10;
    int colunas = 10;

    Jogador jogador1;
    Jogador jogador2;

    inicializarJogador(&jogador1, "Jogador 1", linhas, colunas);

    inicializarJogador(&jogador2, "Jogador 2", linhas, colunas);

    posicionarEmbarcacoes(&jogador1, linhas, colunas);

    mensagemTrocaJogador(jogador1.nome);

    posicionarEmbarcacoes(&jogador2, linhas, colunas);

    mensagemTrocaJogador(jogador2.nome);

    bool jogoTerminou = false;

    while (!jogoTerminou){
        if (executarTurno(&jogador1, &jogador2, linhas, colunas)){ // Condição de vitória, onde um jogador 1 afundou todas as embarcações do 2
            limparTela();

            cout << "========================================" << endl;
            cout << "              FIM DE JOGO" << endl;
            cout << "========================================" << endl;

            cout << endl;

            cout << jogador1.nome << " destruiu todas as embarcacoes!" << endl;

            cout << endl;

            cout << "VENCEDOR: " << jogador1.nome << endl;

            cout << endl;

            cout << "Parabens!" << endl;
            pressionarEnter();

            jogoTerminou = true;

            break;
        }

        mensagemTrocaJogador(jogador1.nome);

        if (executarTurno(&jogador2, &jogador1, linhas, colunas)){// Condição de vitória, onde um jogador 2 afundou todas as embarcações do 1
            limparTela();

            cout << "========================================" << endl;
            cout << "              FIM DE JOGO" << endl;
            cout << "========================================" << endl;

            cout << endl;

            cout << jogador2.nome << " destruiu todas as embarcacoes!" << endl;

            cout << endl;

            cout << "VENCEDOR: " << jogador2.nome << endl;

            cout << endl;

            cout << "Parabens!" << endl;
            pressionarEnter();

            jogoTerminou = true;

            break;
        }

        mensagemTrocaJogador(jogador2.nome);
    }

    liberarJogador(&jogador1, linhas);

    liberarJogador(&jogador2, linhas);

    pressionarEnter();
}

/* =========================================================
   MAIN
   ========================================================= */
int main(){
    srand((unsigned)time(NULL));

    int opcao;

    do{
        limparTela();

        cout << "========================================" << endl;
        cout << "            BATALHA NAVAL" << endl;
        cout << "========================================" << endl;

        cout << endl;

        cout << "1 - Novo jogo" << endl;
        cout << "2 - Sobre/Regras" << endl;
        cout << "3 - Sair" << endl;

        cout << endl;
        cout << "Escolha: ";
        cin >> opcao;

        if (opcao == 1){
            iniciarJogo();
        }
        else if (opcao == 2){
            mostrarInstrucoes();
        }
        else if (opcao == 3){
            cout << endl;
            cout << "Saindo..." << endl;
        }
        else{
            cout << endl;
            cout << "Opcao invalida!" << endl;

            pressionarEnter();
        }

    } while (opcao != 3);

    return 0;
}
