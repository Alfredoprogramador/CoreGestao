#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "relatorios.h"
#include "empresas.h"
#include "criptografia.h"

static void ensure_data_dir(void) {
#ifdef _WIN32
 CreateDirectoryA("data", NULL);
#endif
}

// Helpers
static void trim_newlines(char* s){ if(!s) return; size_t n=strlen(s); while(n && (s[n-1]=='\n'||s[n-1]=='\r')) s[--n]='\0'; }
static void only_digits(const char* in, char* out, size_t cap){ size_t j=0; for(size_t i=0; in && in[i] && j+1<cap; ++i){ unsigned char c=(unsigned char)in[i]; if (c>='0'&&c<='9') out[j++]= (char)c; } if (j<cap) out[j]='\0'; }

static int parse_mes(const char* mes, int* outM, int* outA){
 int m =0, a =0;
 if (!mes) return 0;
#if defined(_MSC_VER)
 if (sscanf_s(mes, "%d/%d", &m, &a) !=2) return 0;
#else
 if (sscanf(mes, "%d/%d", &m, &a) !=2) return 0;
#endif
 if (m <1 || m >12) return 0;
 if (outM) *outM = m;
 if (outA) *outA = a;
 return 1;
}

// Regra4: upsert por (cnpj, mes)
int AtualizarRelatorioMensal(const char* cnpj, const char* mes, float residuos, float custo) {
 if (!cnpj || !*cnpj || !mes || !*mes) return 0;
 ensure_data_dir();
 char cnpjEnc[32];
#if defined(_MSC_VER)
 strncpy_s(cnpjEnc, sizeof(cnpjEnc), cnpj, _TRUNCATE);
#else
 strncpy(cnpjEnc, cnpj, sizeof(cnpjEnc) -1); cnpjEnc[sizeof(cnpjEnc) -1] = '\0';
#endif
 criptografar(cnpjEnc);
 FILE* in = fopen("data/relatorios.txt", "rb");
 char tmpPath[260];
#if defined(_MSC_VER)
 sprintf_s(tmpPath, sizeof(tmpPath), "%s", "data/relatorios.tmp");
#else
 snprintf(tmpPath, sizeof(tmpPath), "%s", "data/relatorios.tmp");
#endif
 FILE* out = fopen(tmpPath, "wb");
 if (!out) { if (in) fclose(in); return 0; }
 int updated =0;
 if (in) {
 Relatorio r;
 while (fread(&r, sizeof(Relatorio),1, in) ==1) {
 if (strcmp(r.mes, mes) ==0 && strcmp(r.cnpj, cnpjEnc) ==0) {
 r.residuosTratados = residuos;
 r.custoEstimado = custo;
 updated =1;
 }
 fwrite(&r, sizeof(Relatorio),1, out);
 }
 fclose(in);
 }
 if (!updated) {
 Relatorio novo = {0};
#if defined(_MSC_VER)
 strncpy_s(novo.cnpj, sizeof(novo.cnpj), cnpjEnc, _TRUNCATE);
 strncpy_s(novo.mes, sizeof(novo.mes), mes, _TRUNCATE);
#else
 strncpy(novo.cnpj, cnpjEnc, sizeof(novo.cnpj) -1);
 strncpy(novo.mes, mes, sizeof(novo.mes) -1);
#endif
 novo.residuosTratados = residuos;
 novo.custoEstimado = custo;
 fwrite(&novo, sizeof(Relatorio),1, out);
 }
 fclose(out);
 remove("data/relatorios.txt");
 rename(tmpPath, "data/relatorios.txt");
 return 1;
}

