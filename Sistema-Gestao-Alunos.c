#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct para armazenar dados dos alunos
struct Aluno
{
    char nome[50][50];         // Até 50 alunos, cada nome com até 50 caracteres
    int idade[50], matricula[50];  // Idade e matrícula de cada aluno
    char cpf[50][12];          // CPF de cada aluno (11 dígitos + '\0')
    char telefone[50][9];      // Telefone (8 dígitos + '\0')
    char endereco[50][80];     // Endereço do aluno
    char bairro[50][30];       // Bairro do aluno
    int numeroCasa[50];        // Número da casa
    float notas1[50], notas2[50], notas3[50]; // Três notas para cada aluno
};

// Define uma struct para armazenar notas das matérias
struct Materias
{
    float portugues[50];
    float matematica[50];
    float Biologia[50];
    float Fisica[50];
    float Quimica[50];
    float Historia[50];
    float Geografia[50];
    float Filosofia[50];
    float Sociologia[50];
    float Arte[50];
    float EducacaoFisica[50];
    float Ingles[50];
    
};

int main() {

    // Declaração das funções que serão usadas (protótipos)
    int CadastrarAlunos(int totalAluno, int *receber_novo_total_alunos, int sair, struct Aluno *aluno);
    void CaluclarMedia(char buscarNome[50], float CalcularMedia[50], int *receber_novo_total_alunos,int Nome_encontrou,int sair,struct Materias *materias, struct Aluno *aluno);
    void ListarAlunos(int *receber_novo_total_alunos, int sair, struct Aluno *aluno);
    float BuscarAluno(char buscarNome[50],int *receber_novo_total_alunos, int Nome_encontrou, int sair,float receber_notas, struct Aluno *aluno, struct Materias *materias);
    
    float CalcularMedia[50] = {0};    // Vetor para armazenar médias dos alunos (inicializado com 0)
    int escolhaMenu, sair, i;
    char buscarNome[50];              // Para guardar o nome do aluno a ser buscado
    int totalAluno = 0;               // Contador total de alunos cadastrados na sessão
    int Nome_encontrou = 0;           // Flag para indicar se o aluno foi encontrado
    int receber_total_alunos = 0;     // Variável para receber quantidade cadastrada na função
    int receber_novo_total_alunos = 0; // Contador atualizado do total de alunos cadastrados
    float receber_notas = 0;          // Para receber notas calculadas
    float receber_nova_nota = 0;      // Variável auxiliar para receber nota nova
    
    struct Aluno aluno;               // Instância da struct Aluno
    struct Materias materias = {0};  // Instância da struct Materias, inicializada com zeros

    #define MAX_TOTAL 50             // Constante para limitar o máximo de alunos

    // Loop principal do menu enquanto a opção "sair" não for selecionada (sair != 5)
    while(sair != 5)
    {

        // Exibe o menu para o usuário
        printf("============================================MENU====================================================\n\n");
        printf(" 1. CADASTRAR ALUNO \n");
        printf(" 2. CADASTRAR MÉDIA \n");
        printf(" 3. LISTAR ALUNOS \n");
        printf(" 4. BUSCAR ALUNO \n");
        printf(" 5. SAIR \n");
        scanf("%d", &escolhaMenu);  // Lê a opção escolhida

        // Se a opção for 1, chama função para cadastrar alunos
        if(escolhaMenu == 1)
        {
            // Função retorna quantos alunos foram cadastrados nesta chamada
            receber_total_alunos = CadastrarAlunos(totalAluno,&receber_novo_total_alunos, sair, &aluno);
            // Atualiza o total acumulado de alunos cadastrados
            receber_novo_total_alunos += receber_total_alunos;
        }

        // Se a opção for 2, chama função para calcular média do aluno
        if(escolhaMenu == 2)
        {
            CaluclarMedia( buscarNome, CalcularMedia, &receber_novo_total_alunos, Nome_encontrou, sair, &materias, &aluno);
        }

        // Se a opção for 3, chama função para listar alunos cadastrados
        if(escolhaMenu == 3)
        {
            ListarAlunos(&receber_novo_total_alunos, sair, &aluno);
        }

        // Se a opção for 4, chama função para buscar aluno pelo nome
        if(escolhaMenu == 4)
        {
            receber_nova_nota = BuscarAluno( buscarNome, &receber_novo_total_alunos,  Nome_encontrou,  sair, receber_notas, &aluno,  &materias);
            receber_notas = receber_nova_nota;
            printf(" 2 retorno total de aluno %d\n", receber_novo_total_alunos);
        }

        // Se a opção for 5, programa vai encerrar o loop e sair
        if(escolhaMenu == 5)
        {
            sair = 5;
        }

        // Se a opção digitada não for nenhuma válida, mostra mensagem de erro
        if(escolhaMenu != 1 && escolhaMenu != 2 && escolhaMenu != 3 && escolhaMenu != 4 && escolhaMenu != 5)
        {
            printf("não existe essa opcação no menu\n");
        }
    }

    return 0; // Finaliza o programa
}


