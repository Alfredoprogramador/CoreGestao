/**
 * @file cloud_service.c
 * @brief Implementação do serviço cloud usando WinHTTP
 * @version 1.0.1 - CORRIGIDO
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winhttp.h>
#include <wininet.h>   // ? ADICIONAR: Para InternetGetConnectedState
#include <stdio.h>
#include <stdlib.h>    // ? ADICIONAR: Para malloc, free, realloc
#include <string.h>
#include "cloud_service.h"

#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "wininet.lib")  // ? ADICIONAR: Biblioteca WinInet

// ???????????????????????????????????????????????????????
// CONFIGURAÇÃO
// ??????????????????????????????????????????????????????? Armando abril 2023

// ?? SUBSTITUA COM SUAS CREDENCIAIS REAIS
#define FIREBASE_API_KEY        "YOUR_FIREBASE_API_KEY"
#define FIREBASE_PROJECT_ID     "your-project-id"
#define FIREBASE_AUTH_DOMAIN    "your-project-id.firebaseapp.com"
#define FIREBASE_DATABASE_URL   "https://your-project-id.firebaseio.com"
#define FIREBASE_STORAGE_BUCKET "your-project-id.appspot.com"

// URLs da API Firebase
#define FIREBASE_AUTH_URL       L"identitytoolkit.googleapis.com"
#define FIREBASE_FIRESTORE_URL  L"firestore.googleapis.com"
#define FIREBASE_STORAGE_URL    L"firebasestorage.googleapis.com"

// ???????????????????????????????????????????????????????
// VARIÁVEIS GLOBAIS
// ???????????????????????????????????????????????????????

static CloudConfig g_config = {0};
static CloudUser g_currentUser = {0};
static char g_lastError[512] = {0};
static BOOL g_initialized = FALSE;
static BOOL g_offlineMode = FALSE;
static int g_timeout = 30; // segundos

// ???????????????????????????????????????????????????????
// FUNÇÕES AUXILIARES HTTP
// ???????????????????????????????????????????????????????

typedef struct {
    char* data;
    size_t size;
    size_t capacity;
} HttpBuffer;

static void HttpBuffer_Init(HttpBuffer* buffer) {
    buffer->data = (char*)malloc(4096);
    buffer->size = 0;
    buffer->capacity = 4096;
}

static void HttpBuffer_Append(HttpBuffer* buffer, const char* data, size_t size) {
    // Verifica se a soma pode causar overflow
    if (size > SIZE_MAX - buffer->size) {
        // Não é possível alocar, evita overflow
        return;
    }
    size_t newSize = buffer->size + size;
    if (newSize >= buffer->capacity) {
        // Corrigido: Verifica overflow na multiplicação
        size_t newCapacity = buffer->capacity;
        while (newCapacity < newSize) {
            if (newCapacity > SIZE_MAX / 2) {
                newCapacity = SIZE_MAX;
                break;
            }
            newCapacity *= 2;
        }
        // Adiciona verificação de overflow no realloc
        if (newCapacity < newSize) {
            // Não é possível alocar, evita overflow
            return;
        }
        char* newData = (char*)realloc(buffer->data, newCapacity);
        if (!newData) {
            // Falha ao alocar memória
            return;
        }
        buffer->data = newData;
        buffer->capacity = newCapacity;
    }
    memcpy(buffer->data + buffer->size, data, size);
    buffer->size += size;
}

static void HttpBuffer_Free(HttpBuffer* buffer) {
    if (buffer->data) {
        free(buffer->data);
        buffer->data = NULL;
    }
    buffer->size = 0;
    buffer->capacity = 0;
}

/**
 * Realizar requisição HTTP
 */