// Totais individualizados
static int tot_filter(const char* cnpj, const char* mes, int ano, int semestre, int mode, float* residuos, float* custo, int* registros) {
 FILE* f = fopen("data/relatorios.txt", "rb");
 if (!f) return 0;
 char cnpjEnc[32];
#if defined(_MSC_VER)
 strncpy_s(cnpjEnc, sizeof(cnpjEnc), cnpj, _TRUNCATE);
#else
 strncpy(cnpjEnc, cnpj, sizeof(cnpjEnc) -1); cnpjEnc[sizeof(cnpjEnc) -1] = '\0';
#endif
 criptografar(cnpjEnc);
 float tr =0.0f, tc =0.0f; int cnt =0;
 Relatorio r;
 while (fread(&r, sizeof(Relatorio),1, f) ==1) {
 if (strcmp(r.cnpj, cnpjEnc) !=0) continue;
 int m =0, a =0; if (!parse_mes(r.mes, &m, &a)) continue;
 if (mode ==1) { if (!mes || strcmp(r.mes, mes) !=0) continue; }
 else if (mode ==2) { if (a != ano) continue; if (semestre ==1 && !(m >=1 && m <=6)) continue; if (semestre ==2 && !(m >=7 && m <=12)) continue; }
 else if (mode ==3) { if (a != ano) continue; }
 tr += r.residuosTratados; tc += r.custoEstimado; cnt++;
 }
 fclose(f);
 if (residuos) *residuos = tr; if (custo) *custo = tc; if (registros) *registros = cnt; return 1;
}

int TotaisClienteMensal(const char* cnpj, const char* mes, float* residuos, float* custo, int* registros) {
 return tot_filter(cnpj, mes,0,0,1, residuos, custo, registros);
}
int TotaisClienteSemestral(const char* cnpj, int ano, int semestre, float* residuos, float* custo, int* registros) {
 return tot_filter(cnpj, NULL, ano, semestre,2, residuos, custo, registros);
}
int TotaisClienteAnual(const char* cnpj, int ano, float* residuos, float* custo, int* registros) {
 return tot_filter(cnpj, NULL, ano,0,3, residuos, custo, registros);
}

// Globais
static void last_semester(int* outAno, int* outS){ SYSTEMTIME st; GetLocalTime(&st); int S=(st.wMonth<=6)?1:2; int A=st.wYear; if (S==1){ S=2; A--; } else { S=1; } *outAno=A; *outS=S; }

typedef struct { char cnpjDigits[32]; char estado[8]; } EmpresaIndex;

// Build index of empresas: cnpj (digits) -> estado
static int load_empresas_index(EmpresaIndex* idx, int cap){
 FILE* f = fopen("data/empresas.txt", "rb"); if (!f) return 0; int n=0; Empresa e;
 while (fread(&e, sizeof(Empresa),1, f) ==1 && n<cap){
 char cnpjBuf[32]={0};
#if defined(_MSC_VER)
 strncpy_s(cnpjBuf, sizeof(cnpjBuf), e.cnpj, _TRUNCATE);
#else
 strncpy(cnpjBuf, e.cnpj, sizeof(cnpjBuf)-1); cnpjBuf[sizeof(cnpjBuf)-1]='\0';
#endif
 descriptografar(cnpjBuf);
 char digits[32]; only_digits(cnpjBuf, digits, sizeof(digits));
 if (digits[0]=='\0') continue;
#if defined(_MSC_VER)
 strncpy_s(idx[n].cnpjDigits, sizeof(idx[n].cnpjDigits), digits, _TRUNCATE);
#else
 strncpy(idx[n].cnpjDigits, digits, sizeof(idx[n].cnpjDigits)-1); idx[n].cnpjDigits[sizeof(idx[n].cnpjDigits)-1]='\0';
#endif
 // estado pode conter newline
 char est[8]={0};
#if defined(_MSC_VER)
 strncpy_s(est, sizeof(est), e.estado, _TRUNCATE);
#else
 strncpy(est, e.estado, sizeof(est)-1); est[sizeof(est)-1]='\0';
#endif
 trim_newlines(est);
#if defined(_MSC_VER)
 strncpy_s(idx[n].estado, sizeof(idx[n].estado), est, _TRUNCATE);
#else
 strncpy(idx[n].estado, est, sizeof(idx[n].estado)-1); idx[n].estado[sizeof(idx[n].estado)-1]='\0';
#endif
 n++;
 }
 fclose(f);
 return n;
}