int CadastrarAlunos(int totalAluno, int *receber_novo_total_alunos, int sair, struct Aluno *aluno)
{
    int minimo = 1360;
    int maximo = 99999;

    printf("============================================CADASTRAR ALUNO====================================================\n\n");
    
    // Começa o loop de cadastro a partir do índice atual de alunos já cadastrados (*receber_novo_total_alunos)
    // até o limite máximo definido por MAX_TOTAL (50)
    for (int i = *receber_novo_total_alunos; i < MAX_TOTAL; i++)
    {
        printf("Digite o nome do aluno:\n");
        
        while(getchar() != '\n');  // Limpa o buffer de entrada para evitar leitura incorreta

        // Lê o nome do aluno com fgets (para permitir espaços) e remove o '\n' final
        fgets(aluno->nome[i],50, stdin);
        aluno->nome[i][strcspn(aluno->nome[i], "\n")] = 0;
    
        printf("Digite a idade do aluno:\n");
        scanf("%d", &aluno->idade[i]);
        while(getchar() != '\n');  // Limpa buffer

        printf("Digite o Cpf do aluno:\n");
        scanf("%s", aluno->cpf[i]);
        while(getchar() != '\n');  // Limpa buffer

        // Validação do CPF: deve ter exatamente 11 caracteres
        while(strlen(aluno->cpf[i]) != 11)
        {
            printf("CPF inválido: o CPF deve conter no máximo 11 dígitos.\n");
            scanf("%s", aluno->cpf[i]);
            while(getchar() != '\n');
        }

        printf("Digite o número de telefone do aluno: \n");
        scanf("%s", aluno->telefone[i]);
        while(getchar() != '\n');

        // Validação do telefone: deve ter exatamente 10 caracteres
        while(strlen(aluno->telefone[i]) != 10)
        {
            printf("Telefone inválido: o Telefone deve conter no máximo 10 dígitos.\n");
            scanf("%s", aluno->telefone[i]);
            while(getchar() != '\n');
        }

        printf("Digite o endereço do aluno:\n");
        fgets(aluno->endereco[i],50, stdin);
        aluno->endereco[i][strcspn(aluno->endereco[i], "\n")] = 0;

        printf("Digite o bairro do aluno: \n");
        fgets(aluno->bairro[i],50, stdin);
        aluno->bairro[i][strcspn(aluno->bairro[i], "\n")] = 0;

        printf("Digite o número da casa do aluno: \n");
        scanf("%d", &aluno->numeroCasa[i]);
        while(getchar() != '\n');

        // Gera uma matrícula aleatória entre 1360 e 99999
        aluno->matricula[i]= minimo + rand() % (maximo - minimo + 1);
    
        totalAluno += 1;  // Incrementa a quantidade de alunos cadastrados nesta execução da função
    
        // Verifica se atingiu o máximo de alunos cadastrados (MAX_TOTAL)
        if(totalAluno > MAX_TOTAL)
        {
            printf("Atingiu o máximo de cadastro\n");
        }
        else
        {
            printf("Aluno Cadastrado com sucesso\n"); 
        }
    
        // Pergunta se o usuário quer continuar cadastrando (1) ou sair (0)
        printf("(1)- Continuar\n");
        printf("(0)-  Sair\n");
        scanf("%d", &sair);

        // Garante que a entrada para sair ou continuar seja válida (0 ou 1)
        while(sair != 0 && sair != 1)
        {
            scanf("%d", &sair);
        }
    
        // Se o usuário optar por sair, retorna o total de alunos cadastrados e interrompe o loop
        if(sair == 0){
            return totalAluno; 
            break; // break aqui é redundante, pois o return já sai da função
        }
    }
}

