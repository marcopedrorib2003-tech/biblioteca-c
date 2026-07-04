#include <stdio.h>
#include <locale.h>
#include <string.h>


//Declarei a constante Tamanho do Acervo, que será a quantidade total de livros na biblioteca.
#define TAMANHO_ACERVO 20  

//Criei também a estrutura livro, com os campos necessários.

struct livro
{
int cod;
char titulo[50]; 
char autor[30];
char area[30];
int ano;
char editora[30];
};
    // Declarei uma função para limpar o buffer, para limpar o buffer depois da função scanf para evitar possíveis erros.
    void limpar_buffer();

    // Já a função remover  linha limpa o \WWWWWWWn que a função fgets() deixa depois de executada.
    void remover_novalinha(char str[]);

    // Declarei também as funções que serão chamadas dentro da função main e executar cada função da biblioteca para o usuário. 
    // Passando por valor e parâmetros o array de struct acervo[] e a variável num_livros criada dentro do main para armazenar a quantidade total de livros cadastrados.
    void cadastrarLivros(struct livro acervo[], int *num_livros);
    void imprimirLivros(struct livro acervo[], int num_livros);
    void pesquisarLivros(struct livro acervo[], int num_livros);
    void ordenarLivros(struct livro acervo[], int num_livros);
   

int main(){
    setlocale(LC_ALL, "Portuguese"); 

    //Declarei um vetor de struct do tipo livro chamada acervo com índices da constante TAMANHO_ACERVO 20.
    struct livro acervo[TAMANHO_ACERVO];

    int res; //Variável para receber a resposta do usuário.

    int num_livros = 0; //Variável para armazenar a quantidade de livros da biblioteca.

    do{
        printf("\n\n======Bem Vindo à Biblioteca!======\n\n");
        printf("Escolha uma das opções para continuar:\n");
        printf("-------------------------------------------------\n");
        printf("[1] Cadastrar Livros.                           |\n");
        printf("[2] Imprimir Livros.                            |\n");
        printf("[3] Pesquisar livro por código.                 |\n");
        printf("[4] Ordenar livro por ano de publicação.        |\n");
        printf("[5] Sair.                                       |\n");
        printf("-------------------------------------------------\n");
        printf("Opção:");
        scanf("%d", &res);

        // Chamando a função limpar_buffer(), para limpar o espaço deixado pelo usuário(criada fora do main).
        limpar_buffer();

        // Função switch case, para deixar o código mais limpo e organizado para chamar as funções de acordo com a escolha do usuário.
        switch(res){
            case 1 : cadastrarLivros(acervo, &num_livros);
              break; // break para encerrar o case e impedir que o próximo execute sem que o usuário escolha.
            case 2:
             imprimirLivros(acervo, num_livros);
             printf("\nPressione ENTER para voltar ao menu...");
             getchar(); // Após a função chamada for executada, o usuario tem a opção de apertar ENTER e voltar para o menu, o getchar() lê o enter digitado e encerra o case, voltando para o menu.
              break;
            case 3: pesquisarLivros(acervo, num_livros);
              break;
            case 4: ordenarLivros(acervo, num_livros);
              break;
            case 5:
             printf("\nSaindo...\n"); // Se o usuário digitar "5", não irá executar nenhuma função, apenas imprimirá a mensagem "Saindo..." para o usuário e o programa termina, saindo do case e do laço do-while.
              break;
            default: // Caso nenhuma das opções do usuário for de 1 a 5 imprimirá para o usuário de opção invalida e encerrando o case mas continuando dentro do laço do-while, voltando para o menu. 
             printf("\nOpção inválida. Tente novamente.\n");
            break;
        }

    }while(res != 5);

    return 0;
}


 //Criando a função para limpar o buffer e substituir o fflush, pois no vs code essa função não funciona como o esperado.
 void limpar_buffer(){
  int c;
  while((c = getchar()) != '\n' && c != EOF){} //Esse laço while, lê cada caracactere com getchar() até encontrar o enter no buffer, parando e destacando os caracteres antes do ENTER.

 }


//A função utiliza strcspn(str, "\n") para encontrar o índice do primeiro caractere \n na string str. 
//Se ele for encontrado, essa posição recebe o terminador nulo (\0).
 void remover_novalinha(char str[]){
    str[strcspn(str, "\n")] = 0;
 }