static BOOL HttpRequest(
    const WCHAR* server,
    const WCHAR* path,
    const WCHAR* method,
    const char* postData,
    CloudResponse* response)
{
    HINTERNET hSession = NULL;
    HINTERNET hConnect = NULL;
    HINTERNET hRequest = NULL;
    BOOL result = FALSE;
    HttpBuffer buffer;
    HttpBuffer_Init(&buffer);

    // Criar sessão
    hSession = WinHttpOpen(
        L"CoreGestao/1.0",
        WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS,
        0);

    if (!hSession) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Falha ao criar sessão HTTP");
        goto cleanup;
    }

    // Timeout
    DWORD timeout = g_timeout * 1000;
    WinHttpSetTimeouts(hSession, timeout, timeout, timeout, timeout);

    // Conectar ao servidor
    hConnect = WinHttpConnect(hSession, server, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConnect) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Falha ao conectar ao servidor");
        goto cleanup;
    }

    // Abrir requisição
    hRequest = WinHttpOpenRequest(
        hConnect,
        method,
        path,
        NULL,
        WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES,
        WINHTTP_FLAG_SECURE);

    if (!hRequest) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Falha ao criar requisição");
        goto cleanup;
    }

    // Headers
    const WCHAR* headers = L"Content-Type: application/json\r\n";
    WinHttpAddRequestHeaders(hRequest, headers, -1, WINHTTP_ADDREQ_FLAG_ADD);

    // Enviar requisição
    DWORD postDataSize = postData ? (DWORD)strlen(postData) : 0;
    if (!WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                            (LPVOID)postData, postDataSize, postDataSize, 0)) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Falha ao enviar requisição");
        goto cleanup;
    }

    // Receber resposta
    if (!WinHttpReceiveResponse(hRequest, NULL)) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Falha ao receber resposta");
        goto cleanup;
    }

    // Status code
    DWORD statusCode = 0;
    DWORD statusCodeSize = sizeof(statusCode);
    WinHttpQueryHeaders(hRequest,
                        WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                        NULL,
                        &statusCode,
                        &statusCodeSize,
                        NULL);

    // Ler corpo da resposta
    DWORD bytesAvailable = 0;
    do {
        bytesAvailable = 0;
        if (!WinHttpQueryDataAvailable(hRequest, &bytesAvailable))
            break;

        if (bytesAvailable > 0) {
            char* tempBuf = (char*)malloc(bytesAvailable + 1);
            DWORD bytesRead = 0;
            if (WinHttpReadData(hRequest, tempBuf, bytesAvailable, &bytesRead)) {
                HttpBuffer_Append(&buffer, tempBuf, bytesRead);
            }
            free(tempBuf);
        }
    } while (bytesAvailable > 0);

    // Preencher resposta
    response->statusCode = (int)statusCode;
    response->dataSize = buffer.size;
    if (buffer.size > 0) {
        response->data = (char*)malloc(buffer.size + 1);
        memcpy(response->data, buffer.data, buffer.size);
        response->data[buffer.size] = '\0';
    } else {
        response->data = NULL;
    }

    response->success = (statusCode >= 200 && statusCode < 300);
    
    if (!response->success && buffer.size > 0) {
        strncpy_s(response->errorMessage, sizeof(response->errorMessage), 
                  buffer.data, _TRUNCATE);
    }

    result = TRUE;

cleanup:
    HttpBuffer_Free(&buffer);
    if (hRequest) WinHttpCloseHandle(hRequest);
    if (hConnect) WinHttpCloseHandle(hConnect);
    if (hSession) WinHttpCloseHandle(hSession);

    return result;
}

// ???????????????????????????????????????????????????????
// INICIALIZAÇÃO
// ???????????????????????????????????????????????????????

BOOL CloudService_Init(const CloudConfig* config) {
    if (g_initialized) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Serviço já inicializado");
        return FALSE;
    }

    if (!config) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Configuração inválida");
        return FALSE;
    }

    memcpy(&g_config, config, sizeof(CloudConfig));
    g_initialized = TRUE;
    g_offlineMode = FALSE;

    //  usar padrão (para testes)
    if (strlen(g_config.apiKey) == 0) {
        strcpy_s(g_config.apiKey, sizeof(g_config.apiKey), FIREBASE_API_KEY);
    }
    if (strlen(g_config.projectId) == 0) {
        strcpy_s(g_config.projectId, sizeof(g_config.projectId), FIREBASE_PROJECT_ID);
    }

    return TRUE;
}

void CloudService_Cleanup(void) {
    memset(&g_currentUser, 0, sizeof(g_currentUser));
    memset(&g_config, 0, sizeof(g_config));
    g_initialized = FALSE;
}

BOOL CloudService_IsOnline(void) {
    if (g_offlineMode) return FALSE;

    DWORD flags;
    return InternetGetConnectedState(&flags, 0);
}