void CaluclarMedia(char buscarNome[50], float CalcularMedia[50], int *receber_novo_total_alunos, int Nome_encontrou, int sair, struct Materias *materias, struct Aluno *aluno)
{
    // Nomes das disciplinas (começa em índice 1 para coincidir com as opções do menu)
    const char MATERIAS[13][30] = {
        "", "Português", "Matemática", "Biologia", "Física", "Química",
        "História", "Geografia", "Filosofia", "Sociologia", "Arte", "Educação Física ", "Inglês"
    };
    
    int escolher_materia = 0;

    printf("============================================CADASTRAR MÉDIA DO ALUNO====================================================\n\n");

    // Laço que permite calcular médias para vários alunos enquanto o usuário quiser continuar
    for (int i = 0; i < MAX_TOTAL; i++)
    {
        // Solicita o nome do aluno
        printf("Digite o nome do aluno:\n");
        while(getchar() != '\n');  // Limpa buffer
        fgets(buscarNome, 50, stdin);
        buscarNome[strcspn(buscarNome, "\n")] = 0;  // Remove '\n'

        // Loop para buscar o nome entre os alunos cadastrados
        for (i = 0; i < *receber_novo_total_alunos; i++)
        {
            if (strcmp(aluno->nome[i], buscarNome) == 0)  // Comparação de nomes
            {
                Nome_encontrou = 1;

                // Exibe opções de matérias
                for (int j = 1; j <= 12; j++)
                {
                    printf("%d-  %s\n", j, MATERIAS[j]);
                }

                // Usuário escolhe a matéria
                printf("Escolha a Matéria:\n");
                scanf("%d", &escolher_materia);

                // Validação da entrada
                while (escolher_materia == 0 || escolher_materia > 12)
                {
                    printf("Escolha inválida. Tente novamente:\n");
                    scanf("%d", &escolher_materia);
                }

                // Entrada das três notas
                printf("Digite a primeira nota do aluno: %s\n", aluno->nome[i]);
                scanf("%f", &aluno->notas1[i]);

                printf("Digite a segunda nota do aluno: %s\n", aluno->nome[i]);
                scanf("%f", &aluno->notas2[i]);

                printf("Digite a terceira nota do aluno: %s\n", aluno->nome[i]);
                scanf("%f", &aluno->notas3[i]);

                // Cálculo da média
                CalcularMedia[i] = (aluno->notas1[i] + aluno->notas2[i] + aluno->notas3[i]) / 3;

                // Armazena a média na matéria escolhida
                switch (escolher_materia)
                {
                    case 1:  materias->portugues[i] = CalcularMedia[i]; break;
                    case 2:  materias->matematica[i] = CalcularMedia[i]; break;
                    case 3:  materias->Biologia[i] = CalcularMedia[i]; break;
                    case 4:  materias->Fisica[i] = CalcularMedia[i]; break;
                    case 5:  materias->Quimica[i] = CalcularMedia[i]; break;
                    case 6:  materias->Historia[i] = CalcularMedia[i]; break;
                    case 7:  materias->Geografia[i] = CalcularMedia[i]; break;
                    case 8:  materias->Filosofia[i] = CalcularMedia[i]; break;
                    case 9:  materias->Sociologia[i] = CalcularMedia[i]; break;
                    case 10: materias->Arte[i] = CalcularMedia[i]; break;
                    case 11: materias->EducacaoFisica[i] = CalcularMedia[i]; break;
                    case 12: materias->Ingles[i] = CalcularMedia[i]; break;
                }

                // Exibe o resultado com base na média
                if (CalcularMedia[i] >= 4 && CalcularMedia[i] < 6)
                {
                    printf("Aluno %s ficou de Recuperação com a nota %.2f\n", aluno->nome[i], CalcularMedia[i]);
                }
                else if (CalcularMedia[i] < 4)
                {
                    printf("Aluno %s ficou Reprovado com a nota %.2f\n", aluno->nome[i], CalcularMedia[i]);
                }
                else
                {
                    printf("Aluno %s ficou Aprovado com a nota %.2f\n", aluno->nome[i], CalcularMedia[i]);
                }
            }
        }

        // Caso nenhum aluno tenha sido encontrado
        if (Nome_encontrou == 0)
        {
            printf("Aluno não encontrado\n");
        }

        // Pergunta se o usuário quer continuar
        printf("(1)- Continuar cadastrando\n");
        printf("(0)- Sair\n");
        scanf("%d", &sair);

        while (sair != 0 && sair != 1)
        {
            scanf("%d", &sair);
        }

        if (sair == 0)
        {
            break;
        }
    }
}



