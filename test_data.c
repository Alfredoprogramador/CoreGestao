#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "criptografia.h"
#include "test_data.h"
#include "relatorios.h"
#include "empresas.h"

#ifdef UNIT_TESTING
#define SHOW_MSGA(msg, title, flags) ((void)0)
#else
#define SHOW_MSGA(msg, title, flags) MessageBoxA(NULL, msg, title, flags)
#endif

static void escrever_usuarios_teste(void)
{
 char saltAdmin[33] = {0};
 gerar_salt(saltAdmin, sizeof(saltAdmin));
 char hashAdmin[17] = {0};
 hash_senha("admin123", saltAdmin, hashAdmin, sizeof(hashAdmin));

 char saltUser[33] = {0};
 gerar_salt(saltUser, sizeof(saltUser));
 char hashUser[17] = {0};
 hash_senha("senha123", saltUser, hashUser, sizeof(hashUser));

 FILE* f = fopen("data/usuarios.txt", "w");
 if (!f) {
 SHOW_MSGA("Erro ao criar data/usuarios.txt de teste", "Erro", MB_ICONERROR);
 return;
 }
 
 // formato: usuario;hash;salt;nome;cpf;rg;email
 fprintf(f, "admin;%s;%s;Administrador;;;admin@sistema.com\n", hashAdmin, saltAdmin);
 fprintf(f, "teste;%s;%s;Usuario de Teste;123.456.789-00;12.345.678-9;teste@exemplo.com\n", hashUser, saltUser);
 fprintf(f, "func1;%s;%s;Funcionario Um;987.654.321-00;98.765.432-1;func1@empresa.com\n", hashUser, saltUser);
 
 fclose(f);
}

static void escrever_clientes_teste(void)
{
 FILE* c = fopen("data/clientes.txt", "w");
 if (!c) {
 SHOW_MSGA("Erro ao criar data/clientes.txt de teste", "Erro", MB_ICONERROR);
 return;
 }
 
 // formato: cnpj;empresa;razao;fantasia;tel;email;respNome;respCPF;respRG;respEmail;rua;num;bairro;cidade;estado;cep;abertura
 fprintf(c, "12.345.678/0001-00;Empresa Alpha LTDA;Alpha Tecnologia SA;Alpha Tech;(11)99999-9999;contato@alpha.com;Joao Silva;111.222.333-44;12.345.678-9;joao@alpha.com;Rua das Flores;100;Centro;Sao Paulo;SP;01000-000;01/01/2020\n");
 fprintf(c, "98.765.432/0001-77;Empresa Beta ME;Beta Solucoes LTDA;Beta Solutions;(21)98888-8888;contato@beta.com;Maria Santos;555.666.777-88;98.765.432-1;maria@beta.com;Av. Principal;200;Comercial;Rio de Janeiro;RJ;20000-000;15/03/2021\n");
 fprintf(c, "11.222.333/0001-44;Gamma Comercio;Gamma Comercio e Servicos SA;Gamma;(85)97777-7777;gamma@email.com;Carlos Souza;999.888.777-66;11.222.333-4;carlos@gamma.com;Rua do Comercio;50;Industrial;Fortaleza;CE;60000-000;10/07/2022\n");
 
 fclose(c);
}

// Cria empresas.bin coerente (empresas.txt binário) para relatórios globais
static void escrever_empresas_bin_teste(void)
{
 FILE* f = fopen("data/empresas.txt", "wb");
 if (!f) return;

 Empresa e = {0};

 // Empresa Alpha (SP)
 strcpy_s(e.nomeEmpresa, sizeof(e.nomeEmpresa), "Empresa Alpha LTDA");
 strcpy_s(e.cnpj, sizeof(e.cnpj), "12.345.678/0001-00");
 strcpy_s(e.estado, sizeof(e.estado), "SP");
 criptografar(e.cnpj);
 fwrite(&e, sizeof(Empresa),1, f);

 // Empresa Beta (RJ)
 memset(&e,0, sizeof(e));
 strcpy_s(e.nomeEmpresa, sizeof(e.nomeEmpresa), "Empresa Beta ME");
 strcpy_s(e.cnpj, sizeof(e.cnpj), "98.765.432/0001-77");
 strcpy_s(e.estado, sizeof(e.estado), "RJ");
 criptografar(e.cnpj);
 fwrite(&e, sizeof(Empresa),1, f);

 // Empresa Gamma (CE)
 memset(&e,0, sizeof(e));
 strcpy_s(e.nomeEmpresa, sizeof(e.nomeEmpresa), "Gamma Comercio");
 strcpy_s(e.cnpj, sizeof(e.cnpj), "11.222.333/0001-44");
 strcpy_s(e.estado, sizeof(e.estado), "CE");
 criptografar(e.cnpj);
 fwrite(&e, sizeof(Empresa),1, f);

 fclose(f);
}

