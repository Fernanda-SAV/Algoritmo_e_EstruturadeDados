// CRUD implementado com TAD feito para a P2 da disciplina de Algoritmo e Estrutura de Dados
// Discentes: Fernanda Sousa de Assunção Vale - matrícula: 20250071607 e Luiz Ruifeng Mei - matrícula: 20240006006
#include <stdio.h>


//aq vamos usar o struct para poder
//agrupar os dados em uma so estrutura
typedef struct {

    float consumo[12]; //vamos usar o msm vetor que usamos no primeiro 
    //crud, com 12 posições destinadas aos meses do ano

} ListaConsumo; //entao criamos o tipo de dado ListaConsumo para usar no nosso cod


//agora vamos colocar uma função que vai inicializar a lista de consumo
//aqui a gnt já usa ponteiro em ListaConsumo *lista
//estamos usando pois queremos que a função possa modificar a lista original que declaramos
//em main
void inicializarLista(ListaConsumo *lista) {

    for (int i = 0; i < 12; i++) {

        lista->consumo[i] = -1;

    }
}


//agora vamos incluir a funcao de cadastrarconsumo 
//nessa funcao podemos ver tres parametros, que é a ListaConsumo *lista, o int mes e o float gasto
//estamos usando int aqui pq dessa vez preciisamos retornar uma informação

int cadastrarConsumo(ListaConsumo *lista, int mes, float gasto) {

    if (mes < 1 || mes > 12) {

        return 0;

    } else if (lista->consumo[mes - 1] != -1) {

        return 0;

    } else if (gasto < 0) {

        return 0;

    } else {

        lista->consumo[mes - 1] = gasto;

        return 1;

    }
}

//agora estamos criando a funcao de buscar consumo do mes
//nessa funcao colocamos o ponteiro da estrutura de armazenamento e o mes que queremos
//aq basta sabermos qual lista que vai ser consultada e qual mes que queremos buscar
//a gnt usa float tbm ja q o consumo pode ter casas decimais
//caso o mes n possua cadastro, vai retornar -1, bem como tbm ocorrerá caso o mes seja invalido
//assim a gnt evita o acesso a posições q nao existem no vetor
float buscarConsumo(ListaConsumo *lista, int mes) {

    if (mes < 1 || mes > 12) {

        return -1;

    } else {

        return lista->consumo[mes - 1];

    }
}

//essa funcao a seguir é a responsável por atualizar um consumo cadastrado
//aq, para atualizar um consumo a gnt garante que ele ja exista, acabamos reutilizando a funcao de busca pois
//assim a gnt verifica se o consumo existe, logo, isso significa q uma funcao do nosso TAD pode usar outra funcao do proprio TAD

int atualizarConsumo(ListaConsumo *lista, int mes, float gasto) {

    if (mes < 1 || mes > 12) {

        return 0;

    } else if (buscarConsumo(lista, mes) == -1) {

        return 0;

    } else if (gasto < 0) {

        return 0;

    } else {

        lista->consumo[mes - 1] = gasto;

        return 1;

    }
}