// Função para listar os alunos cadastrados
void ListarAlunos(int *receber_novo_total_alunos, int sair, struct Aluno *aluno)
{
    // Título da seção
    printf("=============================================LISTA DE ALUNOS=================================================\n\n");

     // Caso não haja alunos cadastrados, exibe mensagem
    if(*receber_novo_total_alunos == 0)
    {
        printf("Lista de alunos vazia!!\n");
    }


    // Percorre todos os alunos cadastrados, usando o total passado por ponteiro
    for(int i = 0; i < *receber_novo_total_alunos; i++)
    {
        // Exibe o número sequencial do aluno na lista
        printf(" Aluno: %d\n", i + 1);

        // Exibe o nome do aluno
        printf(" Nome: %s\n", aluno->nome[i]);

        // Exibe a idade
        printf(" Idade: %d\n",  aluno->idade[i]);

        // Exibe o CPF formatado como 000.000.000-00
        printf(" Cpf: %.*s.%.*s.%.*s-%s \n",
               3, &aluno->cpf[i][0],   // primeiros 3 dígitos
               3, &aluno->cpf[i][3],   // próximos 3
               3, &aluno->cpf[i][6],   // próximos 3
               &aluno->cpf[i][9]);     // últimos 2 (com hífen)

        // Exibe o telefone formatado como (XX) XXXX-XXXX
        printf(" Telefone: (%c%c) %.*s-%s \n",
               aluno->telefone[i][0], aluno->telefone[i][1], // DDD
               4, &aluno->telefone[i][2],                   // primeiros 4 dígitos
               &aluno->telefone[i][6]);                     // últimos 4 dígitos

        // Exibe o endereço completo
        printf(" Endereço: %s\n", aluno->endereco[i]);
        printf(" Bairro: %s\n",  aluno->bairro[i]);

        // Número da casa do aluno
        printf(" Numero da Casa: %d\n",  aluno->numeroCasa[i]);

        // Número de matrícula gerado
        printf(" Matricula: %d\n\n",  aluno->matricula[i]);                
    }

    // Opção para o usuário sair após visualizar a lista
    printf("\n\n");
    printf("(0)- Sair\n");
    scanf("%d", &sair);

    // Garante que o usuário digite 0 para sair
    while(sair != 0)
    {
        scanf("%d", &sair);
    }  
}


