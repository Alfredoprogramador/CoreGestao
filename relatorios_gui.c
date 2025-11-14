#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "relatorios.h"
#include "criptografia.h"

// IDs dos controles - Janela de Registro
#define ID_CNPJ_EDIT            3001
#define ID_MES_EDIT             3002
#define ID_RESIDUOS_EDIT        3003
#define ID_CUSTO_EDIT           3004
#define ID_BTN_SALVAR_REL       3005
#define ID_BTN_CANCELAR_REL     3006

// IDs dos controles - Janela de Relatórios
#define ID_BTN_MENSAL           3010
#define ID_BTN_SEMESTRAL        3011
#define ID_BTN_GLOBAL           3012
#define ID_BTN_NOVO_REL         3013
#define ID_BTN_LISTAR           3014
#define ID_BTN_VOLTAR           3015

// IDs dos controles - Relatório Mensal
#define ID_MES_FILTRO_EDIT      3020
#define ID_BTN_FILTRAR          3021
#define ID_LISTBOX_RESULTADO    3022
#define ID_BTN_FECHAR           3023
#define ID_BTN_SALVAR_TXT       3024  

// Variáveis globais para controles
HWND hwndCNPJ, hwndMes, hwndResiduos, hwndCusto;

// Declarações das funções
LRESULT CALLBACK RelatorioMenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RelatorioRegistroWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RelatorioMensalWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RelatorioSemestralWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RelatorioGlobalWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RelatorioListagemWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Função principal para abrir menu de relatórios
static void AbrirJanelaRelatorio(HWND hwndParent) {
    static const char* className = "RelatorioMenuClass";
    
    // Registrar classe se necessário
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = RelatorioMenuWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = className;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    if (!GetClassInfoEx(GetModuleHandle(NULL), className, &wc)) {
        RegisterClassEx(&wc);
    }
    
    // Criar janela
    CreateWindowEx(
        WS_EX_DLGMODALFRAME,
        className,
        "Sistema de Relatórios",
        WS_VISIBLE | WS_SYSMENU | WS_CAPTION,
        CW_USEDEFAULT, CW_USEDEFAULT, 480, 420,
        hwndParent, NULL, GetModuleHandle(NULL), NULL
    );
}

// Procedimento da janela de menu de relatórios
LRESULT CALLBACK RelatorioMenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            // Título
            CreateWindowEx(
                0, "STATIC", "Módulo de Relatórios de Resíduos",
                WS_CHILD | WS_VISIBLE | SS_CENTER,
                50, 20, 380, 25,
                hwnd, NULL, NULL, NULL
            );
            
            // Botão Novo Relatório
            CreateWindowEx(
                0, "BUTTON", "Registrar Novo Relatório",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                90, 70, 300, 45,
                hwnd, (HMENU)ID_BTN_NOVO_REL, NULL, NULL
            );
            
            // Botão Relatório Mensal
            CreateWindowEx(
                0, "BUTTON", "Relatório Mensal",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                90, 130, 300, 40,
                hwnd, (HMENU)ID_BTN_MENSAL, NULL, NULL
            );
            
            // Botão Relatório Semestral
            CreateWindowEx(
                0, "BUTTON", "Relatório Semestral",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                90, 185, 300, 40,
                hwnd, (HMENU)ID_BTN_SEMESTRAL, NULL, NULL
            );
            
            // Botão Relatório Global
            CreateWindowEx(
                0, "BUTTON", "Relatório Global",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                90, 240, 300, 40,
                hwnd, (HMENU)ID_BTN_GLOBAL, NULL, NULL
            );
            
            // Botão Listar Todos
            CreateWindowEx(
                0, "BUTTON", "Listar Todos os Relatórios",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                90, 295, 300, 40,
                hwnd, (HMENU)ID_BTN_LISTAR, NULL, NULL
            );
            
            // Botão Voltar
            CreateWindowEx(
                0, "BUTTON", "Voltar",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                180, 350, 120, 35,
                hwnd, (HMENU)ID_BTN_VOLTAR, NULL, NULL
            );
            break;
        }
        
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_BTN_NOVO_REL:
                    AbrirJanelaRegistroRelatorio(hwnd);
                    break;
                    
                case ID_BTN_MENSAL:
                    AbrirJanelaRelatorioMensal(hwnd);
                    break;
                    
                case ID_BTN_SEMESTRAL:
                    AbrirJanelaRelatorioSemestral(hwnd);
                    break;
                    
                case ID_BTN_GLOBAL:
                    AbrirJanelaRelatorioGlobal(hwnd);
                    break;
                    
                case ID_BTN_LISTAR:
                    AbrirJanelaListagemRelatorios(hwnd);
                    break;
                    
                case ID_BTN_VOLTAR:
                    DestroyWindow(hwnd);
                    break;
            }
            break;
            
        case WM_CLOSE:
            DestroyWindow(hwnd);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// Janela de registro de novo relatório
