#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "criptografia.h"

// IDs
#define ID_FUNC_NOME     4201
#define ID_FUNC_CPF      4202
#define ID_FUNC_RG       4203
#define ID_FUNC_EMAIL    4204
#define ID_FUNC_USER     4205
#define ID_FUNC_PASS     4206
#define ID_FUNC_SALVAR   4210
#define ID_FUNC_CANCEL   4211

static LRESULT CALLBACK CadFuncWndProc(HWND, UINT, WPARAM, LPARAM);

void AbrirJanelaCadastroFuncionario(HWND parent)
{
    static const char* cls = "CadFuncClass";
    WNDCLASSEXA wc = { sizeof(wc) };
    wc.lpfnWndProc = CadFuncWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassExA(&wc);

    CreateWindowExA(WS_EX_DLGMODALFRAME, cls, "Cadastro de Funcionário",
        WS_VISIBLE | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 520, 360,
        parent, NULL, wc.hInstance, NULL);
}

static LRESULT CALLBACK CadFuncWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static HWND hNome,hCPF,hRG,hEmail,hUser,hPass;
    switch (msg) {
    case WM_CREATE: {
        int y=20;
        CreateWindowExA(0,"STATIC","Nome:",WS_CHILD|WS_VISIBLE,20,y,120,20,hwnd,0,0,0);
        hNome=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","",WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,150,y,330,22,hwnd,(HMENU)ID_FUNC_NOME,0,0); y+=30;
        CreateWindowExA(0,"STATIC","CPF:",WS_CHILD|WS_VISIBLE,20,y,120,20,hwnd,0,0,0);
        hCPF=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","",WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,150,y,180,22,hwnd,(HMENU)ID_FUNC_CPF,0,0); y+=30;
        CreateWindowExA(0,"STATIC","RG:",WS_CHILD|WS_VISIBLE,20,y,120,20,hwnd,0,0,0);
        hRG=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","",WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,150,y,180,22,hwnd,(HMENU)ID_FUNC_RG,0,0); y+=30;
        CreateWindowExA(0,"STATIC","E-mail:",WS_CHILD|WS_VISIBLE,20,y,120,20,hwnd,0,0,0);
        hEmail=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","",WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,150,y,330,22,hwnd,(HMENU)ID_FUNC_EMAIL,0,0); y+=30;
        CreateWindowExA(0,"STATIC","Usuário:",WS_CHILD|WS_VISIBLE,20,y,120,20,hwnd,0,0,0);
        hUser=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","",WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,150,y,180,22,hwnd,(HMENU)ID_FUNC_USER,0,0); y+=30;
        CreateWindowExA(0,"STATIC","Senha:",WS_CHILD|WS_VISIBLE,20,y,120,20,hwnd,0,0,0);
        hPass=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","",WS_CHILD|WS_VISIBLE|ES_PASSWORD|ES_AUTOHSCROLL,150,y,180,22,hwnd,(HMENU)ID_FUNC_PASS,0,0); y+=40;

        CreateWindowExA(0,"BUTTON","Salvar",WS_CHILD|WS_VISIBLE|BS_DEFPUSHBUTTON,150,y,110,32,hwnd,(HMENU)ID_FUNC_SALVAR,0,0);
        CreateWindowExA(0,"BUTTON","Cancelar",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,280,y,110,32,hwnd,(HMENU)ID_FUNC_CANCEL,0,0);
    } break;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_FUNC_SALVAR: {
            char nome[256]={0}, cpf[64]={0}, rg[64]={0}, email[256]={0}, user[128]={0}, pass[128]={0};
            GetWindowTextA(hNome, nome, sizeof(nome));
            GetWindowTextA(hCPF, cpf, sizeof(cpf));
            GetWindowTextA(hRG, rg, sizeof(rg));
            GetWindowTextA(hEmail, email, sizeof(email));
            GetWindowTextA(hUser, user, sizeof(user));
            GetWindowTextA(hPass, pass, sizeof(pass));

            if (strlen(user)==0 || strlen(pass)==0 || strlen(nome)==0) {
                MessageBoxA(hwnd,"Preencha ao menos Nome, Usuário e Senha.","Aviso",MB_ICONWARNING);
                break;
            }

            CreateDirectoryA("data", NULL);
            char salt[33]; gerar_salt(salt, sizeof(salt));
            char hash[32]; hash_senha(pass, salt, hash, sizeof(hash));

            FILE* f = fopen("data/usuarios.txt","a");
            if (!f) { MessageBoxA(hwnd,"Erro ao abrir data/usuarios.txt","Erro",MB_ICONERROR); break; }
            fprintf(f, "%s;%s;%s;%s;%s;%s;%s\n", user, hash, salt, nome, cpf, rg, email);
            fclose(f);

            MessageBoxA(hwnd,"Funcionário cadastrado com sucesso.","Sucesso",MB_ICONINFORMATION);
            DestroyWindow(hwnd);
        } break;
        case ID_FUNC_CANCEL: DestroyWindow(hwnd); break;
        }
        break;
    case WM_CLOSE: DestroyWindow(hwnd); break;
    default: return DefWindowProc(hwnd,msg,wParam,lParam);
    }
    return 0;
}