int ExtremosVolumePorRegiaoUltimoSemestre(char* outRegiaoMaior, char* outRegiaoMenor, size_t cap){
 if (outRegiaoMaior) outRegiaoMaior[0]='\0';
 if (outRegiaoMenor) outRegiaoMenor[0]='\0';
 int ano, S; last_semester(&ano, &S);
 
 typedef struct { char reg[8]; float total; int used; } Acc;
 Acc acc[256]; int accN=0;
 EmpresaIndex idx[1024]; int idxN = load_empresas_index(idx,1024);
 if (idxN <=0) return 0;
 
 FILE* f = fopen("data/relatorios.txt", "rb"); if (!f) return 0;
 Relatorio r;
 while (fread(&r, sizeof(Relatorio),1, f) ==1){
 int m=0,a=0; if (!parse_mes(r.mes, &m,&a)) continue; if (a!=ano) continue;
 if ((S==1 && !(m>=1&&m<=6)) || (S==2 && !(m>=7&&m<=12))) continue;
 // obter CNPJ puro
 char cnpjDec[32];
#if defined(_MSC_VER)
 strncpy_s(cnpjDec, sizeof(cnpjDec), r.cnpj, _TRUNCATE);
#else
 strncpy(cnpjDec, r.cnpj, sizeof(cnpjDec)-1); cnpjDec[sizeof(cnpjDec)-1]='\0';
#endif
 descriptografar(cnpjDec);
 char digits[32]; only_digits(cnpjDec, digits, sizeof(digits)); if (!digits[0]) continue;
 // busca estado
 char estado[8]={0};
 for (int i=0;i<idxN;++i){ if (strcmp(idx[i].cnpjDigits, digits)==0){
#if defined(_MSC_VER)
 strncpy_s(estado, sizeof(estado), idx[i].estado, _TRUNCATE);
#else
 strncpy(estado, idx[i].estado, sizeof(estado)-1); estado[sizeof(estado)-1]='\0';
#endif
 break; } }
 if (!estado[0]) continue;
 // acumula por estado
 int pos=-1; for (int i=0;i<accN;++i){ if (acc[i].used && strcmp(acc[i].reg, estado)==0){ pos=i; break; } }
 if (pos<0 && accN < (int)(sizeof(acc)/sizeof(acc[0]))){ pos = accN++; acc[pos].used=1; acc[pos].total=0.0f;
#if defined(_MSC_VER)
 strncpy_s(acc[pos].reg, sizeof(acc[pos].reg), estado, _TRUNCATE);
#else
 strncpy(acc[pos].reg, estado, sizeof(acc[pos].reg)-1); acc[pos].reg[sizeof(acc[pos].reg)-1]='\0';
#endif
 }
 if (pos>=0) acc[pos].total += r.residuosTratados;
 }
 fclose(f);
 if (accN <=0) return 0;
 int iMax=0, iMin=0; for (int i=1;i<accN;++i){ if (acc[i].total > acc[iMax].total) iMax=i; if (acc[i].total < acc[iMin].total) iMin=i; }
 if (outRegiaoMaior && cap){
#if defined(_MSC_VER)
 strncpy_s(outRegiaoMaior, cap, acc[iMax].reg, _TRUNCATE);
#else
 strncpy(outRegiaoMaior, acc[iMax].reg, cap-1); outRegiaoMaior[cap-1]='\0';
#endif
 }
 if (outRegiaoMenor && cap){
#if defined(_MSC_VER)
 strncpy_s(outRegiaoMenor, cap, acc[iMin].reg, _TRUNCATE);
#else
 strncpy(outRegiaoMenor, acc[iMin].reg, cap-1); outRegiaoMenor[cap-1]='\0';
#endif
 }
 return 1;
}