// ???????????????????????????????????????????????????????
// AUTENTICAÇÃO (FIREBASE)
// ???????????????????????????????????????????????????????

BOOL CloudService_Login(const char* email, const char* password, CloudUser* outUser) {
    if (!g_initialized) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Serviço não inicializado");
        return FALSE;
    }

    if (!CloudService_IsOnline()) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Sem conexão com internet");
        return FALSE;
    }

    // Montar JSON do corpo da requisição
    char postData[1024];
    sprintf_s(postData, sizeof(postData),
              "{\"email\":\"%s\",\"password\":\"%s\",\"returnSecureToken\":true}",
              email, password);

    // Montar path
    WCHAR path[512];
    swprintf_s(path, 512, L"/v1/accounts:signInWithPassword?key=%S", g_config.apiKey);

    // Fazer requisição
    CloudResponse response = {0};
    if (!HttpRequest(FIREBASE_AUTH_URL, path, L"POST", postData, &response)) {
        return FALSE;
    }

    if (!response.success) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Login falhou");
        CloudService_FreeResponse(&response);
        return FALSE;
    }

    // Parsear resposta (simplificado - em produção use biblioteca JSON)
    // Procurar por "idToken" na resposta
    if (response.data && strstr(response.data, "idToken")) {
        // Extrair token (implementação simplificada)
        char* tokenStart = strstr(response.data, "\"idToken\":\"");
        if (tokenStart) {
            tokenStart += 11; // pular "idToken":"
            char* tokenEnd = strchr(tokenStart, '"');
            if (tokenEnd) {
                size_t tokenLen = tokenEnd - tokenStart;
                if (tokenLen < sizeof(outUser->token)) {
                    strncpy_s(outUser->token, sizeof(outUser->token), tokenStart, tokenLen);
                    outUser->authenticated = TRUE;
                    strcpy_s(outUser->email, sizeof(outUser->email), email);
                    
                    // Copiar para usuário global
                    memcpy(&g_currentUser, outUser, sizeof(CloudUser));
                    
                    CloudService_FreeResponse(&response);
                    return TRUE;
                }
            }
        }
    }

    CloudService_FreeResponse(&response);
    strcpy_s(g_lastError, sizeof(g_lastError), "Falha ao parsear resposta");
    return FALSE;
}

BOOL CloudService_Register(const char* email, const char* password, const char* displayName, CloudUser* outUser) {
    if (!g_initialized) return FALSE;
    if (!CloudService_IsOnline()) return FALSE;

    // Montar JSON
    char postData[1024];
    sprintf_s(postData, sizeof(postData),
              "{\"email\":\"%s\",\"password\":\"%s\",\"displayName\":\"%s\",\"returnSecureToken\":true}",
              email, password, displayName ? displayName : "");

    // Path
    WCHAR path[512];
    swprintf_s(path, 512, L"/v1/accounts:signUp?key=%S", g_config.apiKey);

    // Requisição
    CloudResponse response = {0};
    if (!HttpRequest(FIREBASE_AUTH_URL, path, L"POST", postData, &response)) {
        return FALSE;
    }

    BOOL result = response.success;
    
    if (result && outUser) {
        // Parsear resposta semelhante ao Login
        // ... (implementação semelhante)
        strcpy_s(outUser->email, sizeof(outUser->email), email);
        if (displayName) {
            strcpy_s(outUser->displayName, sizeof(outUser->displayName), displayName);
        }
        outUser->authenticated = TRUE;
    }

    CloudService_FreeResponse(&response);
    return result;
}

BOOL CloudService_Logout(void) {
    memset(&g_currentUser, 0, sizeof(g_currentUser));
    return TRUE;
}

BOOL CloudService_GetCurrentUser(CloudUser* outUser) {
    if (!g_currentUser.authenticated) {
        return FALSE;
    }
    memcpy(outUser, &g_currentUser, sizeof(CloudUser));
    return TRUE;
}

BOOL CloudService_ValidateToken(const char* token) {
    // TODO: Validar token com Firebase
    return (token && strlen(token) > 0);
}

// ???????????????????????????????????????????????????????
// BANCO DE DADOS (FIRESTORE)
// ???????????????????????????????????????????????????????