void AbrirJanelaRegistroRelatorio(HWND hwndParent) {
    static const char* className = "RelatorioRegistroClass";
    
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = RelatorioRegistroWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = className;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    if (!GetClassInfoEx(GetModuleHandle(NULL), className, &wc)) {
        RegisterClassEx(&wc);
    }
    
    CreateWindowEx(
        WS_EX_DLGMODALFRAME,
        className,
        "Registrar Relatório de Resíduos",
        WS_VISIBLE | WS_SYSMENU | WS_CAPTION,
        CW_USEDEFAULT, CW_USEDEFAULT, 520, 380,
        hwndParent, NULL, GetModuleHandle(NULL), NULL
    );
}

LRESULT CALLBACK RelatorioRegistroWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            int y = 30;
            
            // CNPJ da empresa
            CreateWindowEx(0, "STATIC", "CNPJ da Empresa:", 
                          WS_CHILD | WS_VISIBLE, 20, y, 150, 20, 
                          hwnd, NULL, NULL, NULL);
            hwndCNPJ = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "", 
                                      WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 
                                      180, y, 300, 22, 
                                      hwnd, (HMENU)ID_CNPJ_EDIT, NULL, NULL);
            y += 45;
            
            // Mês de referência
            CreateWindowEx(0, "STATIC", "Mês (ex: 10/2025):", 
                          WS_CHILD | WS_VISIBLE, 20, y, 150, 20, 
                          hwnd, NULL, NULL, NULL);
            hwndMes = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "", 
                                     WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 
                                     180, y, 300, 22, 
                                     hwnd, (HMENU)ID_MES_EDIT, NULL, NULL);
            y += 45;
            
            // Resíduos tratados
            CreateWindowEx(0, "STATIC", "Resíduos Tratados (kg):", 
                          WS_CHILD | WS_VISIBLE, 20, y, 150, 20, 
                          hwnd, NULL, NULL, NULL);
            hwndResiduos = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "", 
                                          WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_NUMBER, 
                                          180, y, 300, 22, 
                                          hwnd, (HMENU)ID_RESIDUOS_EDIT, NULL, NULL);
            y += 45;
            
            // Custo estimado
            CreateWindowEx(0, "STATIC", "Custo Estimado (R$):", 
                          WS_CHILD | WS_VISIBLE, 20, y, 150, 20, 
                          hwnd, NULL, NULL, NULL);
            hwndCusto = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "", 
                                       WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 
                                       180, y, 300, 22, 
                                       hwnd, (HMENU)ID_CUSTO_EDIT, NULL, NULL);
            y += 60;
            
            // Instruções
            CreateWindowEx(0, "STATIC", 
                          "Observação: O CNPJ será criptografado ao salvar.", 
                          WS_CHILD | WS_VISIBLE | SS_CENTER, 
                          20, y, 460, 20, 
                          hwnd, NULL, NULL, NULL);
            y += 35;
            
            // Botões
            CreateWindowEx(0, "BUTTON", "Salvar Relatório", 
                          WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 
                          120, y, 130, 35, 
                          hwnd, (HMENU)ID_BTN_SALVAR_REL, NULL, NULL);
            CreateWindowEx(0, "BUTTON", "Cancelar", 
                          WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 
                          270, y, 130, 35, 
                          hwnd, (HMENU)ID_BTN_CANCELAR_REL, NULL, NULL);
            break;
        }
        
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_BTN_SALVAR_REL: {
                    Relatorio r = {0};
                    char bufferResiduos[50] = {0};
                    char bufferCusto[50] = {0};
                    
                    // Obter dados dos campos
                    GetWindowText(hwndCNPJ, r.cnpj, sizeof(r.cnpj));
                    GetWindowText(hwndMes, r.mes, sizeof(r.mes));
                    GetWindowText(hwndResiduos, bufferResiduos, sizeof(bufferResiduos));
                    GetWindowText(hwndCusto, bufferCusto, sizeof(bufferCusto));
                    
                    // Validações básicas
                    if (strlen(r.cnpj) == 0 || strlen(r.mes) == 0) {
                        MessageBox(hwnd, "Por favor, preencha todos os campos obrigatórios!", 
                                  "Atenção", MB_ICONWARNING);
                        break;
                    }
                    
                    // Converter strings para float
                    r.residuosTratados = (float)atof(bufferResiduos);
                    r.custoEstimado = (float)atof(bufferCusto);
                    
                    // Regra4: upsert mensal (cnpj+mes). A criptografia é feita dentro da função.
                    r.cnpj[strcspn(r.cnpj, "\r\n")] = '\0';
                    r.mes[strcspn(r.mes, "\r\n")] = '\0';
                    if (!AtualizarRelatorioMensal(r.cnpj, r.mes, r.residuosTratados, r.custoEstimado)) {
                        MessageBox(hwnd, "Erro ao salvar/atualizar relatório!", "Erro", MB_ICONERROR);
                        break;
                    }
                    
                    MessageBox(hwnd, "Relatório registrado/atualizado com sucesso!", 
                              "Sucesso", MB_ICONINFORMATION);
                    DestroyWindow(hwnd);
                    break;
                }
                
                case ID_BTN_CANCELAR_REL:
                    DestroyWindow(hwnd);
                    break;
            }
            break;
            
        case WM_CLOSE:
            DestroyWindow(hwnd);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// Janela de relatório mensal