int IndustriaMenorProducaoUltimoSemestre(char outCNPJ[20], float* outResiduos){
 if (outCNPJ) outCNPJ[0]='\0'; if (outResiduos) *outResiduos=0.0f;
 int ano,S; last_semester(&ano,&S);
 // acumula por CNPJ (criptografado)
 typedef struct { char cnpjEnc[20]; float total; int used; } Node;
 Node nodes[1024]; int N=0;
 FILE* f = fopen("data/relatorios.txt", "rb"); if (!f) return 0;
 Relatorio r;
 while (fread(&r, sizeof(Relatorio),1, f) ==1){
 int m=0,a=0; if (!parse_mes(r.mes, &m,&a)) continue; if (a!=ano) continue;
 if ((S==1 && !(m>=1&&m<=6)) || (S==2 && !(m>=7&&m<=12))) continue;
 int pos=-1; for (int i=0;i<N;++i){ if (nodes[i].used && strcmp(nodes[i].cnpjEnc, r.cnpj)==0){ pos=i; break; } }
 if (pos<0 && N < (int)(sizeof(nodes)/sizeof(nodes[0]))){ pos=N++; nodes[pos].used=1; nodes[pos].total=0.0f;
#if defined(_MSC_VER)
 strncpy_s(nodes[pos].cnpjEnc, sizeof(nodes[pos].cnpjEnc), r.cnpj, _TRUNCATE);
#else
 strncpy(nodes[pos].cnpjEnc, r.cnpj, sizeof(nodes[pos].cnpjEnc)-1); nodes[pos].cnpjEnc[sizeof(nodes[pos].cnpjEnc)-1]='\0';
#endif
 }
 if (pos>=0) nodes[pos].total += r.residuosTratados;
 }
 fclose(f);
 if (N<=0) return 0;
 int iMin=0; for (int i=1;i<N;++i){ if (nodes[i].total < nodes[iMin].total) iMin=i; }
 // decifra e retorna CNPJ puro
 char cnpjDec[20];
#if defined(_MSC_VER)
 strncpy_s(cnpjDec, sizeof(cnpjDec), nodes[iMin].cnpjEnc, _TRUNCATE);
#else
 strncpy(cnpjDec, nodes[iMin].cnpjEnc, sizeof(cnpjDec)-1); cnpjDec[sizeof(cnpjDec)-1]='\0';
#endif
 descriptografar(cnpjDec);
 if (outCNPJ) {
#if defined(_MSC_VER)
 strncpy_s(outCNPJ,20, cnpjDec, _TRUNCATE);
#else
 strncpy(outCNPJ, cnpjDec,20-1); outCNPJ[20-1]='\0';
#endif
 }
 if (outResiduos) *outResiduos = nodes[iMin].total;
 return 1;
}

void registrarRelatorio() {
 Relatorio r = (Relatorio){0}; ensure_data_dir();
 printf("CNPJ da empresa: "); fgets(r.cnpj, sizeof(r.cnpj), stdin);
 printf("Mês (ex:10/2025): "); fgets(r.mes, sizeof(r.mes), stdin);
 printf("Resíduos tratados (kg): "); if (scanf_s("%f", &r.residuosTratados) !=1) { printf("Erro ao ler resíduos tratados.\n"); r.residuosTratados =0.0f; }
 printf("Custo estimado (R$): "); if (scanf_s("%f", &r.custoEstimado) !=1) { printf("Erro ao ler custo estimado.\n"); r.custoEstimado =0.0f; }
 getchar(); r.cnpj[strcspn(r.cnpj, "\r\n")]='\0'; r.mes[strcspn(r.mes, "\r\n")]='\0';
 AtualizarRelatorioMensal(r.cnpj, r.mes, r.residuosTratados, r.custoEstimado);
}

void gerarRelatorioMensal() {}
void gerarRelatorioSemestral() {}
void gerarRelatorioGlobal() {}