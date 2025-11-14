#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h> // _countof
#include "criptografia.h"
#include "test_data.h"
#include "cloud_service.h"
// DESCOMENTAR APOS ADICIONAR residuos_mensais.h ao projeto:
// #include "residuos_mensais.h"

// IDs
#define ID_LOGIN_USER_EDIT  2001
#define ID_LOGIN_PASS_EDIT  2002
#define ID_LOGIN_BTN        2003
#define ID_LOGIN_CANCEL     2004

#define ID_MENU_CLIENTE     2101
#define ID_MENU_FUNC        2102
#define ID_MENU_REL_MENSAL  2103
#define ID_MENU_REL_GLOBAL  2104
#define ID_MENU_REL_LIST    2105
#define ID_MENU_RESIDUOS  2106
#define ID_MENU_ESTATISTICAS 2107
#define ID_MENU_SAIR        2199

// Forward
void AbrirTelaLogin(HWND parent);
static LRESULT CALLBACK LoginWndProc(HWND, UINT, WPARAM, LPARAM);
static void AbrirMenuInicial(HWND parent);
static LRESULT CALLBACK MenuWndProc(HWND, UINT, WPARAM, LPARAM);

// Declarações de janelas existentes
void AbrirJanelaRelatorioMensal(HWND hwndParent);
void AbrirJanelaRelatorioGlobal(HWND hwndParent);
void AbrirJanelaListagemRelatorios(HWND hwndParent);

// Novas telas (cadastros)
void AbrirJanelaCadastroCliente(HWND parent);
void AbrirJanelaCadastroFuncionario(HWND parent);

// DESCOMENTAR APOS ADICIONAR residuos_mensais.c ao projeto:
// Declarações externas (serão fornecidas por residuos_mensais_gui.c)
// void AbrirJanelaResiduoMensal(HWND hwndParent);
// void AbrirJanelaEstatisticasResiduos(HWND hwndParent);
// BOOL ResiduoMensal_VerificarPendenciasAtualizacao(void);

#ifndef _countof
#define _countof(arr) (sizeof(arr) / sizeof((arr)[0]))
#endif

static int ValidarLogin(const char* usuario, const char* senha)
{
    // Garante admin padrão se arquivo não existir
    CreateDirectoryA("data", NULL);

    FILE* f = fopen("data/usuarios.txt", "r");
    if (!f) {
        // cria admin: admin / admin123
        char salt[33]; gerar_salt(salt, sizeof(salt));
        char hash[32]; hash_senha("admin123", salt, hash, sizeof(hash));
        FILE* w = fopen("data/usuarios.txt", "w");
        if (w) {
            // formato: usuario;hash;salt;nome;cpf;rg;email
            fprintf(w, "admin;%s;%s;Administradores;;;;\n", hash, salt);
            fclose(w);
        }
        // compara com tentativa atual
        char htry[32]; hash_senha(senha, salt, htry, sizeof(htry));
        return (strcmp(usuario, "admin") == 0 && strcmp(htry, hash) == 0);
    }

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        // usuario;hash;salt;...
        char user[128] = {0}, hash[64] = {0}, salt[64] = {0};
        sscanf_s(line, " %127[^;];%63[^;];%63[^;]", user, (unsigned)_countof(user), hash, (unsigned)_countof(hash), salt, (unsigned)_countof(salt));
        if (_stricmp(user, usuario) == 0) {
            char htry[32]; hash_senha(senha, salt, htry, sizeof(htry));
            fclose(f);
            return strcmp(htry, hash) == 0;
        }
    }
    fclose(f);
    return 0;
}

void AbrirTelaLogin(HWND parent)
{
    static const char* cls = "LoginClass";
    WNDCLASSEXA wc = { sizeof(wc) };
    wc.lpfnWndProc = LoginWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassExA(&wc);

    CreateWindowExA(WS_EX_DLGMODALFRAME, cls, "Login",
        WS_VISIBLE | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 380, 220,
        parent, NULL, wc.hInstance, NULL);
}