void AbrirJanelaRelatorioMensal(HWND hwndParent) {
    static const char* className = "RelatorioMensalClass";
    
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = RelatorioMensalWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = className;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    if (!GetClassInfoEx(GetModuleHandle(NULL), className, &wc)) {
        RegisterClassEx(&wc);
    }
    
    CreateWindowEx(
        WS_EX_DLGMODALFRAME,
        className,
        "Relatório Mensal",
        WS_VISIBLE | WS_SYSMENU | WS_CAPTION,
        CW_USEDEFAULT, CW_USEDEFAULT, 600, 500,
        hwndParent, NULL, GetModuleHandle(NULL), NULL
    );
}

LRESULT CALLBACK RelatorioMensalWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND hwndMesFiltro, hwndListBox;
    
    switch (msg) {
        case WM_CREATE: {
            // Título
            CreateWindowEx(0, "STATIC", "Filtrar Relatórios por Mês", 
                          WS_CHILD | WS_VISIBLE | SS_CENTER, 
                          20, 20, 560, 25, hwnd, NULL, NULL, NULL);
            
            // Campo de filtro
            CreateWindowEx(0, "STATIC", "Mês (ex: 10/2025):", 
                          WS_CHILD | WS_VISIBLE, 20, 60, 140, 20, 
                          hwnd, NULL, NULL, NULL);
            hwndMesFiltro = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "", 
                                           WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 
                                           170, 58, 250, 22, 
                                           hwnd, (HMENU)ID_MES_FILTRO_EDIT, NULL, NULL);
            
            CreateWindowEx(0, "BUTTON", "Filtrar", 
                          WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 
                          440, 55, 120, 28, 
                          hwnd, (HMENU)ID_BTN_FILTRAR, NULL, NULL);
            
            // ListBox para resultados
            CreateWindowEx(0, "STATIC", "Resultados:", 
                          WS_CHILD | WS_VISIBLE, 20, 100, 560, 20, 
                          hwnd, NULL, NULL, NULL);
            hwndListBox = CreateWindowEx(WS_EX_CLIENTEDGE, "LISTBOX", "", 
                                         WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY, 
                                         20, 125, 560, 280, 
                                         hwnd, (HMENU)ID_LISTBOX_RESULTADO, NULL, NULL);
            
            // Botão Salvar TXT
            CreateWindowEx(0, "BUTTON", "Salvar TXT",
                           WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                           100, 425, 120, 35,
                           hwnd, (HMENU)ID_BTN_SALVAR_TXT, NULL, NULL);

            // Botão Fechar
            CreateWindowEx(0, "BUTTON", "Fechar", 
                          WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 
                          240, 425, 120, 35, 
                          hwnd, (HMENU)ID_BTN_FECHAR, NULL, NULL);
            break;
        }
        
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_BTN_FILTRAR: {
                    char mesFiltro[10] = {0};
                    GetWindowText(hwndMesFiltro, mesFiltro, sizeof(mesFiltro));
                    
                    // Limpar lista
                    SendMessage(hwndListBox, LB_RESETCONTENT, 0, 0);
                    
                    FILE* file = fopen("data/relatorios.txt", "rb");
                    if (file == NULL) {
                        MessageBox(hwnd, "Nenhum relatório encontrado!", 
                                  "Aviso", MB_ICONINFORMATION);
                        break;
                    }
                    
                    Relatorio r;
                    int contador = 0;
                    float totalResiduos = 0.0f;
                    float totalCusto = 0.0f;
                    char buffer[256];
                    
                    while (fread(&r, sizeof(Relatorio), 1, file) == 1) {
                        // Remover quebras de linha
                        r.mes[strcspn(r.mes, "\r\n")] = '\0';
                        
                        if (strlen(mesFiltro) == 0 || strcmp(r.mes, mesFiltro) == 0) {
                            sprintf_s(buffer, sizeof(buffer), "Mês: %s | Resíduos: %.2f kg | Custo: R$ %.2f", 
                                   r.mes, r.residuosTratados, r.custoEstimado);
                            SendMessage(hwndListBox, LB_ADDSTRING, 0, (LPARAM)buffer);
                            contador++;
                            totalResiduos += r.residuosTratados;
                            totalCusto += r.custoEstimado;
                        }
                    }
                    fclose(file);
                    
                    // Adicionar totais
                    if (contador > 0) {
                        SendMessage(hwndListBox, LB_ADDSTRING, 0, (LPARAM)"");
                        sprintf_s(buffer, sizeof(buffer), "TOTAL DE REGISTROS: %d", contador);
                        SendMessage(hwndListBox, LB_ADDSTRING, 0, (LPARAM)buffer);
                        sprintf_s(buffer, sizeof(buffer), "TOTAL DE RESÍDUOS: %.2f kg", totalResiduos);
                        SendMessage(hwndListBox, LB_ADDSTRING, 0, (LPARAM)buffer);
                        sprintf_s(buffer, sizeof(buffer), "CUSTO TOTAL: R$ %.2f", totalCusto);
                        SendMessage(hwndListBox, LB_ADDSTRING, 0, (LPARAM)buffer);
                    } else {
                        SendMessage(hwndListBox, LB_ADDSTRING, 0, 
                                   (LPARAM)"Nenhum relatório encontrado para este mês.");
                    }
                    break;
                }
                
                case ID_BTN_SALVAR_TXT: {
                    int count = (int)SendMessage(hwndListBox, LB_GETCOUNT, 0, 0);
                    if (count <= 0) {
                        MessageBox(hwnd, "Nada para exportar. Faça um filtro primeiro.", "Aviso", MB_ICONINFORMATION);
                        break;
                    }

                    // Garante a pasta "data"
                    CreateDirectoryA("data", NULL);

                    char mesFiltro[16] = {0};
                    GetWindowText(hwndMesFiltro, mesFiltro, sizeof(mesFiltro));
                    char path[260] = {0};
                    if (strlen(mesFiltro) > 0) {
                        sprintf_s(path, sizeof(path), "data/relatorio_mensal_%s.txt", mesFiltro);
                    } else {
                        sprintf_s(path, sizeof(path), "data/relatorio_mensal.txt");
                    }

                    FILE* out = fopen(path, "w");
                    if (!out) {
                        MessageBox(hwnd, "Falha ao criar arquivo TXT.", "Erro", MB_ICONERROR);
                        break;
                    }

                    // Cabeçalho
                    fprintf(out, "RELATORIO MENSAL%s%s\n",
                            strlen(mesFiltro) ? " - " : "",
                            strlen(mesFiltro) ? mesFiltro : "");
                    fprintf(out, "----------------------------------------\n");

                    // Exporta cada linha do ListBox
                    for (int i = 0; i < count; ++i) {
                        // Tamanho do texto
                        LRESULT len = SendMessage(hwndListBox, LB_GETTEXTLEN, (WPARAM)i, 0);
                        if (len == LB_ERR) continue;
                        int buflen = (int)len + 2;
                        char* line = (char*)malloc(buflen);
                        if (!line) continue;

                        SendMessage(hwndListBox, LB_GETTEXT, (WPARAM)i, (LPARAM)line);
                        fprintf(out, "%s\n", line);
                        free(line);
                    }
                    fclose(out);

                    MessageBox(hwnd, "Relatório exportado para TXT com sucesso.", "Sucesso", MB_ICONINFORMATION);
                    break;
                }
                
                case ID_BTN_FECHAR:
                    DestroyWindow(hwnd);
                    break;
            }
            break;
            
        case WM_CLOSE:
            DestroyWindow(hwnd);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// Janela de relatório semestral
