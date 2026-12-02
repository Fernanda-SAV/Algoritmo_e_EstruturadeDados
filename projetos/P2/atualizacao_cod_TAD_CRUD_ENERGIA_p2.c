// CRUD implementado com TAD feito para a P2 da disciplina de Algoritmo e Estrutura de Dados
// Discentes: Fernanda Sousa de Assunção Vale - matrícula: 20250071607 e Luiz Ruifeng Mei - matrícula: 20240006006
#include <stdio.h>
#include <math.h> //usamos isfinite para verificar se a tarifa é um numero finito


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
//adicionamos const pq a busca nao modifica os dados da lista
float buscarConsumo(const ListaConsumo *lista, int mes) {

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

//essa funcao reutiliza buscarConsumo para conferir se o mes é valido
//e se existe consumo cadastrado antes de fazer a exclusao.
//o valor -1 representa um mes sem cadastro, assim como no CRUD original.
//retornamos 0 quando nao foi possivel deletar e 1 quando deu certo.
int deletarConsumo(ListaConsumo *lista, int mes) {

    if (buscarConsumo(lista, mes) == -1) {

        return 0;

    } else {

        lista->consumo[mes - 1] = -1;

        return 1;

    }
}


//a gente usa buscarConsumo para obter o gasto do mes informado.
//usamos const porque essa funcao so consulta os dados, sem modificar a lista.
//se nao houver cadastro ou a tarifa for invalida, retornamos -1.
//caso contrario, multiplicamos o consumo em kWh pela tarifa.
float calcularCustoMensal(const ListaConsumo *lista, int mes, float tarifa) {

    float gasto = buscarConsumo(lista, mes);

    if (gasto == -1 || !isfinite(tarifa) || tarifa < 0) {

        return -1;

    } else {

        return gasto * tarifa;

    }
}


//essa funcao soma os consumos de janeiro ate o mes informado.
//reutilizamos buscarConsumo dentro do for para consultar cada mes.
//se algum mes nao possuir cadastro, retornamos -1 e interrompemos a soma.
float calcularConsumoAcumulado(const ListaConsumo *lista, int mesFinal) {

    float total = 0;

    if (mesFinal < 1 || mesFinal > 12) {

        return -1;

    }

    for (int mes = 1; mes <= mesFinal; mes++) {

        float gasto = buscarConsumo(lista, mes);

        if (gasto == -1) {

            return -1;

        } else {

            total = total + gasto;

        }
    }

    return total;
}


//aq reutilizamos calcularConsumoAcumulado para obter o consumo do periodo.
//assim nao precisamos repetir o for da funcao anterior.
//o periodo vai de janeiro ate o mes escolhido, como no CRUD original.
//o custo total é calculado multiplicando o consumo acumulado pela tarifa.
float calcularCustoAnual(const ListaConsumo *lista, int mesFinal, float tarifa) {

    float consumoTotal = calcularConsumoAcumulado(lista, mesFinal);

    if (consumoTotal == -1 || !isfinite(tarifa) || tarifa < 0) {

        return -1;

    } else {

        return consumoTotal * tarifa;

    }
}



//a partir daqui o main fica responsavel pelo menu, entradas e mensagens.
//as operacoes de consulta, alteracao e calculo usam as funcoes do TAD.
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

            } else if (buscarConsumo(&lista, mes) != -1) { //a consulta agora usa o TAD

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
//nesse ponto aqui que modificamos a parte da funcao de cadastro, modificando como era antes no crud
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
                //variavel gasto o valor retornado pela funcao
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

            } else if (deletarConsumo(&lista, mes) == 1) { //a exclusao fica na funcao do TAD

                printf ("Consumo deletado com sucesso!\n");

            } else {

                printf ("Não há consumo cadastrado para esse mês.\n");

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

                } else if (buscarConsumo(&lista, mes) != -1) { //verificamos se o mes possui cadastro

                    printf ("Digite o valor da tarifa por kWh: R$ ");
                    scanf ("%f%c", &tarifa, &teste);

                    if (teste == ',') {

                        printf ("Digite o valor com ponto!\n");

                        while (teste != '\n') {

                            scanf ("%c", &teste);

                        }

                    } else if (!isfinite(tarifa) || tarifa < 0) {

                        printf("Tarifa inválida! Não pode ser negativa.\n");

                    } else {

                        //o calculo e a consulta passam pelas funcoes do TAD
                        custo = calcularCustoMensal(&lista, mes, tarifa);

                        printf("Consumo: %.2f kWh\n", buscarConsumo(&lista, mes));
                        printf("Custo estimado: R$ %.2f\n", custo);

                    }
                } else {

                    printf ("Não há consumo cadastrado para esse mês!\n");

                }
             }
             if (opcao5 == 2) {

                //a tarifa HOJE (28/09/2026) da equatorial com impostos está R$ 1.11 por kWh
             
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

                    //essa funcao substitui o for que antes ficava no main
                    float consumoTotal = calcularConsumoAcumulado(&lista, mes);

                    if (consumoTotal == -1) {

                        printf("Existe consumo não cadastrado durante o período informado! Tente novamente.\n");

                    } else {

                        printf("Digite o valor da tarifa por kWh: R$ ");
                        scanf("%f%c", &tarifa, &teste);

                        if (teste == ',') {

                            printf("Digite o valor com ponto!\n");

                            while (teste != '\n') {
                                scanf("%c", &teste);
                            }

                        } else if (!isfinite(tarifa) || tarifa < 0) {
                            printf("Tarifa inválida! Não pode ser negativa.\n");

                        } else {

                            //calculamos o custo do periodo usando o TAD
                            custo = calcularCustoAnual(&lista, mes, tarifa);
                            printf("Consumo: %.2f kWh\n", consumoTotal);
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