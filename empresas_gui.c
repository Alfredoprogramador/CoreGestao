#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "empresas.h"
#include "criptografia.h"

#define ID_CLI_RESP_NOME   5101
#define ID_CLI_RESP_CPF    5102
#define ID_CLI_RESP_RG     5103
#define ID_CLI_RESP_EMAIL  5104
#define ID_CLI_EMPRESA_NM  5105
#define ID_CLI_CNPJ        5106
#define ID_CLI_RSOCIAL     5107
#define ID_CLI_FANTASIA    5108
#define ID_CLI_TEL         5109
#define ID_CLI_RUA         5110
#define ID_CLI_NUM         5111
#define ID_CLI_BAIRRO      5112
#define ID_CLI_CIDADE      5113
#define ID_CLI_ESTADO      5114
#define ID_CLI_CEP         5115
#define ID_CLI_EMAIL       5116
#define ID_CLI_ABERTURA    5117
#define ID_CLI_SALVAR      5120
#define ID_CLI_CANCEL      5121

// Helper local: converte bytes em HEX maiúsculo (Regra3 - CSV seguro)
static void hex_encode(const unsigned char* data, size_t len, char* out, size_t cap) {
    static const char* HEX = "0123456789ABCDEF";
    if (cap < (len *2 +1)) return;
    for (size_t i =0; i < len; ++i) {
        unsigned char b = data[i];
        out[i*2] = HEX[(b >>4) &0xF];
        out[i*2+1] = HEX[b &0xF];
    }
    out[len*2] = '\0';
}

static LRESULT CALLBACK CadClienteWndProc(HWND,UINT,WPARAM,LPARAM);

void AbrirJanelaCadastroCliente(HWND parent)
{
    static const char* cls = "CadClienteClass";
    WNDCLASSEXA wc = { sizeof(wc) };
    wc.lpfnWndProc = CadClienteWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassExA(&wc);

    CreateWindowExA(WS_EX_DLGMODALFRAME, cls, "Cadastro de Cliente",
        WS_VISIBLE | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 720, 560,
        parent, NULL, wc.hInstance, NULL);
}