void AbrirJanelaRelatorioSemestral(HWND hwndParent) {
    MessageBox(hwndParent, 
              "Relatório Semestral\n\n"
              "Esta funcionalidade agregará dados por semestre:\n"
              "- 1º Semestre: Janeiro a Junho\n"
              "- 2º Semestre: Julho a Dezembro\n\n"
              "Implementação em desenvolvimento...",
              "Relatório Semestral", 
              MB_ICONINFORMATION);
}

// Janela de relatório global
void AbrirJanelaRelatorioGlobal(HWND hwndParent) {
    FILE* file = fopen("data/relatorios.txt", "rb");
    if (file == NULL) {
        MessageBox(hwndParent, "Nenhum relatório encontrado!", 
                  "Aviso", MB_ICONINFORMATION);
        return;
    }
    
    Relatorio r;
    int totalRegistros = 0;
    float totalResiduos = 0.0f;
    float totalCusto = 0.0f;
    
    while (fread(&r, sizeof(Relatorio), 1, file) == 1) {
        totalRegistros++;
        totalResiduos += r.residuosTratados;
        totalCusto += r.custoEstimado;
    }
    fclose(file);
    
    char mensagem[512];
    sprintf_s(mensagem, sizeof(mensagem),
           "=== RELATÓRIO GLOBAL ===\n\n"
           "Total de Registros: %d\n\n"
           "Total de Resíduos Tratados: %.2f kg\n\n"
           "Custo Total Estimado: R$ %.2f\n\n"
           "Média de Resíduos por Registro: %.2f kg\n\n"
           "Média de Custo por Registro: R$ %.2f",
           totalRegistros,
           totalResiduos,
           totalCusto,
           totalRegistros > 0 ? totalResiduos / totalRegistros : 0.0f,
           totalRegistros > 0 ? totalCusto / totalRegistros : 0.0f);
    
    MessageBox(hwndParent, mensagem, "Relatório Global", MB_ICONINFORMATION);
}