BOOL CloudService_Create(const char* collection, const char* documentId, const char* jsonData, CloudResponse* response) {
    if (!g_initialized) return FALSE;
    if (!CloudService_IsOnline()) return FALSE;
    if (!g_currentUser.authenticated) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Usuário não autenticado");
        return FALSE;
    }

    // Montar path
    WCHAR path[1024];
    if (documentId) {
        swprintf_s(path, 1024, 
                   L"/v1/projects/%S/databases/(default)/documents/%S/%S?key=%S",
                   g_config.projectId, collection, documentId, g_config.apiKey);
    } else {
        swprintf_s(path, 1024,
                   L"/v1/projects/%S/databases/(default)/documents/%S?key=%S",
                   g_config.projectId, collection, g_config.apiKey);
    }

    // Envolver JSON em formato Firestore
    char* firestoreJson = (char*)malloc(strlen(jsonData) + 256);
    sprintf_s(firestoreJson, strlen(jsonData) + 256,
              "{\"fields\":{%s}}", jsonData);

    BOOL result = HttpRequest(FIREBASE_FIRESTORE_URL, path, 
                              documentId ? L"PATCH" : L"POST", 
                              firestoreJson, response);

    free(firestoreJson);
    return result;
}

BOOL CloudService_Read(const char* collection, const char* documentId, CloudResponse* response) {
    if (!g_initialized) return FALSE;
    if (!CloudService_IsOnline()) return FALSE;

    WCHAR path[1024];
    swprintf_s(path, 1024,
               L"/v1/projects/%S/databases/(default)/documents/%S/%S?key=%S",
               g_config.projectId, collection, documentId, g_config.apiKey);

    return HttpRequest(FIREBASE_FIRESTORE_URL, path, L"GET", NULL, response);
}

BOOL CloudService_Update(const char* collection, const char* documentId, const char* jsonData, CloudResponse* response) {
    // Similar ao Create, mas com PATCH
    return CloudService_Create(collection, documentId, jsonData, response);
}

BOOL CloudService_Delete(const char* collection, const char* documentId, CloudResponse* response) {
    if (!g_initialized) return FALSE;
    if (!CloudService_IsOnline()) return FALSE;

    WCHAR path[1024];
    swprintf_s(path, 1024,
               L"/v1/projects/%S/databases/(default)/documents/%S/%S?key=%S",
               g_config.projectId, collection, documentId, g_config.apiKey);

    return HttpRequest(FIREBASE_FIRESTORE_URL, path, L"DELETE", NULL, response);
}

BOOL CloudService_List(const char* collection, int limit, CloudResponse* response) {
    if (!g_initialized) return FALSE;
    if (!CloudService_IsOnline()) return FALSE;

    WCHAR path[1024];
    if (limit > 0) {
        swprintf_s(path, 1024,
                   L"/v1/projects/%S/databases/(default)/documents/%S?pageSize=%d&key=%S",
                   g_config.projectId, collection, limit, g_config.apiKey);
    } else {
        swprintf_s(path, 1024,
                   L"/v1/projects/%S/databases/(default)/documents/%S?key=%S",
                   g_config.projectId, collection, g_config.apiKey);
    }

    return HttpRequest(FIREBASE_FIRESTORE_URL, path, L"GET", NULL, response);
}

BOOL CloudService_Query(const char* collection, const char* whereField, const char* whereOperator, const char* whereValue, CloudResponse* response) {
    // TODO: Implementar query estruturada do Firestore
    // Por enquanto, usar List e filtrar localmente
    return CloudService_List(collection, 0, response);
}

// ???????????????????????????????????????????????????????
// SINCRONIZAÇÃO
// ???????????????????????????????????????????????????????

BOOL CloudService_Sync(BOOL uploadLocal, BOOL downloadCloud) {
    if (!CloudService_IsOnline()) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Sem conexão para sincronizar");
        return FALSE;
    }

    BOOL success = TRUE;

    if (uploadLocal) {
        success &= CloudService_SyncUsuarios();
        success &= CloudService_SyncClientes();
        success &= CloudService_SyncRelatorios();
    }

    if (downloadCloud) {
        // TODO: Baixar dados da nuvem e mesclar com locais
    }

    return success;
}

