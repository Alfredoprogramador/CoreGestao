#ifndef EMPRESAS_H
#define EMPRESAS_H

#include <windows.h>

typedef struct {
    char nomeResponsavel[100];
    char cpf[15];
    char rg[15];
    char telefone[20];
    char email[100];
    char nomeEmpresa[100];
    char cnpj[20];
    char razaoSocial[100];
    char nomeFantasia[100];
    char telefoneEmpresa[20];
    char endereco[150];
    char cidade[50];
    char estado[3];
    char cep[10];
    char emailEmpresarial[100];
    char dataAbertura[12];
} Empresa;

// Funções de lógica de negócio
void cadastrarEmpresa();
void listarEmpresas();
void deletarEmpresa(const char* cnpj);

// Regra1: gerar código único sequencial para cada cliente
int GerarCodigoCliente(char outCodigo[16]);

// Regra2: verificação de duplicidade de CNPJ
int EmpresaExistePorCNPJ(const char* cnpj);

// Janelas GUI
void AbrirJanelaCadastroCliente(HWND parent);
void AbrirJanelaExclusaoCliente(HWND parent);

#endif