// Janela de listagem completa
void AbrirJanelaListagemRelatorios(HWND hwndParent) {
    static const char* className = "RelatorioListagemClass";
    
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = RelatorioListagemWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = className;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    if (!GetClassInfoEx(GetModuleHandle(NULL), className, &wc)) {
        RegisterClassEx(&wc);
    }
    
    CreateWindowEx(
        WS_EX_DLGMODALFRAME,
        className,
        "Listagem de Todos os Relatórios",
        WS_VISIBLE | WS_SYSMENU | WS_CAPTION,
        CW_USEDEFAULT, CW_USEDEFAULT, 650, 500,
        hwndParent, NULL, GetModuleHandle(NULL), NULL
    );
}

LRESULT CALLBACK RelatorioListagemWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND hwndListBox;
    
    switch (msg) {
        case WM_CREATE: {
            // Título
            CreateWindowEx(0, "STATIC", "Todos os Relatórios Cadastrados", 
                          WS_CHILD | WS_VISIBLE | SS_CENTER, 
                          20, 20, 610, 25, hwnd, NULL, NULL, NULL);
            
            // ListBox
            hwndListBox = CreateWindowEx(WS_EX_CLIENTEDGE, "LISTBOX", "", 
                                         WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY, 
                                         20, 55, 610, 360, 
                                         hwnd, (HMENU)ID_LISTBOX_RESULTADO, NULL, NULL);
            
            // Carregar todos os relatórios
            FILE* file = fopen("data/relatorios.txt", "rb");
            if (file != NULL) {
                Relatorio r;
                char buffer[256];
                int contador = 0;
                
                while (fread(&r, sizeof(Relatorio), 1, file) == 1) {
                    r.mes[strcspn(r.mes, "\r\n")] = '\0';
                    sprintf_s(buffer, sizeof(buffer), "[%d] Mês: %s | Resíduos: %.2f kg | Custo: R$ %.2f", 
                           ++contador, r.mes, r.residuosTratados, r.custoEstimado);
                    SendMessage(hwndListBox, LB_ADDSTRING, 0, (LPARAM)buffer);
                }
                fclose(file);
                
                if (contador == 0) {
                    SendMessage(hwndListBox, LB_ADDSTRING, 0, 
                               (LPARAM)"Nenhum relatório cadastrado.");
                }
            } else {
                SendMessage(hwndListBox, LB_ADDSTRING, 0, 
                           (LPARAM)"Erro ao abrir arquivo de relatórios.");
            }
            
            // Botão Fechar
            CreateWindowEx(0, "BUTTON", "Fechar", 
                          WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 
                          265, 430, 120, 35, 
                          hwnd, (HMENU)ID_BTN_FECHAR, NULL, NULL);
            break;
        }
        
        case WM_COMMAND:
            if (LOWORD(wParam) == ID_BTN_FECHAR) {
                DestroyWindow(hwnd);
            }
            break;
            
        case WM_CLOSE:
            DestroyWindow(hwnd);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}