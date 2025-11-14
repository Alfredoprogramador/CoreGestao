#include <stdio.h>
#include <string.h>
#include "funcionarios.h"
#include "criptografia.h"

void cadastrarFuncionario() {
    Funcionario f = {0};
    FILE* file = fopen("data/funcionarios.txt", "a");

    printf("Nome completo: ");
    fgets(f.nome, sizeof(f.nome), stdin);
    printf("CPF: ");
    fgets(f.cpf, sizeof(f.cpf), stdin);
    printf("RG: ");
    fgets(f.rg, sizeof(f.rg), stdin);
    printf("Telefone: ");
    fgets(f.telefone, sizeof(f.telefone), stdin);
    printf("Email: ");
    fgets(f.email, sizeof(f.email), stdin);
    printf("Endereço: ");
    fgets(f.endereco, sizeof(f.endereco), stdin);

    criptografar(f.cpf);
    criptografar(f.rg);

    fwrite(&f, sizeof(Funcionario), 1, file);
    fclose(file);
}

void listarFuncionarios() {
    Funcionario f;
    FILE* file = fopen("data/funcionarios.txt", "r");

    if (file == NULL) {
        printf("Erro ao abrir o arquivo de funcionários.\n");
        return;
    }

    // Inicializa a variável local 'f' para evitar uso de dados não inicializados
    memset(&f, 0, sizeof(Funcionario));

    while (fread(&f, sizeof(Funcionario), 1, file)) {
        descriptografar(f.cpf);
        descriptografar(f.rg);
        printf("Nome: %sCPF: %sRG: %s\n", f.nome, f.cpf, f.rg);
    }

    fclose(file);
}

void deletarFuncionario(const char* cpf) {
    // Implementar lógica de exclusão com base no CPF
}