// Calcula último semestre (mesma lógica dos relatórios globais)
static void ultimo_semestre(int* outAno, int* outSem)
{
 SYSTEMTIME st; GetLocalTime(&st);
 int S = (st.wMonth <=6) ?1 :2;
 int A = st.wYear;
 if (S ==1) { S =2; A--; } else { S =1; }
 *outAno = A; *outSem = S;
}

// Substitui o antigo CSV de relatorios por base binária pequena e determinística via API oficial
static void preparar_relatorios_bin_para_teste(void)
{
 // zera arquivo binário
 FILE* z = fopen("data/relatorios.txt", "wb");
 if (z) fclose(z);

 int ano =0, sem =0; ultimo_semestre(&ano, &sem);
 int mesRef = (sem ==1) ?3 :9; // mês dentro do semestre
 char mesStr[16];
 sprintf_s(mesStr, sizeof(mesStr), "%02d/%d", mesRef, ano);

 // Cria2 entradas para o mesmo mês, com volumes diferentes
 AtualizarRelatorioMensal("12.345.678/0001-00", mesStr,100.0f,1000.0f); // Alpha (SP)
 AtualizarRelatorioMensal("98.765.432/0001-77", mesStr,40.0f,200.0f); // Beta (RJ)
}

static void escrever_relatorios_teste(void)
{
 // Mantido, mas não usado pelos testes de Regra4/5 (formato antigo CSV)
 FILE* r = fopen("data/relatorios.txt", "w");
 if (!r) return;
 fprintf(r, "REL001;12.345.678/0001-00;Janeiro/2024;Relatorio Mensal - Alpha;10000.00;15/01/2024\n");
 fprintf(r, "REL002;98.765.432/0001-77;Janeiro/2024;Relatorio Mensal - Beta;8500.00;18/01/2024\n");
 fprintf(r, "REL003;11.222.333/0001-44;Fevereiro/2024;Relatorio Mensal - Gamma;12000.00;20/02/2024\n");
 fclose(r);
}

void GerarArquivosTeste(void)
{
 CreateDirectoryA("data", NULL);
 escrever_usuarios_teste();
 escrever_clientes_teste();
 escrever_empresas_bin_teste();
 preparar_relatorios_bin_para_teste();

 SHOW_MSGA(
 "Arquivos de teste criados:\n\n"
 "Usuarios:\n"
 "- admin / admin123\n"
 "- teste / senha123\n"
 "- func1 / senha123\n\n"
 "3 Clientes cadastrados (CSV)\n"
 "3 Empresas registradas (bin)\n"
 "2 Registros de relatório (bin - último semestre)",
 "Dados de Teste",
 MB_ICONINFORMATION);
}

