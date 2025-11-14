#ifndef FUNCIONARIOS_H
#define FUNCIONARIOS_H

typedef struct {
    char nome[100];
    char cpf[15];
    char rg[15];
    char telefone[20];
    char email[100];
    char endereco[150];
} Funcionario;

void cadastrarFuncionario();
void listarFuncionarios();
void deletarFuncionario(const char* cpf);

#endif#pragma once
