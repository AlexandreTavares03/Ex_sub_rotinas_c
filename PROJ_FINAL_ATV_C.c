#include <stdio.h>
#include <string.h>

struct funcionario {
	int cod;
	char nome[50];
	char cargo[30];
	float sal;
};
void CadastrarFunc(struct funcionario *funcionario){
	FILE *arquivo;
	arquivo = fopen("funcionarios.dat", "ab");
	if (arquivo == NULL){
		printf("Erro ao abrir arquivo\n");
		return;
	}
	printf("CODIGO:"); scanf("%d",&funcionario->cod);
	printf("NOME:"); scanf(" %49[^\n]", funcionario->nome);
	printf("CARGO:"); scanf(" %29[^\n]", funcionario->cargo);
	printf("SALARIO:"); scanf("%f", &funcionario->sal);
	
	fwrite(funcionario, sizeof(struct funcionario),1,arquivo);
	fclose(arquivo);
	
	printf("\nfuncionario cadastrado com sucesso!!\n\n");
};
void ListFunci(){
	
	FILE *arquivo;
	
	struct funcionario funcionario;
	arquivo = fopen("funcionarios.dat", "rb");
	if (arquivo == NULL){
		printf("Erro ao ler arquivo \n");
		return;
	}
	
				printf("\n=== LISTA DE FUNCIONARIOS===\n");
	
	while(fread(&funcionario,sizeof(struct funcionario), 1, arquivo) ==1){
				
				printf("Codigo: %d\n", funcionario.cod);
				printf("Nome: %s\n", funcionario.nome);
				printf("Cargo: %s\n", funcionario.cargo);
				printf("Salario: %.2f\n\n", funcionario.sal);
	}
	fclose (arquivo);
}

void BuscFunc(){
	int cod;
	int encontrou= 0;
	
	FILE *arquivo;
	struct funcionario funcionario;
	arquivo = fopen("funcionarios.dat", "rb");
		if (arquivo == NULL){
		printf("Erro ao ler arquivo \n");
		return;
	}
		
	printf("INFORME O COD DO FUNCIONARIO QUE ESTA PROCURANDO:"); scanf("%d", &cod);
	
	while(fread(&funcionario,sizeof(struct funcionario),1,arquivo) == 1){

        if(funcionario.cod == cod){
            printf("======FUNCIONÁRIO ENCONTRADO===== \n:");
            printf("Codigo: %d\n", funcionario.cod);
			printf("Nome: %s\n", funcionario.nome);
			printf("Cargo: %s\n", funcionario.cargo);
			printf("Salario: %.2f\n", funcionario.sal);
			
			encontrou=1;
			break;
        }
    }
		if (encontrou==0){
			printf("FUNCIONARIO INEXISTENTE!! \n");
		}
		
    fclose(arquivo);
}

void AltFunc(){
	
	int cod;
	int encontrou=0;
	
	FILE *arquivo;
	struct funcionario funcionario;
	arquivo = fopen("funcionarios.dat", "r+b");
	
	if(arquivo==NULL){
		printf("Erro ao ler aquivo \n");
		return;
	}
	
	printf("INFORME O COD DO FUNCIONARIO QUE ESTA PROCURANDO:"); scanf("%d", &cod);
	
	while(fread(&funcionario,sizeof(struct funcionario),1,arquivo) == 1){

        if(funcionario.cod == cod){
        	printf("NOVO NOME:"); scanf(" %49[^\n]", funcionario.nome);
        	printf("NOVO CARGO:"); scanf(" %29[^\n]", funcionario.cargo);
        	printf("NOVO SALARIO:"); scanf("%f", &funcionario.sal);
        	
        	fseek(arquivo, -(long)sizeof(struct funcionario), SEEK_CUR);
	
			if(fwrite(&funcionario, sizeof(struct funcionario), 1, arquivo)==1){
				printf("FUNCIONARIO ALTERADO COM SUCESSO! \n");
			} else {
				printf("ERRO NA ALTERACAO DE FUNCIONARIO! \n");
			}
        	encontrou=1;
        	break;
		}
	}
		if (encontrou==0){
			printf("FUNCIONARIO INEXISTENTE!!\n");
		}
		
	fclose(arquivo);	
}

void ExcluirFunc(){
	
	int cod;
	int encontrou =0;
	
	FILE *arquivo;
	struct funcionario funcionario;
	arquivo = fopen("funcionarios.dat", "rb");
	
	if(arquivo== NULL){
		printf("Erro ao ler arquivo \n");
		return;
	}
	
	FILE *temp;
	temp = fopen("temp.dat", "wb");
	
	if(temp == NULL){
    printf("Erro ao criar arquivo temporario\n");
    fclose(arquivo);
    return;
}
	
	printf("INFORME O COD DO FUNCIONARIO:"); scanf("%d", &cod);
	
	while(fread(&funcionario,sizeof(struct funcionario),1,arquivo) == 1){
		if(funcionario.cod != cod){
			fwrite(&funcionario, sizeof(struct funcionario), 1, temp);	
		} 
		else {
			encontrou =1;
		}
	}
	fclose(arquivo);
	fclose(temp);
	
	if(encontrou==1){
		remove("funcionarios.dat");
		rename("temp.dat", "funcionarios.dat");
		printf("FUNCIONARIO EXCLUIDO COM SUCESSO \n");
	} 
	else{
		remove("temp.dat");
		printf("FUNCIONARIO NAO ENCONTRADO \n");
	}
}
void Sair(){
	printf("PROGRAMA ENCERRADO \n");
};

int main (){
	
	int opcao;
	
	struct funcionario funcionario;
	
	do{
		printf("=================MENU================\n");
		printf("1. CADASTRAR FUNCIONARIO:\n");
		printf("2. LISTAR FUNCIOARIO:\n");
		printf("3. BUSCAR FUNCIONARIO:\n");
		printf("4. ALTERAR FUNCIONARIO:\n");
		printf("5. EXCLUIR FUNCIONARIO:\n");
		printf("6. SAIR \n");
		printf("==================================== \n");
		printf("ESCOLHA UMA DAS OPCOES:"); scanf("%d", &opcao);
		
		
		switch (opcao){
			
			case 1:
				CadastrarFunc(&funcionario);
				break;
			case 2:
				ListFunci();
				break;
			case 3:
				BuscFunc();
				break;
			case 4:
				AltFunc();
				break;
			case 5:
				ExcluirFunc();
				break;
			case 6:
				Sair();
				break;	
			default:
				printf("opcao invalida\n");
		}		
	}
			while (opcao !=6);
	
	
	return 0;
}