void RodarTestesUnitarios(void)
{
 int falhas =0;
 char buffer[256];
 
 // Teste1: Criptografia reversível
 char txt[64] = "texto de exemplo para teste";
 char orig[64];
 strcpy_s(orig, sizeof(orig), txt);
 
 criptografar(txt);
 if (strcmp(txt, orig) ==0) {
 SHOW_MSGA("FALHA: Criptografia nao alterou o texto", "Teste Falhou", MB_ICONERROR);
 falhas++;
 }
 
 descriptografar(txt);
 if (strcmp(txt, orig) !=0) {
 SHOW_MSGA("FALHA: Descriptografia nao retornou texto original", "Teste Falhou", MB_ICONERROR);
 falhas++;
 }
 
 // Teste2: Hash com mesmo salt deve gerar mesmo resultado
 char salt[33] = {0};
 gerar_salt(salt, sizeof(salt));
 
 char h1[17] = {0};
 hash_senha("senha123", salt, h1, sizeof(h1));
 
 char h2[17] = {0};
 hash_senha("senha123", salt, h2, sizeof(h2));
 
 if (strcmp(h1, h2) !=0) {
 SHOW_MSGA("FALHA: Hash com mesmo salt gerou resultados diferentes", "Teste Falhou", MB_ICONERROR);
 falhas++;
 }
 
 // Teste3: Hash com salts diferentes deve gerar resultados diferentes
 char salt2[33] = {0};
 gerar_salt(salt2, sizeof(salt2));
 
 char h3[17] = {0};
 hash_senha("senha123", salt2, h3, sizeof(h3));
 
 if (strcmp(h1, h3) ==0) {
 SHOW_MSGA("FALHA: Hash com salts diferentes gerou mesmo resultado", "Teste Falhou", MB_ICONERROR);
 falhas++;
 }
 
 // Teste4: Tamanho do salt (hex de16 bytes =>32 chars)
 char s[33] = {0};
 gerar_salt(s, sizeof(s));
 
 if (strlen(s) !=32) {
 sprintf_s(buffer, sizeof(buffer), "FALHA: Salt tem tamanho %zu, esperado32", strlen(s));
 SHOW_MSGA(buffer, "Teste Falhou", MB_ICONERROR);
 falhas++;
 }
 
 // Teste5: Salt apenas com hex
 int valido =1;
 for (size_t i =0; i < strlen(s); i++) {
 char c = s[i];
 if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) {
 valido =0;
 break;
 }
 }
 
 if (!valido) {
 SHOW_MSGA("FALHA: Salt contem caracteres nao hexadecimais", "Teste Falhou", MB_ICONERROR);
 falhas++;
 }

 // Testes rápidos: Regra4 e5
 CreateDirectoryA("data", NULL);
 escrever_empresas_bin_teste();
 preparar_relatorios_bin_para_teste();

 // Define mês/ano de teste (mesmo usado na preparação)
 int ano=0, sem=0; ultimo_semestre(&ano,&sem);
 int mesRef = (sem==1)?3:9; char mesStr[16]; sprintf_s(mesStr, sizeof(mesStr), "%02d/%d", mesRef, ano);

 // Totais individualizados
 float res=0, custo=0; int regs=0;
 if (!TotaisClienteMensal("12.345.678/0001-00", mesStr, &res, &custo, &regs) || res!=100.0f || custo!=1000.0f || regs!=1) {
 SHOW_MSGA("FALHA: TotaisClienteMensal incorreto", "Teste Falhou", MB_ICONERROR);
 falhas++;
 }

 // Globais: extremos por região e menor produção
 char regMaior[8]={0}, regMenor[8]={0};
 if (!ExtremosVolumePorRegiaoUltimoSemestre(regMaior, regMenor, sizeof(regMaior))) {
 SHOW_MSGA("FALHA: ExtremosVolumePorRegiaoUltimoSemestre sem resultado", "Teste Falhou", MB_ICONERROR);
 falhas++;
 }
 char cnpjMin[20]={0}; float resMin=0.0f;
 if (!IndustriaMenorProducaoUltimoSemestre(cnpjMin, &resMin) || strcmp(cnpjMin, "98.765.432/0001-77")!=0) {
 SHOW_MSGA("FALHA: IndustriaMenorProducaoUltimoSemestre incorreto", "Teste Falhou", MB_ICONERROR);
 falhas++;
 }

 // Resultado final
 if (falhas ==0) {
 SHOW_MSGA(
 "Todos os testes passaram!\n\n"
 "Inclui validação rápida de Regra4 e5.",
 "Testes Unitarios - SUCESSO",
 MB_ICONINFORMATION);
 } else {
 sprintf_s(buffer, sizeof(buffer), "%d teste(s) falharam!", falhas);
 SHOW_MSGA(buffer, "Testes Unitarios - FALHAS", MB_ICONWARNING);
 }
}