int main() {

    ListaConsumo lista; //agora aqui já estamos declarando a lista

    float gasto;
    float tarifa;
    float custo;

    int mes;
    int opcao;
    int continuar = 1;
    char teste;

    inicializarLista(&lista); //isso aqui ficou no lugar do for que antes era aqui dentro

    while (continuar == 1) {

        printf("\n===== CONTROLE DE CONSUMO DE ENERGIA =====\n\n");

        printf("1 - CADASTRAR CONSUMO MENSAL\n");
        printf("2 - BUSCAR CONSUMO POR MES\n");
        printf("3 - ATUALIZAR CONSUMO DO MES\n");
        printf("4 - DELETAR CONSUMO DO MES\n");
        printf("5 - CALCULAR CUSTO DO MES/ANO\n\n");
        printf("0 - SAIR\n\n");
        

        printf("O que deseja fazer? ");
        scanf("%d", &opcao);

        // SAIR
        if (opcao == 0) {
            continuar = 0;
            printf("Programa encerrado!\n");
            break;
        }

         // CREATE
        
        if (opcao == 1) {

            printf("Digite o mês (1 a 12): ");
            scanf("%d%c", &mes, &teste);

            if (teste == ',' || teste == '.') {

                printf ("Mês inválido! Tente novamente.\n");

                while (teste != '\n') {

                    scanf("%c", &teste);
                    
                }

            } else if (mes < 1 || mes > 12) {

                printf ("Mês inválido! Tente novamente.\n");

            } else if (lista.consumo[mes - 1] != -1) {

                printf ("Consumo já cadastrado para este mês! Tente novamente.\n");

            } else {
                printf ("Digite o consumo do mês em kWh: ");
                scanf ("%f%c", &gasto, &teste);

                if (teste == ',') {

                            printf ("Digite o valor com ponto!\n");

                            while (teste != '\n') {

                                scanf ("%c", &teste);

                            }

                } else if (gasto < 0) {

                    printf ("Consumo inválido! Tente novamente.\n");

                } else {
//nesse ponto aqui que modificamos a parte da funcao de caddastro, modificando como era antes no crud
//aqui a gnt envia a &lista, que é o endereço da estrutura de armazenamento, enviamos o mes informado pelo usuario e o consumo (gasto) tambem
//aqui também pedimos para a funcao retornar 1 pois assim saberemos que tivemos sucesso no cadastro
                    if (cadastrarConsumo(&lista, mes, gasto) == 1) {

                        printf("Consumo cadastrado com sucesso!\n");

                    } else {

                        printf("Não foi possível cadastrar o consumo.\n");

                    }
                }
            }
        }


        // READ

        if (opcao == 2) {

            printf("Digite o mês que deseja consultar (1 a 12): ");
            scanf("%d%c", &mes, &teste);

            if (teste == ',' || teste == '.') {

                printf ("Mês inválido! Tente novamente.\n");

                while (teste != '\n') {

                    scanf("%c", &teste);

                }

            } else if (mes < 1 || mes > 12) {

                printf ("Mês inválido! Tente novamente.\n");

            } else { //aq a gnt modificou tbm em relacao ao crud original ja q agora estamos armazenando na
                //variavek gasto o valor retornado pela funcao
                //agr o read nao precisa mais acessar diretamente o vetor

                gasto = buscarConsumo(&lista, mes);

                if (gasto != -1) {

                    printf("Consumo do mês %d: %.2f kWh\n",
                        mes, gasto);

                } else {

                    printf("Não há consumo cadastrado para esse mês.\n");

                }
            }
        }


        // UPDATE

        if (opcao == 3) {

            printf("Digite o mês que deseja atualizar (1 a 12): ");
            scanf("%d%c", &mes, &teste);

            if (teste == ',' || teste == '.') {

                printf ("Mês inválido! Tente novamente.\n");

                while (teste != '\n') {

                    scanf("%c", &teste);

                }
            
            } else if (mes < 1 || mes > 12) {

                printf ("Mês inválido! Tente novamente.\n");
            
           } else if (buscarConsumo(&lista, mes) != -1) {
//aq a gnt fez uma pequena modificacao na parte para consultar o consumo existente, pois agr
//usamos a funcao de busca em vez de acessar diretamente o vetor
                printf("Consumo atual: %.2f kWh\n", buscarConsumo(&lista, mes));

                printf("Digite o novo consumo: ");
                scanf("%f%c", &gasto, &teste);

                if (teste == ',') {

                            printf ("Digite o valor com ponto!\n");

                            while (teste != '\n') {

                                scanf ("%c", &teste);

                            }

                } else if (gasto < 0) {

                    printf ("Consumo inválido! Tente novamente.\n");
             
                } else {
//aq tbm estamos atualizando, o main() continua responsável por apresentar 
//as mensagens, enquanto a função fica responsável por modificar os dados.
                    if (atualizarConsumo(&lista, mes, gasto) == 1) {

                        printf("Consumo atualizado com sucesso!\n");

                    } else {

                        printf("Não foi possível atualizar o consumo.\n");

                    }
                }

            } else {

                printf("Nao existe consumo cadastrado para esse mes.\n");

            }
        }
        // DELETE

        if (opcao == 4) {

            printf("Digite o mês que deseja deletar (1 a 12): "); 
            scanf("%d%c", &mes, &teste);

            if (teste == ',' || teste == '.') {

                printf ("Mês inválido! Tente novamente.\n");

                while (teste != '\n') {

                    scanf("%c", &teste);

                }

            } else if (mes < 1 || mes > 12) {

                printf ("Mês inválido! Tente novamente.\n");

            } else if (lista.consumo[mes - 1] == -1) {

                printf ("Não há consumo cadastrado para esse mês.\n");

            } else {

                lista.consumo[mes - 1] = -1;
                printf ("Consumo deletado com sucesso!\n");

            }

        }

         // CALCULAR CUSTO
        //além das 4 operações do CRUD, implementamos uma funcionalidade 
        //extra que permite calcular o custo estimado da energia elétrica 
        //com base no consumo registrado e na tarifa por kWh informada pelo usuário.

        //o usuario também pode escolher entre calcular o custo de um mês específico 
        //ou o custo total de um período (de janeiro até o mês informado).
        // no calculo anual, se houver algum mês sem consumo cadastrado, 
        //o programa informa que não é possível calcular o custo total.

        if (opcao == 5) {

            custo = 0;
            int opcao5 = 0;

             printf ("Como deseja calcular o custo?\n\n");
             printf ("Opção 1: por mês.\n");
             printf ("Opção 2: por ano.\n");
             scanf ("%d", &opcao5);

             if (opcao5 == 1) {

                printf ("Digite o mês que deseja calcular (1 a 12): ");
                scanf ("%d%c", &mes, &teste);

                if (teste == ',' || teste == '.') {

                    printf ("Mês inválido! Tente novamente.\n");

                    while (teste != '\n') {

                        scanf("%c", &teste);

                    }
                } else if (mes < 1 || mes > 12) {

                    printf ("Mês inválido! Tente novamente.\n");

                } else if (lista.consumo[mes - 1] != -1) {

                    printf ("Digite o valor da tarifa por kWh: R$ ");
                    scanf ("%f%c", &tarifa, &teste);

                    if (teste == ',') {

                        printf ("Digite o valor com ponto!\n");

                        while (teste != '\n') {

                            scanf ("%c", &teste);

                        }

                    } else if (tarifa < 0) {

                        printf("Tarifa inválida! Não pode ser negativa.\n");

                    } else {

                        custo = lista.consumo[mes - 1] * tarifa;

                        printf("Consumo: %.2f kWh\n", lista.consumo[mes - 1]);
                        printf("Custo estimado: R$ %.2f\n", custo);

                    }
                } else {

                    printf ("Não há consumo cadastrado para esse mês!\n");

                }
             }
             if (opcao5 == 2) {

                //a tarifa HOJE (28/09/2026) da equatorial com impostos está R$ 1.11 por kWh
             

                int encontrado = 0;

                printf ("Em que mês você está (1 a 12)? ");
                scanf ("%d%c", &mes, &teste);

                if (teste == ',' || teste == '.') {

                    printf ("Mês inválido! Tente novamente.\n");
                    mes = 0;

                    while (teste != '\n') {

                        scanf ("%c", &teste);

                    }

                } else if (mes < 1 || mes > 12) {

                    printf ("Mês inválido! Tente novamente.\n");
                }

                if (mes >= 1 && mes <= 12) {

                    for (int i = 0; i < mes && encontrado != 1; i++) {

                        if (lista.consumo[i] == -1) {

                            printf("Existe consumo não cadastrado durante o período informado! Tente novamente.\n");
                            encontrado = 1;

                        } else {

                            custo = lista.consumo[i] + custo;
                        }
                    }

                    if (custo >= 0 && encontrado == 0) {

                        printf("Digite o valor da tarifa por kWh: R$ ");
                        scanf("%f%c", &tarifa, &teste);

                        if (teste == ',') {

                            printf("Digite o valor com ponto!\n");

                            while (teste != '\n') {
                                scanf("%c", &teste);
                            }

                        } else if (tarifa < 0) {
                            printf("Tarifa inválida! Não pode ser negativa.\n");

                        } else {

                            printf("Consumo: %.2f kWh\n", custo);
                            custo = custo * tarifa;
                            printf("Custo estimado: R$ %.2f\n", custo);

                        }
                    }
                }
            }
        }

        printf("\nDeseja continuar? (1/0): ");
        scanf("%d", &continuar);

    }

    return 0;
}