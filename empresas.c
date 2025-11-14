#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "empresas.h"
#include "criptografia.h"

static void ensure_data_dir(void) {
#ifdef _WIN32
 CreateDirectoryA("data", NULL);
#endif
}

static void trim_newlines(char* s){ if(!s) return; size_t n=strlen(s); while(n && (s[n-1]=='\n'||s[n-1]=='\r')) s[--n]='\0'; }
static void only_digits(const char* in, char* out, size_t cap){ size_t j=0; for(size_t i=0; in && in[i] && j+1<cap; ++i){ if (isdigit((unsigned char)in[i])) out[j++]=in[i]; } if (j<cap) out[j]='\0'; }

// Safe copy helper to avoid C4996 in MSVC
static void str_copy(char* dst, size_t dstsz, const char* src){
#if defined(_MSC_VER)
 if (!dst || !dstsz) return; if (!src) { dst[0]='\0'; return; }
 strncpy_s(dst, dstsz, src, _TRUNCATE);
#else
 if (!dst || !dstsz) return; if (!src) { dst[0]='\0'; return; }
 strncpy(dst, src, dstsz-1); dst[dstsz-1]='\0';
#endif
}

// HEX helpers for CSV-safe storage
static int is_hex_char(char c){ return (c>='0'&&c<='9')||(c>='A'&&c<='F')||(c>='a'&&c<='f'); }
static int is_all_hex(const char* s){ if(!s||!*s) return 0; size_t n=strlen(s); if (n%2) return 0; for(size_t i=0;i<n;++i){ if(!is_hex_char(s[i])) return 0; } return 1; }
static void hex_encode(const unsigned char* data,size_t len,char* out,size_t cap){ static const char* HEX="0123456789ABCDEF"; if(cap < (len*2+1)) return; for(size_t i=0;i<len;++i){ unsigned char b=data[i]; out[i*2]=HEX[(b>>4)&0xF]; out[i*2+1]=HEX[b&0xF]; } out[len*2]='\0'; }
static size_t hex_decode(const char* hex, unsigned char* out, size_t cap){ size_t n=strlen(hex); if(n%2) return 0; size_t j=0; for(size_t i=0;i<n;i+=2){ if(j>=cap) break; int hi = (hex[i]>='0'&&hex[i]<='9')?hex[i]-'0': (hex[i]>='A'&&hex[i]<='F')?hex[i]-'A'+10 : (hex[i]-'a'+10); int lo = (hex[i+1]>='0'&&hex[i+1]<='9')?hex[i+1]-'0': (hex[i+1]>='A'&&hex[i+1]<='F')?hex[i+1]-'A'+10 : (hex[i+1]-'a'+10); out[j++] = (unsigned char)((hi<<4)|lo); } if (j<cap) out[j]='\0'; return j; }

// Regra1: gera um código sequencial persistente usando data/clientes.seq
int GerarCodigoCliente(char outCodigo[16]) {
 if (!outCodigo) return 0;
 ensure_data_dir();

 const char* seqPath = "data/clientes.seq";
 FILE* f = NULL;
#if defined(_MSC_VER)
 fopen_s(&f, seqPath, "r");
#else
 f = fopen(seqPath, "r");
#endif
 int last =0;
 if (f) {
#if defined(_MSC_VER)
 if (fscanf_s(f, "%d", &last) !=1) last =0;
#else
 if (fscanf(f, "%d", &last) !=1) last =0;
#endif
 fclose(f);
 }
 int next = last +1;

#if defined(_MSC_VER)
 fopen_s(&f, seqPath, "w");
#else
 f = fopen(seqPath, "w");
#endif
 if (f) { fprintf(f, "%d", next); fclose(f); }

#if defined(_MSC_VER)
 sprintf_s(outCodigo,16, "%d", next);
#else
 snprintf(outCodigo,16, "%d", next);
#endif
 return 1;
}