//Criada a função para cadastrar os livros, o acervo[] decai para ponteiro (altera o original). num_livros é variável comum,
// então usamos ponteiro para atualizar seu valor fora da função.
void cadastrarLivros(struct livro acervo[], int *num_livros){
  int cont, quantidade;

  printf("Quantos livros deseja cadastrar?"); //Perguntar para o usuário quantos livros ele deseja cadastrar.
  scanf("%d", &quantidade);//Armazenar o valor digitado em uma variáveis para saber quantas vezes o laço for vai se repetir.

  limpar_buffer();//Limpar o ENTER que sobrou.

    //Laço para cadastrar cada livro. Repete de acordo com a quantidade pedida
    //pelo usuário, mas também verifica se ainda há espaço no acervo.
    for(cont = 0; cont < quantidade && (*num_livros) < TAMANHO_ACERVO; cont++){

    int idx = *num_livros; //Variável local criada para armazenar o índice do array onde o NOVO livro será inserido.

        printf("\n---- %d LIVRO ----\n", idx + 1);

        printf("Insira o Título: ");
        fgets(acervo[idx].titulo, 50, stdin);  //Usei fgets() para ler string completa com espaços e armazenar no array struct livro acervo[idx], diretamente no campo titulo.
        remover_novalinha(acervo[idx].titulo); //Função remover_linha chamada para remover o enter deixado pelo fgets(), que le todos os caracteres incluindo \n, uma nova linha.

        printf("\nInsira o código:");
        scanf("%d", &acervo[idx].cod); //Usei a função scanf para ler os valores inteiros e armazenar no array struct livro acervo[idx], diretamente na posição cod.

        limpar_buffer(); //A função limpar_buffer é chamada para limpar o enter que usuário digitou, deixado pelo scanf.

        printf("\nInsira o Autor: ");
        fgets(acervo[idx].autor, 30, stdin);
        remover_novalinha(acervo[idx].autor);

        
        printf("\nInsira a Area:");
        fgets(acervo[idx].area, 30, stdin);
        remover_novalinha(acervo[idx].area);


        printf("\nInsira o ano:");
        scanf("%d", &acervo[idx].ano);
        limpar_buffer();

        printf("\nInsira a editora:");
        fgets(acervo[idx].editora, 30, stdin);
        remover_novalinha(acervo[idx].editora);

        (*num_livros)++; // Nessa parte é utilizado o ponteriro para mudar o valor da variavel num_livros dentro do main
                         //contando a quantidade de livros cadastrados.

    }

}

// Chamando a função imprmirLivros passando pro parametros sem utilizar ponteiro no acervo por ser um array.
// E a variavel num_livros também passada por valor, não sendo alterada diretamente dentro da função main.
void imprimirLivros(struct livro acervo[], int num_livros){ 

    int cont; //Criei a variável contadora para utilizar no laço de repetição for.


    // Usei o laço condicional if para imprimir ao usuário a mensagem "Nenhum livro foi cadastrado",
    // caso nehum livro foi cadastrado.
    if(num_livros == 0){ 
        printf("Nenhum Livro foi cadastrado.\n");
        return;
    }
    
    // Imprimir na tela a quantidade de livros cadastrados.
    printf("\n--- Acervo (%d Livros) ---\n", num_livros);

    // Usei o laço de repetição for para imprimir na tela os livros cadastrados usando o especificador correto
    //dentro de printf(). Enquanto a variável cont for menor que num_livros(quantidade de livros cadatrados).
    for(cont = 0; cont < num_livros; cont++){

        printf("\n|--- Livro %d ---|\n", cont + 1);
        printf(" Código: %d\n", acervo[cont].cod);
        printf(" Título: %s\n", acervo[cont].titulo);
        printf(" Autor: %s\n", acervo[cont].autor);
        printf(" Área: %s\n", acervo[cont].area);
        printf(" Ano: %d\n", acervo[cont].ano);
        printf(" Editora: %s\n", acervo[cont].editora);
    }
}


