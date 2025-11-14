/**
 * @file empresas_delete_gui.c
 * @brief Interface gráfica para exclusão de clientes
 */

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "empresas.h"

#ifdef ENABLE_CLOUD
#include "cloud_service.h"
#endif

#define ID_DEL_CNPJ 6001
#define ID_DEL_BTN     6002
#define ID_DEL_CANCEL  6003

static LRESULT CALLBACK DelClienteWndProc(HWND,UINT,WPARAM,LPARAM);

void AbrirJanelaExclusaoCliente(HWND parent)
{
 static const char* cls = "DelClienteClass";
    WNDCLASSEXA wc = { sizeof(wc) };
    wc.lpfnWndProc = DelClienteWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    if (!GetClassInfoExA(wc.hInstance, cls, &wc)) {
        RegisterClassExA(&wc);
    }

    CreateWindowExA(WS_EX_DLGMODALFRAME, cls, "Excluir Cliente",
        WS_VISIBLE | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 220,
        parent, NULL, wc.hInstance, NULL);
}

static LRESULT CALLBACK DelClienteWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static HWND hCNPJ;
    static HFONT hFont;
    
    switch (msg) {
    case WM_CREATE: {
      // Criar fonte
        hFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
        
        // Label instrução
      HWND hLabel = CreateWindowExA(0,"STATIC",
       "Digite o CNPJ do cliente que deseja excluir:",
WS_CHILD|WS_VISIBLE,
            20, 20, 450, 25, hwnd, 0, 0, 0);
        SendMessage(hLabel, WM_SETFONT, (WPARAM)hFont, TRUE);
        
        // Label CNPJ
        HWND hLabelCNPJ = CreateWindowExA(0,"STATIC","CNPJ:",
            WS_CHILD|WS_VISIBLE,
      20, 55, 80, 20, hwnd, 0, 0, 0);
        SendMessage(hLabelCNPJ, WM_SETFONT, (WPARAM)hFont, TRUE);
        
        // Campo CNPJ
        hCNPJ = CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","",
       WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,
      110, 52, 350, 26, hwnd, (HMENU)ID_DEL_CNPJ, 0, 0);
        SendMessage(hCNPJ, WM_SETFONT, (WPARAM)hFont, TRUE);
        SetFocus(hCNPJ);
  
        // Aviso
      HWND hAviso = CreateWindowExA(0,"STATIC",
       "?? Atenção: Esta ação não pode ser desfeita!",
         WS_CHILD|WS_VISIBLE,
      20, 90, 450, 20, hwnd, 0, 0, 0);
        SendMessage(hAviso, WM_SETFONT, (WPARAM)hFont, TRUE);
        
     // Botões
     HWND hBtnExcluir = CreateWindowExA(0,"BUTTON","??? Excluir Cliente",
          WS_CHILD|WS_VISIBLE|BS_DEFPUSHBUTTON,
 110, 130, 160, 40, hwnd, (HMENU)ID_DEL_BTN, 0, 0);
      SendMessage(hBtnExcluir, WM_SETFONT, (WPARAM)hFont, TRUE);
        
        HWND hBtnCancel = CreateWindowExA(0,"BUTTON","? Cancelar",
  WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,
            290, 130, 160, 40, hwnd, (HMENU)ID_DEL_CANCEL, 0, 0);
        SendMessage(hBtnCancel, WM_SETFONT, (WPARAM)hFont, TRUE);
    } break;
    
    case WM_COMMAND:
 switch (LOWORD(wParam)) {
        case ID_DEL_BTN: {
            char cnpj[64] = {0};
            GetWindowTextA(hCNPJ, cnpj, sizeof(cnpj));
        
         // Validar entrada
  if (strlen(cnpj) == 0) {
         MessageBoxA(hwnd,
   "Por favor, informe o CNPJ do cliente.",
           "Campo Obrigatório",
      MB_ICONWARNING);
      break;
            }
  
  // Verificar se cliente existe
  if (!EmpresaExistePorCNPJ(cnpj)) {
  MessageBoxA(hwnd,
               "Cliente não encontrado no sistema.\n\n"
       "Verifique se o CNPJ está correto.",
      "Cliente Não Encontrado",
    MB_ICONWARNING);
    break;
            }
    
// Confirmar exclusão
     char msgConfirm[512];
            sprintf_s(msgConfirm, sizeof(msgConfirm),
       "?? CONFIRMAÇÃO DE EXCLUSÃO ??\n\n"
           "Você está prestes a EXCLUIR o cliente:\n"
                "CNPJ: %s\n\n"
                "Esta ação irá:\n"
  "? Remover todos os dados do cliente\n"
   "? Excluir histórico de relatórios\n"
                "? Esta ação NÃO PODE ser desfeita\n\n"
"Tem certeza absoluta que deseja continuar?",
    cnpj);
       
     int result = MessageBoxA(hwnd, msgConfirm,
    "?? Confirmar Exclusão Permanente",
         MB_YESNO | MB_ICONEXCLAMATION | MB_DEFBUTTON2);
      
            if (result == IDYES) {
// Excluir localmente
  deletarEmpresa(cnpj);
   
#ifdef ENABLE_CLOUD
        // Tentar excluir da nuvem
  if (CloudService_IsOnline()) {
      CloudResponse response = {0};
 BOOL cloudDeleted = CloudService_DeleteCliente(cnpj, &response);
     
       if (!cloudDeleted) {
       char errMsg[768];
    sprintf_s(errMsg, sizeof(errMsg),
  "? Cliente excluído localmente\n\n"
           "?? Aviso: Não foi possível excluir da nuvem:\n%s\n\n"
      "O cliente será removido da nuvem na próxima sincronização.",
   response.errorMessage);
   MessageBoxA(hwnd, errMsg, "Exclusão Parcial", MB_ICONWARNING);
} else {
     MessageBoxA(hwnd,
     "? Cliente excluído com sucesso!\n\n"
 "O cliente foi removido do sistema local e da nuvem.",
        "Sucesso",
                  MB_ICONINFORMATION);
       }
      
            CloudService_FreeResponse(&response);
   } else {
#endif
      MessageBoxA(hwnd,
        "? Cliente excluído com sucesso!\n\n"
         "Nota: Modo offline - exclusão registrada apenas localmente.",
               "Sucesso",
             MB_ICONINFORMATION);
#ifdef ENABLE_CLOUD
    }
#endif
       
       DestroyWindow(hwnd);
   }
        } break;
        
        case ID_DEL_CANCEL:
  DestroyWindow(hwnd);
            break;
        }
        break;
    
    case WM_CLOSE:
  DestroyWindow(hwnd);
        break;
    
    case WM_DESTROY:
        if (hFont) DeleteObject(hFont);
        break;
        
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}