static LRESULT CALLBACK LoginWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static HWND hUser, hPass;
    switch (msg) {
    case WM_CREATE:
        CreateWindowExA(0, "STATIC", "Usuario:", WS_CHILD|WS_VISIBLE, 20, 30, 80, 20, hwnd, 0, 0, 0);
        hUser = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,
            110, 28, 220, 22, hwnd, (HMENU)ID_LOGIN_USER_EDIT, 0, 0);
        CreateWindowExA(0, "STATIC", "Senha:", WS_CHILD|WS_VISIBLE, 20, 70, 80, 20, hwnd, 0, 0, 0);
        hPass = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD|WS_VISIBLE|ES_PASSWORD|ES_AUTOHSCROLL,
            110, 68, 220, 22, hwnd, (HMENU)ID_LOGIN_PASS_EDIT, 0, 0);
        CreateWindowExA(0, "BUTTON", "Entrar", WS_CHILD|WS_VISIBLE|BS_DEFPUSHBUTTON,
            110, 110, 90, 28, hwnd, (HMENU)ID_LOGIN_BTN, 0, 0);
        CreateWindowExA(0, "BUTTON", "Cancelar", WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
            240, 110, 90, 28, hwnd, (HMENU)ID_LOGIN_CANCEL, 0, 0);
        break;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_LOGIN_BTN: {
            char u[128]={0}, p[128]={0};
            GetWindowTextA(hUser, u, sizeof(u));
            GetWindowTextA(hPass, p, sizeof(p));
            if (ValidarLogin(u, p)) {
                DestroyWindow(hwnd);
                AbrirMenuInicial(GetParent(hwnd));
            } else {
                MessageBoxA(hwnd, "Usuario ou senha invalidos.", "Login", MB_ICONWARNING);
            }
        } break;
        case ID_LOGIN_CANCEL:
            DestroyWindow(hwnd);
            PostQuitMessage(0);
            break;
        }
        break;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        PostQuitMessage(0);
        break;
    default: return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

static void AbrirMenuInicial(HWND parent)
{
    static const char* cls = "MenuInicialClass";
    WNDCLASSEXA wc = { sizeof(wc) };
    wc.lpfnWndProc = MenuWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassExA(&wc);

    CreateWindowExA(WS_EX_DLGMODALFRAME, cls, "Menu Inicial - CoreGestao",
        WS_VISIBLE | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 520, 500,
        parent, NULL, wc.hInstance, NULL);
}

static LRESULT CALLBACK MenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_CREATE:
        // Titulo
        CreateWindowExA(0, "STATIC", "=== COREGESTAO - MENU PRINCIPAL ===",
          WS_CHILD|WS_VISIBLE|SS_CENTER,
            50,15,420,25, hwnd,0,0,0);
        
      // Cadastros
     CreateWindowExA(0, "BUTTON", "Cadastro de Clientes", WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
 90,60,340,40, hwnd, (HMENU)ID_MENU_CLIENTE,0,0);
        CreateWindowExA(0, "BUTTON", "Cadastro de Funcionarios", WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
     90,110,340,40, hwnd, (HMENU)ID_MENU_FUNC,0,0);
      
        // Separador
        CreateWindowExA(0, "STATIC", "--- RESIDUOS AMBIENTAIS ---",
     WS_CHILD|WS_VISIBLE|SS_CENTER,
   90,165,340,20, hwnd,0,0,0);
  
   // Atualizacao Mensal de Residuos
     CreateWindowExA(0, "BUTTON", "Atualizacao Mensal de Residuos",
    WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
    90,190,340,40, hwnd, (HMENU)ID_MENU_RESIDUOS,0,0);
        
        // Estatisticas de Residuos
   CreateWindowExA(0, "BUTTON", "Estatisticas de Residuos",
   WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
90,240,340,40, hwnd, (HMENU)ID_MENU_ESTATISTICAS,0,0);
        
        // Separador
        CreateWindowExA(0, "STATIC", "--- RELATORIOS ---",
          WS_CHILD|WS_VISIBLE|SS_CENTER,
       90,295,340,20, hwnd,0,0,0);
        
        // Relatorios
        CreateWindowExA(0, "BUTTON", "Relatorio Mensal", WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
            90,320,165,35, hwnd, (HMENU)ID_MENU_REL_MENSAL,0,0);
        CreateWindowExA(0, "BUTTON", "Relatorio Global", WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
         265,320,165,35, hwnd, (HMENU)ID_MENU_REL_GLOBAL,0,0);
        CreateWindowExA(0, "BUTTON", "Listagem de Relatorios", WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
      90,365,340,35, hwnd, (HMENU)ID_MENU_REL_LIST,0,0);
        
        // Sair
      CreateWindowExA(0, "BUTTON", "Sair", WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
        210,420,100,35, hwnd, (HMENU)ID_MENU_SAIR,0,0);
      break;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_MENU_CLIENTE:     AbrirJanelaCadastroCliente(hwnd); break;
        case ID_MENU_FUNC:      AbrirJanelaCadastroFuncionario(hwnd); break;
        // DESCOMENTAR APOS ADICIONAR residuos_mensais ao projeto:
        // case ID_MENU_RESIDUOS:    AbrirJanelaResiduoMensal(hwnd); break;
 // case ID_MENU_ESTATISTICAS: AbrirJanelaEstatisticasResiduos(hwnd); break;