//Criando a função pesquisar_livros, passando por valor o array de struct acervo[] e a variável num_livros.
void pesquisarLivros(struct livro acervo[], int num_livros){
    int val; // Variável val declarada para armazenar o codigo inserido pelo usuário.
    int cont; // Variável contadora para ser usada no laço de repetição for.
    int encontrado = 0; // Variável encontrado para armazenar a quantidade de livros encontrados na pesquisa.
    
    // Se caso a variável num_livos for igual a 0, irá imprimir na tela a mensagem "Nenhum livro cadastrado para a pesquisa".
    if(num_livros == 0){
        printf("\nNenhum livro cadastrado para pesquisa.\n");
        
        return;
    }


    // Caso tenha livros cadastrados na variável num_livros, irá pedri ara o usuário inserio o codigo do livro que deseja pesquisar.
    printf("Insira o código do livro que deseja pesquisar:");
    scanf("%d", &val); // O código digitado pelo usuário sera armazenado na variável val.

    limpar_buffer();


    // Laço for usado com a variável cont, para percorrer a quantidade de livros cadastrados.
   for(cont = 0; cont < num_livros; cont++){
       if(acervo[cont].cod == val){ // Se o código digitado for igual ao array acervo[cont] na pocição da variável cod, a função será executada.
            printf("\n==== Livro encontrado ====\n");  
            printf(" Código: %d\n", acervo[cont].cod);
            printf(" Título: %s\n", acervo[cont].titulo);
            printf(" Autor: %s\n", acervo[cont].autor);
            printf(" Área: %s\n", acervo[cont].area);
            printf(" Ano: %d\n", acervo[cont].ano);
            printf(" Editora: %s\n", acervo[cont].editora);   
            
            encontrado = 1; // A variável encontrado recebe 1 caso o laço condicional if for verdadeiro.
            break; // break para interromper e sair imediatamente do laço assim que o livro for encontrado.
       }
   }
     // Se a variável encontrado for igual a 0, o programa irá iformar ao usuário o codigo pesquisado não foi encontrado.
    if(encontrado == 0){
        printf("\nNenhum livro com o código %d foi encontrado.\n", val);
    }
    
    printf("Pressione Enter para voltar ao menu...");
    getchar(); //Getchar para ler o enter que o usuário digitou e encerrar a função perquisar_Livros.
}


// Criando a função ordenar livros, para ordenar os livros de acordo com o ano de lançamento,
//passando por valor a o array de struct acervo[] e a variável num_livros.
void ordenarLivros(struct livro acervo[], int num_livros){
    int i, j;
    struct livro aux;

     // Se ainda não houver ao menos dois livros cadastrados no sistema, não será possível realizar a ordenação, e uma mensagem será exibida ao usuário.
    if(num_livros < 2){
        printf("\nSão necessários no mínimo 2 livros para ser ordenados.\n");
        printf("\nPressione ENTER para voltar para o menu.\n");
        getchar(); // grtchar() para ler o ENTER e encerrar a função.

        return;
    }
    // Criando o algoritmo bunlesort, que percorre os indices do acervo[] com dois laços de repetição for, laço condicional if, executando a ordenação se a posição de indice ano anterior for maior
    // que a próxima posição, fazendo a ordenação de indice do array de struct.
    for(i = 1; i < num_livros; i++){
        for(j = 0; j < num_livros - 1; j++){
            if(acervo[j].ano > acervo[j + 1].ano){
                aux = acervo[j];
                acervo[j] = acervo[j + 1];
                acervo[j + 1] = aux;
            }
        }
    }
    
    
    printf("\nLivros Ordenados de acordo com o ano de publicação:\n");
    // Laço de repetição for para imprimir os livros (num_livros), ordenados após o algoritmo bublesort.
    for(i = 0; i < num_livros; i++){
        printf("\n|--- Livro %d ---|\n", i + 1);
        printf(" Código: %d\n", acervo[i].cod);
        printf(" Título: %s\n", acervo[i].titulo);
        printf(" Autor: %s\n", acervo[i].autor);
        printf(" Área: %s\n", acervo[i].area);
        printf(" Ano: %d\n", acervo[i].ano);
        printf(" Editora: %s\n", acervo[i].editora);
    }
    printf("\nPressione ENTER para voltar para o menu.");
    getchar();
}