// Regra2 + Regra3: verifica duplicidade de CNPJ consultando data/clientes.txt, aceitando campo CNPJ em texto puro ou HEX do criptografado.
int EmpresaExistePorCNPJ(const char* cnpj) {
 if (!cnpj || !*cnpj) return 0;
 char alvo[32]; only_digits(cnpj, alvo, sizeof(alvo));
 if (!*alvo) return 0;

 //1) Verifica CSV clientes.txt (linhas: codigo;cnpjField;...)
 FILE* f = NULL;
#if defined(_MSC_VER)
 fopen_s(&f, "data/clientes.txt", "r");
#else
 f = fopen("data/clientes.txt", "r");
#endif
 if (f) {
 char line[4096];
 while (fgets(line, sizeof(line), f)) {
 trim_newlines(line);
 // segundo campo
 char* p1 = strchr(line, ';'); if (!p1) continue; char* cnpjField = p1+1;
 char* p2 = strchr(cnpjField, ';'); if (p2) *p2='\0';
 if (is_all_hex(cnpjField)) {
 unsigned char buf[128]; size_t got = hex_decode(cnpjField, buf, sizeof(buf)-1);
 buf[got] ='\0';
 // dado foi criptografado antes de virar HEX, reverte:
 descriptografar((char*)buf);
 char norm[32]; only_digits((const char*)buf, norm, sizeof(norm));
 if (strcmp(norm, alvo)==0) { fclose(f); return 1; }
 } else {
 char norm[32]; only_digits(cnpjField, norm, sizeof(norm));
 if (strcmp(norm, alvo)==0) { fclose(f); return 1; }
 }
 }
 fclose(f);
 }

 //2) Verifica binário empresas.txt (array de Empresa, com cpf/rg/cnpj criptografados no cadastro console)
#if defined(_MSC_VER)
 fopen_s(&f, "data/empresas.txt", "rb");
#else
 f = fopen("data/empresas.txt", "rb");
#endif
 if (f) {
 Empresa e;
 while (fread(&e, sizeof(Empresa),1, f) ==1) {
 char cnpjBuf[32]={0}; str_copy(cnpjBuf, sizeof(cnpjBuf), e.cnpj);
 descriptografar(cnpjBuf);
 char norm[32]; only_digits(cnpjBuf, norm, sizeof(norm));
 if (strcmp(norm, alvo)==0) { fclose(f); return 1; }
 }
 fclose(f);
 }

 return 0;
}

void cadastrarEmpresa() {
 Empresa e = {0}; // Inicializa todos os campos da struct com zero/NULL
 ensure_data_dir();

 FILE* file = NULL;
#if defined(_MSC_VER)
 fopen_s(&file, "data/empresas.txt", "a");
#else
 file = fopen("data/empresas.txt", "a");
#endif
 if (!file) return;

 printf("Nome do responsável: ");
 fgets(e.nomeResponsavel, sizeof(e.nomeResponsavel), stdin);
 printf("CPF: ");
 fgets(e.cpf, sizeof(e.cpf), stdin);
 printf("RG: ");
 fgets(e.rg, sizeof(e.rg), stdin);
 printf("Telefone: ");
 fgets(e.telefone, sizeof(e.telefone), stdin);
 printf("Email: ");
 fgets(e.email, sizeof(e.email), stdin);
 printf("Nome da empresa: ");
 fgets(e.nomeEmpresa, sizeof(e.nomeEmpresa), stdin);
 printf("CNPJ: ");
 fgets(e.cnpj, sizeof(e.cnpj), stdin);
 printf("Razão social: ");
 fgets(e.razaoSocial, sizeof(e.razaoSocial), stdin);
 printf("Nome fantasia: ");
 fgets(e.nomeFantasia, sizeof(e.nomeFantasia), stdin);
 printf("Telefone empresarial: ");
 fgets(e.telefoneEmpresa, sizeof(e.telefoneEmpresa), stdin);
 printf("Endereço: ");
 fgets(e.endereco, sizeof(e.endereco), stdin);
 printf("Cidade: ");
 fgets(e.cidade, sizeof(e.cidade), stdin);
 printf("Estado (UF): ");
 fgets(e.estado, sizeof(e.estado), stdin);
 printf("CEP: ");
 fgets(e.cep, sizeof(e.cep), stdin);
 printf("Email empresarial: ");
 fgets(e.emailEmpresarial, sizeof(e.emailEmpresarial), stdin);
 printf("Data de abertura: ");
 fgets(e.dataAbertura, sizeof(e.dataAbertura), stdin);

 criptografar(e.cpf);
 criptografar(e.rg);
 criptografar(e.cnpj);

 fwrite(&e, sizeof(Empresa),1, file);
 fclose(file);
}