BOOL CloudService_SyncUsuarios(void) {
    // TODO: Ler data/usuarios.txt e enviar cada usuário para Firestore
    // Exemplo simplificado:
    
    FILE* f = fopen("data/usuarios.txt", "r");
    if (!f) return FALSE;

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        // Parsear linha
        // Converter para JSON
        // CloudService_Create("usuarios", NULL, json, &response)
    }

    fclose(f);
    return TRUE;
}

BOOL CloudService_SyncClientes(void) {
    // Similar ao SyncUsuarios
    return TRUE;
}

BOOL CloudService_SyncRelatorios(void) {
    // Similar ao SyncUsuarios
    return TRUE;
}

// Helper: normaliza CNPJ para ID de documento (apenas dígitos)
static void NormalizarCNPJParaID(const char* cnpj, char* outId, size_t cap) {
  size_t j = 0;
    for (size_t i = 0; cnpj && cnpj[i] && j + 1 < cap; ++i) {
   if (cnpj[i] >= '0' && cnpj[i] <= '9') {
            outId[j++] = cnpj[i];
        }
    }
    if (j < cap) outId[j] = '\0';
}

BOOL CloudService_DeleteCliente(const char* cnpj, CloudResponse* response) {
    if (!g_initialized) {
        strcpy_s(g_lastError, sizeof(g_lastError), "Serviço não inicializado");
        return FALSE;
    }
    
    if (!CloudService_IsOnline()) {
  strcpy_s(g_lastError, sizeof(g_lastError), "Sem conexão para excluir cliente");
   return FALSE;
    }
    
    if (!cnpj || !*cnpj) {
        strcpy_s(g_lastError, sizeof(g_lastError), "CNPJ inválido");
        return FALSE;
    }
  
    // Normalizar CNPJ para usar como ID do documento
    char documentId[64] = {0};
  NormalizarCNPJParaID(cnpj, documentId, sizeof(documentId));
    
    if (strlen(documentId) == 0) {
  strcpy_s(g_lastError, sizeof(g_lastError), "CNPJ não contém dígitos válidos");
        return FALSE;
    }
    
    // Excluir do Firestore
    return CloudService_Delete("clientes", documentId, response);
}

// ???????????????????????????????????????????????????????
// ARMAZENAMENTO DE ARQUIVOS
// ???????????????????????????????????????????????????????

BOOL CloudService_UploadFile(const char* localFilePath, const char* cloudPath, CloudResponse* response) {
    // TODO: Implementar upload para Firebase Storage
    // 1. Ler arquivo local
    // 2. Enviar para Storage API
    // 3. Retornar URL pública
    strcpy_s(g_lastError, sizeof(g_lastError), "Upload não implementado");
    return FALSE;
}

BOOL CloudService_DownloadFile(const char* cloudPath, const char* localFilePath, CloudResponse* response) {
    // TODO: Implementar download do Storage
    strcpy_s(g_lastError, sizeof(g_lastError), "Download não implementado");
    return FALSE;
}

BOOL CloudService_DeleteFile(const char* cloudPath) {
    // TODO: Implementar delete do Storage
    return FALSE;
}

// ???????????????????????????????????????????????????????
// UTILITÁRIOS
// ???????????????????????????????????????????????????????

void CloudService_FreeResponse(CloudResponse* response) {
    if (response && response->data) {
        free(response->data);
        response->data = NULL;
    }
}

void CloudService_GetLastError(char* buffer, size_t bufferSize) {
    strncpy_s(buffer, bufferSize, g_lastError, _TRUNCATE);
}

void CloudService_SetTimeout(int seconds) {
    g_timeout = seconds;
}

void CloudService_SetOfflineMode(BOOL enable) {
    g_offlineMode = enable;
}

BOOL CloudService_IsOfflineMode(void) {
    return g_offlineMode;
}

// ???????????????????????????????????????????????????????
// HELPERS JSON (Simplificado)
// ???????????????????????????????????????????????????????

BOOL CloudService_DataToJson(int type, const void* data, char* outJson, size_t outJsonSize) {
    // TODO: Converter estruturas para JSON
    // Por enquanto retornar JSON vazio
    strcpy_s(outJson, outJsonSize, "{}");
    return TRUE;
}

BOOL CloudService_JsonToData(int type, const char* json, void* outData) {
    // TODO: Parsear JSON para estruturas
    return FALSE;
}