float BuscarAluno(char buscarNome[50],int *receber_novo_total_alunos, int Nome_encontrou, int sair, float receber_notas, struct Aluno *aluno, struct Materias *materias)
{
     float editarAluno(int i ,struct Aluno *aluno, struct Materias *materias);
     float adicionarNotas( int i, struct Aluno *aluno);
     void RemoverAluno(struct Aluno *aluno, struct Materias *materias,  int *receber_novo_total_alunos, int i );
    
     const char MATERIAS[13][30] = {"","Português","Matemática","Biologia","Física","Química","História","Geografia","Filosofia","Sociologia","Arte","Educação Física ","Inglês"};
     int escolher_materia = 0;
     int opcao = 0;
     int receber_novo_total_de_alunos = 0;
     #define EPSILON 0.001

      printf("=================================BUSCAR ALUNO============================================\n\n");
      for(int x = 0; x < MAX_TOTAL; x++)
      {

           printf("Digite o nome do aluno:\n");
          scanf("%49s", buscarNome);

          for(int i = 0; i < *receber_novo_total_alunos; i++)
          {

              if(strcmp(aluno->nome[i], buscarNome) == 0)
              {
                  Nome_encontrou = 1;
                  printf(" Aluno:\n");
                  printf(" Nome: %s\n", aluno->nome[i]);
                  printf(" Idade: %d\n",  aluno->idade[i]);
                  printf(" Cpf: %.*s.%.*s.%.*s-%s \n",3, &aluno->cpf[i][0],3, &aluno->cpf[i][3],3, &aluno->cpf[i][6], &aluno->cpf[i][9]);
                  printf(" Telefone: (%c%c) %.*s-%s \n",aluno->telefone[i][0],aluno->telefone[i][1],4, &aluno->telefone[i][2], &aluno->telefone[i][6]);
                  printf(" Endereço: %s\n", aluno->endereco[i]);
                  printf(" Bairro: %s\n",  aluno->bairro[i]);
                  printf(" Numero da Casa: %d\n",  aluno->numeroCasa[i]);
                  printf(" Matricula: %d\n\n",  aluno->matricula[i]);

                  printf("=================================OPÇÕES========================================\n\n");
                  printf("(1) - VER NOTAS\n");
                  printf("(2) - EDITAR INFORMAÇÕES DO ALUNO\n");
                  printf("(3) - EXCLUIR INFORMAÇÕES DO ALUNO\n");
                  scanf("%d", &opcao);

                  while(opcao != 1 && opcao != 2 && opcao != 3)
                  {
                     scanf("%d", &opcao);
                  }

                  if(opcao == 1)
                  {
                      for (int j = 1; j < 12; j++)
                       {
                           printf("%d-  %s\n",j, MATERIAS[j]);
                       }
           
                       printf("Escolhar a Materia:\n");
                       scanf("%d", &escolher_materia);
                       while(getchar() != '\n');
           
                       while(escolher_materia == 0 || escolher_materia > 12)
                       {
                           scanf("%d", &escolher_materia);
                           while(getchar() != '\n');
                       }

                            switch(escolher_materia)
                            {
                                case 1:
                                if(materias->portugues[i]  > EPSILON)
                                {
                                       printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                       printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                       printf(" Notas 3: %.2f\n", aluno->notas3[i]);
                                       if(receber_notas == 0)
                                       {
                                           printf("Media final: %.2f", materias->portugues[i]);
                                        }
                                        else
                                        {
                                            materias->portugues[i] = receber_notas;
                                            printf("Media final: %.2f", materias->portugues[i]);
                                        }      
                                }
                                    else
                                    {
                                        printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 2:
                                 if( materias->matematica[i] > EPSILON)
                                 {
                                     printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                        printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                        printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                      if(receber_notas == 0)
                                       {
                                           printf("Media final: %.2f", materias->matematica[i]);
                                       }
                                        else
                                        {
                                            materias->matematica[i] = receber_notas;
                                            printf("Media final: %.2f", materias->matematica[i]);
                                        }     
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 3:
                                if(materias->Biologia[i] > EPSILON)
                                 {
                                    printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                        printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                        printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                     if(receber_notas  == 0)
                                       {
                                           printf("Media final: %.2f", materias->Biologia[i]);
                                        }
                                        else
                                        {
                                            materias->Biologia[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Biologia[i]);
                                        }      
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    } 
                                break;
                                case 4:
                                if(materias->Fisica[i] > EPSILON)
                                 {       
                                    printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);

                                        if(receber_notas  == 0)
                                       {
                                           printf("Media final: %.2f", materias->Fisica[i]);
                                        }
                                        else
                                        {
                                            materias->Fisica[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Fisica[i]);
                                        }       
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 5:
                                 if(materias->Quimica[i] > EPSILON)
                                 {              
                                   printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                    if(receber_notas  == 0)
                                       {
                                           printf("Media final: %.2f", materias->Quimica[i]);
                                        }
                                        else
                                        {
                                            materias->Quimica[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Quimica[i]);
                                        }       
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 6:
                                if(materias->Historia[i] > EPSILON)
                                 {                   
                                   printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                    if(receber_notas  == 0)
                                       {
                                           printf("Media final: %.2f", materias->Historia[i]);
                                        }
                                        else
                                        {
                                            materias->Historia[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Historia[i]);
                                        }      
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 7:
                                 if(materias->Geografia[i] > EPSILON)
                                 {                        
                                   printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                    if(receber_notas  == 0)
                                       {
                                           printf("Media final: %.2f", materias->Geografia[i]);
                                        }
                                        else
                                        {
                                            materias->Geografia[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Geografia[i]);
                                        }      
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 8:
                                  if(materias->Filosofia[i] > EPSILON)
                                 {                              
                                   printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                    if(receber_notas  == 0)
                                       {
                                           printf("Media final: %.2f", materias->Filosofia[i]);
                                        }
                                        else
                                        {
                                            materias->Filosofia[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Filosofia[i]);
                                        }     
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 9:
                                  if(materias->Sociologia[i] > EPSILON)
                                 {                                   
                                   printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                    if(receber_notas == 0)
                                       {
                                           printf("Media final: %.2f", materias->Sociologia[i]);
                                        }
                                        else
                                        {
                                            materias->Sociologia[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Sociologia[i]);
                                        }     
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 10:
                                 if(materias->Arte[i] > EPSILON)
                                 {                                        
                                   printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                    if(receber_notas  == 0)
                                       {
                                           printf("Media final: %.2f", materias->Arte[i]);
                                        }
                                        else
                                        {
                                            materias->Arte[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Arte[i]);
                                        }     
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 11:
                                  if(materias->EducacaoFisica[i] > EPSILON)
                                 {                                              
                                   printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                    if(receber_notas == 0)
                                       {
                                           printf("Media final: %.2f", materias->EducacaoFisica[i]);
                                        }
                                        else
                                        {
                                            materias->EducacaoFisica[i] = receber_notas;
                                            printf("Media final: %.2f", materias->EducacaoFisica[i]);
                                        }     
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                                case 12:
                                   if(materias->Ingles[i] > EPSILON)
                                 {                                                  
                                   printf(" Notas 1: %.2f\n",  aluno->notas1[i]);
                                      printf(" Notas 2: %.2f\n", aluno->notas2[i]);
                                      printf(" Notas 3: %.2f\n", aluno->notas3[i]);      
                                    if(receber_notas  == 0)
                                       {
                                           printf("Media final: %.2f", materias->Ingles[i]);
                                        }
                                        else
                                        {
                                            materias->Ingles[i] = receber_notas;
                                            printf("Media final: %.2f", materias->Ingles[i]);
                                        }     
                                 }
                                    else
                                    {
                                         printf("Está sem nota nesta materia\n");
                                    }
                                break;
                               
                            }
                  }

                  if(opcao == 2)
                  {  
                    receber_notas = editarAluno( i ,  aluno, materias);
                  }

                  if(opcao == 3)
                  {
                      RemoverAluno(aluno, materias, receber_novo_total_alunos, i);
                      printf("1 receber total de aluno %d\n", *receber_novo_total_alunos);
                  }
                  
              }
          }

            if(Nome_encontrou == 0)
            {
                printf("Aluno não encontrado\n");
            }
              
            printf("\n\n");
            printf("(1)- Continuar\n");
            printf("(2)- Sair\n");
            scanf("%d", &sair);

              while(sair != 1 && sair != 2)
              {
                scanf("%d", &sair);
              }

              if(sair == 2){return receber_notas;}

      }

}

float editarAluno(int i ,struct Aluno *aluno, struct Materias *materias)//função de editar aluno
{
  // Protótipo da função que permite adicionar notas a um aluno
float adicionarNotas(int i, struct Aluno *aluno);

// Declaração e inicialização de variáveis locais para controle das opções
int editar_inf = 0;                   // Opção para editar informação do aluno (ex: nome, idade)
int editar_materias_ou_notas = 0;    // Opção para escolher entre editar dados do aluno ou notas
int sair = 0;                        // Controle para sair do menu (ainda não usado aqui)

const char MATERIAS[13][30] = {      // Lista de matérias disponíveis (índice 0 vazio para facilitar o uso de índices de 1 a 12)
    "", "Português", "Matemática", "Biologia", "Física", "Química", 
    "História", "Geografia", "Filosofia", "Sociologia", "Arte", 
    "Educação Física ", "Inglês"
};

int escolher_materia = 0;            // Variável para armazenar a matéria escolhida para edição
int escolher_nota = 0;               // Variável para armazenar a nota específica a editar (ex: 1ª, 2ª, 3ª nota)
int notas_editadas = 0;              // Flag para indicar se alguma nota foi alterada
float receber_notas = 0;             // Variável para armazenar valor da nota recebida do usuário

// Exibe menu para o usuário escolher entre editar informações pessoais ou notas do aluno
printf("(1)- Informações do aluno\n");
printf("(2)- Notas do aluno\n");

// Lê a opção do usuário
scanf("%d", &editar_materias_ou_notas);

// Validação da opção: enquanto a opção for diferente de 1 e 2, continua pedindo para o usuário digitar
while(editar_materias_ou_notas != 1 && editar_materias_ou_notas != 2)
{
     scanf("%d", &editar_materias_ou_notas);
}


  while(sair == 0)
  {
    if(editar_materias_ou_notas == 1)  // Se a opção escolhida for editar informações pessoais do aluno
{
    // Exibe os dados atuais do aluno para o usuário escolher o que quer editar
    printf("(1)- Nome: %s\n", aluno->nome[i]);
    printf("(2)- Idade: %d\n",  aluno->idade[i]);
    printf("(3) Cpf: %.*s.%.*s.%.*s-%s \n", 3, &aluno->cpf[i][0], 3, &aluno->cpf[i][3], 3, &aluno->cpf[i][6], &aluno->cpf[i][9]);
    printf("(4)- Telefone: (%c%c) %.*s-%s \n", aluno->telefone[i][0], aluno->telefone[i][1], 4, &aluno->telefone[i][2], &aluno->telefone[i][6]);
    printf("(5)- Endereço: %s\n", aluno->endereco[i]);
    printf("(6)- Bairro: %s\n",  aluno->bairro[i]);
    printf("(7)- Numero da Casa: %d\n",  aluno->numeroCasa[i]);

    // Lê a escolha do usuário para qual dado quer editar
    scanf("%d", &editar_inf);
    // Limpa o buffer do teclado (descarta o caractere '\n' remanescente)
    while(getchar() != '\n');

    // Enquanto a opção digitada for inválida (menor que 1 ou maior que 7), pede novamente
    while(editar_inf == 0 || editar_inf > 7)
    {
        scanf("%d", &editar_inf);
        while(getchar() != '\n');
    }

    // Verifica qual informação o usuário quer editar
    switch(editar_inf)
    {
        case 1: // Editar nome
            printf("Digite um novo Nome\n");
            // Lê uma linha de texto com o nome (inclui espaços)
            fgets(aluno->nome[i], 50, stdin);
            // Remove o caractere '\n' do final, se existir
            aluno->nome[i][strcspn(aluno->nome[i], "\n")] = 0;
            notas_editadas = 1;  // Marca que houve alteração
            break;

        case 2: // Editar idade
            printf("Digite uma nova Idade\n");
            scanf("%d", &aluno->idade[i]);
            notas_editadas = 1;
            break;

        case 3: // Editar CPF
            printf("Digite um novo Cpf\n");
            scanf("%s", aluno->cpf[i]);
            // Valida o CPF: deve conter exatamente 11 caracteres
            while(strlen(aluno->cpf[i]) != 11)
            {
                printf("CPF inválido: o CPF deve conter no máximo 11 dígitos.\n");
                scanf("%s", aluno->cpf[i]);
            }
            notas_editadas = 1;
            break;

        case 4: // Editar telefone
            printf("Digite um novo Telefone\n");
            scanf("%s", aluno->telefone[i]);
            // Valida o telefone: deve conter exatamente 10 caracteres
            while(strlen(aluno->telefone[i]) != 10)
            {
                printf("Telefone inválido: o Telefone deve conter no máximo 10 dígitos.\n");
                // Aqui no seu código tem um pequeno erro: está lendo novamente o cpf, deveria ler o telefone
                scanf("%s", aluno->telefone[i]);
            }
            notas_editadas = 1;
            break;

        case 5: // Editar endereço
            printf("Digite um novo endereço\n");
            fgets(aluno->endereco[i], 50, stdin);
            aluno->endereco[i][strcspn(aluno->endereco[i], "\n")] = 0;
            notas_editadas = 1;
            break;

        case 6: // Editar bairro
            printf("Digite um novo Bairro\n");
            fgets(aluno->bairro[i], 50, stdin);
            aluno->bairro[i][strcspn(aluno->bairro[i], "\n")] = 0;
            notas_editadas = 1;
            break;

        case 7: // Editar número da casa
            printf("Digite um novo número da casa\n");
            scanf("%d", &aluno->numeroCasa[i]);
            notas_editadas = 1;
            break;
    }
}

if(editar_materias_ou_notas == 2)  // Verifica se o usuário escolheu a opção 2 para editar notas
{
    // Exibe a lista de matérias para o usuário escolher qual deseja editar
    for (int j = 1; j < 12; j++)
    {
        printf("%d-  %s\n", j, MATERIAS[j]);
    }
    
    // Pede para o usuário escolher a matéria para editar
    printf("Escolhar a Materia:\n");
    scanf("%d", &escolher_materia);
    
    // Enquanto o número da matéria for inválido (0 ou maior que 12), pede para digitar novamente
    while(escolher_materia == 0 || escolher_materia > 12)
    {
        scanf("%d", &escolher_materia);
    }
    
    // Avalia a matéria escolhida para executar a edição de notas
    switch(escolher_materia)
    {
        case 1:
            // Verifica se o aluno tem nota registrada em Português (maior que EPSILON)
            if(materias->portugues[i]  > EPSILON)
            {
                // Marca que as notas foram editadas
                notas_editadas = 1;
                // Chama função para adicionar/editar as notas do aluno e atualiza receber_notas
                receber_notas = adicionarNotas(i, aluno);
            }
            else
            {
                // Caso o aluno não tenha nota registrada nessa matéria
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 2:
            // Para Matemática, mesma lógica
            if(materias->matematica[i] > EPSILON)
            {
                notas_editadas = 1;
                receber_notas = adicionarNotas(i, aluno);
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 3:
            // Para Biologia
            if(materias->Biologia[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            } 
            break;
        
        case 4:
            // Para Física
            if(materias->Fisica[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 5:
            // Para Química
            if(materias->Quimica[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 6:
            // Para História
            if(materias->Historia[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 7:
            // Para Geografia
            if(materias->Geografia[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 8:
            // Repetido Geografia aqui (provável erro), deveria ser Filosofia provavelmente
            if(materias->Geografia[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 9:
            // Para Sociologia
            if(materias->Sociologia[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 10:
            // Para Arte
            if(materias->Arte[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 11:
            // Para Educação Física (note que aqui está verificando Arte de novo, parece um erro)
            if(materias->Arte[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
        
        case 12:
            // Para Inglês
            if(materias->Ingles[i] > EPSILON)
            {
                receber_notas = adicionarNotas(i, aluno);
                notas_editadas = 1;
            }
            else
            {
                printf("Está sem nota nesta materia\n");
            }
            break;
    }
}

         if(notas_editadas == 1)
         {
             printf("Informação alterada com sucesso!\n");
             notas_editadas = 0;
             return receber_notas;
         }


  }
}


float adicionarNotas(int i, struct Aluno *aluno)
{
    // Variável para armazenar a média calculada das 3 notas
    float CalcularMedia = 0;
    
    // Variável para armazenar a escolha do usuário sobre qual nota editar
    int escolher_nota;
    
    // Exibe as 3 notas atuais do aluno na posição i
    printf("(1)- Notas 1: %.2f\n", aluno->notas1[i]);
    printf("(2)- Notas 2: %.2f\n", aluno->notas2[i]);
    printf("(3) Notas 3: %.2f\n", aluno->notas3[i]);
    
    // Lê do usuário qual nota deseja editar (1, 2 ou 3)
    scanf("%d", &escolher_nota);
    
    // Valida a entrada, aceita apenas 1, 2 ou 3
    while (escolher_nota != 1 && escolher_nota != 2 && escolher_nota != 3)
    {
        scanf("%d", &escolher_nota);
    }
    
    // Caso o usuário escolha editar a primeira nota
    if (escolher_nota == 1)
    {
        printf("Digite a nota: 1\n");
        scanf("%f", &aluno->notas1[i]);  // Atualiza a nota 1 do aluno
    }
    
    // Caso o usuário escolha editar a segunda nota
    if (escolher_nota == 2)
    {
        printf("Digite a nota: 2\n");
        scanf("%f", &aluno->notas2[i]);  // Atualiza a nota 2 do aluno
    }
    
    // Caso o usuário escolha editar a terceira nota
    if (escolher_nota == 3)
    {
        printf("Digite a nota: 3\n");
        scanf("%f", &aluno->notas3[i]);  // Atualiza a nota 3 do aluno
    }
    
    // Calcula a média das três notas atualizadas
    CalcularMedia = (aluno->notas1[i] + aluno->notas2[i] + aluno->notas3[i]) / 3;
    
    // Retorna a média calculada
    return CalcularMedia;
}


void RemoverAluno(struct Aluno *aluno, struct Materias *materias, int *receber_novo_total_alunos, int i)
{
    // Percorre a partir da posição do aluno a ser removido (índice i) até o último aluno
    for (; i < *receber_novo_total_alunos; i++) 
    {
        // Move os dados do próximo aluno para a posição atual, "deslocando" os dados para a esquerda
        // Isso sobrescreve o aluno a ser removido e "puxa" os seguintes para preencher o espaço
        
        strcpy(aluno->nome[i], aluno->nome[i + 1]);          // Nome
        strcpy(aluno->cpf[i], aluno->cpf[i + 1]);            // CPF
        strcpy(aluno->telefone[i], aluno->telefone[i + 1]);  // Telefone
        strcpy(aluno->endereco[i], aluno->endereco[i + 1]);  // Endereço
        strcpy(aluno->bairro[i], aluno->bairro[i + 1]);      // Bairro
        
        aluno->idade[i] = aluno->idade[i + 1];               // Idade
        aluno->numeroCasa[i] = aluno->numeroCasa[i + 1];     // Número da casa
        
        aluno->notas1[i] = aluno->notas1[i + 1];             // Nota 1
        aluno->notas2[i] = aluno->notas2[i + 1];             // Nota 2
        aluno->notas3[i] = aluno->notas3[i + 1];             // Nota 3
        
        // Move as médias das matérias do próximo aluno para a posição atual
        materias->Arte[i] = materias->Arte[i + 1];
        materias->Biologia[i] = materias->Biologia[i + 1];
        materias->EducacaoFisica[i] = materias->EducacaoFisica[i + 1];
        materias->Filosofia[i] = materias->Filosofia[i + 1];
        materias->Fisica[i] = materias->Fisica[i + 1];
        materias->Geografia[i] = materias->Geografia[i + 1];
        materias->Historia[i] = materias->Historia[i + 1];
        materias->Ingles[i] = materias->Ingles[i + 1];
        materias->matematica[i] = materias->matematica[i + 1];
        materias->portugues[i] = materias->portugues[i + 1];
        materias->Quimica[i] = materias->Quimica[i + 1];
        materias->Sociologia[i] = materias->Sociologia[i + 1];
    }

    // Após deslocar todos os alunos à esquerda, diminui o total de alunos cadastrados
    (*receber_novo_total_alunos)--;
}