void listarEmpresas() {
 // Similar à listagem de funcionários
}

void deletarEmpresa(const char* cnpj) {
    if (!cnpj || !*cnpj) return;
    
    char alvo[32]; 
    only_digits(cnpj, alvo, sizeof(alvo));
    if (!*alvo) return;

    ensure_data_dir();
    
    // 1) Remover de clientes.txt (CSV)
    FILE* f = NULL;
    FILE* tmp = NULL;
    int found = 0;
    
#if defined(_MSC_VER)
    fopen_s(&f, "data/clientes.txt", "r");
    fopen_s(&tmp, "data/clientes.tmp", "w");
#else
  f = fopen("data/clientes.txt", "r");
    tmp = fopen("data/clientes.tmp", "w");
#endif
    
    if (f && tmp) {
        char line[4096];
      while (fgets(line, sizeof(line), f)) {
   char lineCopy[4096];
  str_copy(lineCopy, sizeof(lineCopy), line);
            trim_newlines(lineCopy);
            
            char* p1 = strchr(lineCopy, ';'); 
    if (!p1) { fputs(line, tmp); continue; }
            
          char* cnpjField = p1+1;
char* p2 = strchr(cnpjField, ';'); 
        if (p2) *p2 ='\0';
   
            int match = 0;
            if (is_all_hex(cnpjField)) {
  unsigned char buf[128]; 
    size_t got = hex_decode(cnpjField, buf, sizeof(buf)-1);
       buf[got] ='\0';
  descriptografar((char*)buf);
           char norm[32]; 
             only_digits((const char*)buf, norm, sizeof(norm));
      if (strcmp(norm, alvo)==0) match =1;
      } else {
 char norm[32]; 
                only_digits(cnpjField, norm, sizeof(norm));
  if (strcmp(norm, alvo)==0) match =1;
   }
        
            if (!match) {
     fputs(line, tmp);
            } else {
   found = 1;
     }
        }
        fclose(f);
        fclose(tmp);
        
        remove("data/clientes.txt");
 rename("data/clientes.tmp", "data/clientes.txt");
    }
    
    // 2) Remover de empresas.txt (binário)
#if defined(_MSC_VER)
    fopen_s(&f, "data/empresas.txt", "rb");
    fopen_s(&tmp, "data/empresas.tmp", "wb");
#else
    f = fopen("data/empresas.txt", "rb");
    tmp = fopen("data/empresas.tmp", "wb");
#endif
    
    if (f && tmp) {
  Empresa e;
        while (fread(&e, sizeof(Empresa),1, f) ==1) {
            char cnpjBuf[32]={0}; 
          str_copy(cnpjBuf, sizeof(cnpjBuf), e.cnpj);
         descriptografar(cnpjBuf);
  char norm[32]; 
   only_digits(cnpjBuf, norm, sizeof(norm));
    
          if (strcmp(norm, alvo)!=0) {
     fwrite(&e, sizeof(Empresa),1, tmp);
            } else {
         found = 1;
         }
        }
        fclose(f);
        fclose(tmp);
        
        remove("data/empresas.txt");
      rename("data/empresas.tmp", "data/empresas.txt");
    }
}