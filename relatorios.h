#ifndef RELATORIOS_H
#define RELATORIOS_H

#include <windows.h> // Adicionado para definição de HWND

typedef struct {
    char cnpj[20];
    char mes[10];
    float residuosTratados;
    float custoEstimado;
} Relatorio;

void registrarRelatorio();
void gerarRelatorioMensal();
void gerarRelatorioSemestral();
void gerarRelatorioGlobal();
void AbrirJanelaListagemRelatorios(HWND hwndParent);
void AbrirJanelaRegistroRelatorio(HWND hwndParent);
void AbrirJanelaRelatorioMensal(HWND hwndParent);
void AbrirJanelaRelatorioSemestral(HWND hwndParent);
void AbrirJanelaRelatorioGlobal(HWND hwndParent); // <-- Adicione esta linha

// Regra4
int AtualizarRelatorioMensal(const char* cnpj, const char* mes, float residuos, float custo);

// Regra5 - Individualizados
int TotaisClienteMensal(const char* cnpj, const char* mes, float* residuos, float* custo, int* registros);
int TotaisClienteSemestral(const char* cnpj, int ano, int semestre, float* residuos, float* custo, int* registros);
int TotaisClienteAnual(const char* cnpj, int ano, float* residuos, float* custo, int* registros);

// Regra5 - Globais
int ExtremosVolumePorRegiaoUltimoSemestre(char* outRegiaoMaior, char* outRegiaoMenor, size_t cap);
int IndustriaMenorProducaoUltimoSemestre(char outCNPJ[20], float* outResiduos);

#endif