static HWND addEdit(HWND hwnd,int x,int y,int w,int id){ return CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","",WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,x,y,w,22,hwnd,(HMENU)id,0,0); }
static void addLabel(HWND hwnd,const char* t,int x,int y,int w){ CreateWindowExA(0,"STATIC",t,WS_CHILD|WS_VISIBLE,x,y,w,18,hwnd,0,0,0); }

static LRESULT CALLBACK CadClienteWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static HWND hRespNome,hRespCPF,hRespRG,hRespEmail, hEmpNome,hCNPJ,hRSocial,hFantasia,hTel,hRua,hNum,hBairro,hCidade,hEstado,hCEP,hEmail,hAbertura;
    switch (msg) {
    case WM_CREATE: {
        int y=20, xL=20, xE=200, wE=480;
        addLabel(hwnd,"Responsável - Nome:",xL,y,170); hRespNome=addEdit(hwnd,xE,y,wE,ID_CLI_RESP_NOME); y+=28;
        addLabel(hwnd,"Responsável - CPF:",xL,y,170);  hRespCPF =addEdit(hwnd,xE,y,200,ID_CLI_RESP_CPF);
        addLabel(hwnd,"RG:",430,y,40);                 hRespRG  =addEdit(hwnd,470,y,210,ID_CLI_RESP_RG); y+=28;
        addLabel(hwnd,"Responsável - E-mail:",xL,y,170); hRespEmail=addEdit(hwnd,xE,y,wE,ID_CLI_RESP_EMAIL); y+=34;

        addLabel(hwnd,"Nome da Empresa:",xL,y,170);   hEmpNome =addEdit(hwnd,xE,y,wE,ID_CLI_EMPRESA_NM); y+=28;
        addLabel(hwnd,"CNPJ:",xL,y,170);              hCNPJ    =addEdit(hwnd,xE,y,240,ID_CLI_CNPJ);
        addLabel(hwnd,"Telefone:",450,y,70);          hTel     =addEdit(hwnd,520,y,160,ID_CLI_TEL); y+=28;
        addLabel(hwnd,"Razão Social:",xL,y,170);      hRSocial =addEdit(hwnd,xE,y,wE,ID_CLI_RSOCIAL); y+=28;
        addLabel(hwnd,"Nome Fantasia:",xL,y,170);     hFantasia=addEdit(hwnd,xE,y,wE,ID_CLI_FANTASIA); y+=34;

        addLabel(hwnd,"Endereço - Rua:",xL,y,170);    hRua     =addEdit(hwnd,xE,y,370,ID_CLI_RUA);
        addLabel(hwnd,"Número:",545,y,60);            hNum     =addEdit(hwnd,610,y,70,ID_CLI_NUM); y+=28;
        addLabel(hwnd,"Bairro:",xL,y,170);            hBairro  =addEdit(hwnd,xE,y,240,ID_CLI_BAIRRO);
        addLabel(hwnd,"Cidade:",370,y,60);            hCidade  =addEdit(hwnd,430,y,250,ID_CLI_CIDADE); y+=28;
        addLabel(hwnd,"Estado:",xL,y,170);            hEstado  =addEdit(hwnd,xE,y,80,ID_CLI_ESTADO);
        addLabel(hwnd,"CEP:",330,y,40);               hCEP     =addEdit(hwnd,370,y,160,ID_CLI_CEP); y+=28;

        addLabel(hwnd,"E-mail:",xL,y,170);            hEmail   =addEdit(hwnd,xE,y,wE,ID_CLI_EMAIL); y+=28;
        addLabel(hwnd,"Data de Abertura:",xL,y,170);  hAbertura=addEdit(hwnd,xE,y,240,ID_CLI_ABERTURA); y+=40;

        CreateWindowExA(0,"BUTTON","Salvar",WS_CHILD|WS_VISIBLE|BS_DEFPUSHBUTTON,200,y,120,34,hwnd,(HMENU)ID_CLI_SALVAR,0,0);
        CreateWindowExA(0,"BUTTON","Cancelar",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,360,y,120,34,hwnd,(HMENU)ID_CLI_CANCEL,0,0);
    } break;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_CLI_SALVAR: {
            char respNome[256]={0}, respCPF[64]={0}, respRG[64]={0}, respEmail[256]={0};
            char empNome[256]={0}, cnpj[64]={0}, rsocial[256]={0}, fantasia[256]={0}, tel[128]={0};
            char rua[256]={0}, num[32]={0}, bairro[128]={0}, cidade[128]={0}, estado[64]={0}, cep[64]={0};
            char email[256]={0}, abertura[64]={0};

            GetWindowTextA(hRespNome,respNome,sizeof(respNome));
            GetWindowTextA(hRespCPF,respCPF,sizeof(respCPF));
            GetWindowTextA(hRespRG,respRG,sizeof(respRG));
            GetWindowTextA(hRespEmail,respEmail,sizeof(respEmail));
            GetWindowTextA(hEmpNome,empNome,sizeof(empNome));
            GetWindowTextA(hCNPJ,cnpj,sizeof(cnpj));
            GetWindowTextA(hRSocial,rsocial,sizeof(rsocial));
            GetWindowTextA(hFantasia,fantasia,sizeof(fantasia));
            GetWindowTextA(hTel,tel,sizeof(tel));
            GetWindowTextA(hRua,rua,sizeof(rua));
            GetWindowTextA(hNum,num,sizeof(num));
            GetWindowTextA(hBairro,bairro,sizeof(bairro));
            GetWindowTextA(hCidade,cidade,sizeof(cidade));
            GetWindowTextA(hEstado,estado,sizeof(estado));
            GetWindowTextA(hCEP,cep,sizeof(cep));
            GetWindowTextA(hEmail,email,sizeof(email));
            GetWindowTextA(hAbertura,abertura,sizeof(abertura));

            if (strlen(empNome)==0 || strlen(cnpj)==0) {
                MessageBoxA(hwnd,"Informe ao menos Nome da Empresa e CNPJ.","Aviso",MB_ICONWARNING);
                break;
            }

            // Regra2: bloqueia CNPJ duplicado
            if (EmpresaExistePorCNPJ(cnpj)) {
                MessageBoxA(hwnd, "CNPJ já cadastrado. Verifique os dados.", "Atenção", MB_ICONWARNING);
                break;
            }

            // Regra1: código único do cliente
            char codigo[16] = {0};
            if (!GerarCodigoCliente(codigo)) {
                MessageBoxA(hwnd,"Falha ao gerar código do cliente.","Erro",MB_ICONERROR);
                break;
            }

            // Regra3: criptografa CNPJ e grava como HEX no CSV
            char cnpjTmp[64];
#if defined(_MSC_VER)
            strncpy_s(cnpjTmp, sizeof(cnpjTmp), cnpj, _TRUNCATE);
#else
            strncpy(cnpjTmp, cnpj, sizeof(cnpjTmp)-1);
            cnpjTmp[sizeof(cnpjTmp)-1] = '\0';
#endif
            criptografar(cnpjTmp);
            char cnpjHex[128];
            // local hex helper in old version was removed; inline simple encoder here
            static const char* HEX = "0123456789ABCDEF";
            size_t L = strlen(cnpjTmp);
            if (sizeof(cnpjHex) > L*2) {
                for (size_t i=0;i<L;++i){ unsigned char b=(unsigned char)cnpjTmp[i]; cnpjHex[i*2]=HEX[(b>>4)&0xF]; cnpjHex[i*2+1]=HEX[b&0xF]; }
                cnpjHex[L*2]='\0';
            } else {
                cnpjHex[0]='\0';
            }

            CreateDirectoryA("data", NULL);
            FILE* f = fopen("data/clientes.txt","a");
            if (!f) { MessageBoxA(hwnd,"Erro ao abrir data/clientes.txt","Erro",MB_ICONERROR); break; }
            // formato: codigo;cnpjHEX;empresa;razao;fantasia;tel;email;respNome;respCPF;respRG;respEmail;rua;num;bairro;cidade;estado;cep;abertura
            fprintf(f,"%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s\n",
                codigo, cnpjHex, empNome, rsocial, fantasia, tel, email, respNome, respCPF, respRG, respEmail, rua, num, bairro, cidade, estado, cep, abertura);
            fclose(f);

            MessageBoxA(hwnd,"Cliente cadastrado com sucesso.","Sucesso",MB_ICONINFORMATION);
            DestroyWindow(hwnd);
        } break;
        case ID_CLI_CANCEL: DestroyWindow(hwnd); break;
        }
        break;
    case WM_CLOSE: DestroyWindow(hwnd); break;
    default: return DefWindowProc(hwnd,msg,wParam,lParam);
    }
    return 0;
}