case ID_MENU_REL_MENSAL:  AbrirJanelaRelatorioMensal(hwnd); break;
        case ID_MENU_REL_GLOBAL:  AbrirJanelaRelatorioGlobal(hwnd); break;
        case ID_MENU_REL_LIST:    AbrirJanelaListagemRelatorios(hwnd); break;
        case ID_MENU_SAIR:    DestroyWindow(hwnd); PostQuitMessage(0); break;
        }
        break;
    case WM_CLOSE: DestroyWindow(hwnd); PostQuitMessage(0); break;
    default: return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    (void)hInstance; (void)hPrevInstance; (void)lpCmdLine; (void)nCmdShow;

    // ???????????????????????????????????????????????????????
    // ? INICIALIZAR CLOUD SERVICE
 // ???????????????????????????????????????????????????????
    CloudConfig cloudConfig = {0};
    
    // ?? SUBSTITUA COM SUAS CREDENCIAIS REAIS DO FIREBASE
    // Veja docs/MANUAL_CLOUD.md para configuração
    strcpy_s(cloudConfig.apiKey, sizeof(cloudConfig.apiKey), "YOUR_FIREBASE_API_KEY");
    strcpy_s(cloudConfig.projectId, sizeof(cloudConfig.projectId), "your-project-id");
    cloudConfig.useCache = TRUE;
    cloudConfig.timeout = 30;
  
    if (CloudService_Init(&cloudConfig)) {
 // Verificar conectividade
        if (CloudService_IsOnline()) {
         // Conectado à internet e cloud configurado
            // MessageBoxA(NULL, "? Cloud conectado!", "CoreGestao", MB_ICONINFORMATION);
        } else {
       // Modo offline
 MessageBoxA(NULL, 
       "?? Modo Offline\n\n"
             "Sem conexão com internet.\n"
           "Dados serão salvos localmente e sincronizados quando conectar.",
           "CoreGestao", MB_ICONWARNING);
            CloudService_SetOfflineMode(TRUE);
        }
    }
    
    // ???????????????????????????????????????????????????????
    // GERAR DADOS DE TESTE
    // ???????????????????????????????????????????????????????
    // Gerar dados de teste (comentar após primeira execução se não quiser recriar)
// GerarArquivosTeste();
    
    // Executar testes unitários (descomentar para testar)
    // RodarTestesUnitarios();

    // ???????????????????????????????????????????????????????
    // VERIFICAR PENDÊNCIAS MENSAIS (Alertar no dia 5)
    // ? DESCOMENTAR APÓS ADICIONAR residuos_mensais ao projeto
    // ???????????????????????????????????????????????????????
    /*
    SYSTEMTIME st;
    GetLocalTime(&st);
    
    if (st.wDay == 5) {  // Alertar no dia 5 de cada mês
if (ResiduoMensal_VerificarPendenciasAtualizacao()) {
            MessageBoxA(NULL,
    "?? ATUALIZAÇÃO MENSAL PENDENTE!\n\n"
      "Há clientes sem atualização de resíduos neste mês.\n"
    "Por favor, atualize os dados.",
   "Resíduos Ambientais", MB_ICON_WARNING);
   }
 }
    */

    // ???????????????????????????????????????????????????????
    // INICIAR APLICAÇÃO
    // ???????????????????????????????????????????????????????
    AbrirTelaLogin(NULL);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
   DispatchMessage(&msg);
    }
    
    // ???????????????????????????????????????????????????????
    // CLEANUP
    // ???????????????????????????????????????????????????????
    CloudService_Cleanup();
 
    return (int)msg.wParam;
}