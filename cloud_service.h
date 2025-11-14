/**
 * @file cloud_service.h
 * @brief Modulo de integracao com servicos cloud (Firebase/Supabase)
 * @author CoreGestao Team
 * @version 1.0.1
 * @date 2024
 */

#ifndef CLOUD_SERVICE_H
#define CLOUD_SERVICE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <windows.h>

// ===================================================
// CONFIGURACOES
// ===================================================

#define CLOUD_SERVICE_FIREBASE  1
#define CLOUD_SERVICE_SUPABASE  2

// Escolha o servico (altere conforme necessidade)
#define CLOUD_SERVICE_TYPE CLOUD_SERVICE_FIREBASE

// ===================================================
// ESTRUTURAS
// ===================================================

typedef struct {
    char apiKey[128];           // API Key do Firebase/Supabase
    char projectId[64];         // Project ID (Firebase)
    char databaseUrl[256];      // URL do banco de dados
    char storageBucket[256];    // Bucket de storage
    BOOL useCache;              // Usar cache local
    int timeout;                // Timeout em segundos
} CloudConfig;

typedef struct {
    int statusCode;             // HTTP status code
    char* data;                 // Dados da resposta (JSON)
    size_t dataSize;            // Tamanho dos dados
    char errorMessage[512];     // Mensagem de erro (se houver)
    BOOL success;               // Operacao bem-sucedida
} CloudResponse;

typedef struct {
    char uid[128];          // User ID
    char email[256];            // Email do usuario
    char displayName[256];      // Nome de exibicao
    char token[512];      // Token de autenticacao
    BOOL authenticated;   // Se esta autenticado
} CloudUser;

// ===================================================
// FUNCOES PRINCIPAIS
// ===================================================

/**
 * Inicializar servico cloud
 * @param config Configuracao do servico
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_Init(const CloudConfig* config);

/**
 * Finalizar servico cloud
 */
void CloudService_Cleanup(void);

/**
 * Verificar se ha conexao com internet
 * @return TRUE se conectado, FALSE se offline
 */
BOOL CloudService_IsOnline(void);

// ===================================================
// AUTENTICACAO
// ===================================================

/**
 * Fazer login com email e senha
 * @param email Email do usuario
 * @param password Senha do usuario
 * @param outUser Ponteiro para receber dados do usuario
 * @return TRUE se sucesso, FALSE se falha
 */
BOOL CloudService_Login(const char* email, const char* password, CloudUser* outUser);

/**
 * Registrar novo usuario
 * @param email Email
 * @param password Senha
 * @param displayName Nome de exibicao
 * @param outUser Ponteiro para receber dados do usuario
 * @return TRUE se sucesso, FALSE se falha
 */
BOOL CloudService_Register(const char* email, const char* password, const char* displayName, CloudUser* outUser);

/**
 * Fazer logout
 * @return TRUE se sucesso
 */
BOOL CloudService_Logout(void);

/**
 * Obter usuario atual
 * @param outUser Ponteiro para receber dados do usuario
 * @return TRUE se ha usuario logado, FALSE se nao
 */
BOOL CloudService_GetCurrentUser(CloudUser* outUser);

/**
 * Verificar se token ainda e valido
 * @param token Token de autenticacao
 * @return TRUE se valido, FALSE se expirado
 */
BOOL CloudService_ValidateToken(const char* token);

// ===================================================
// BANCO DE DADOS (CRUD)
// ===================================================

/**
 * Criar/Inserir documento
 * @param collection Nome da colecao (ex: "usuarios", "clientes")
 * @param documentId ID do documento (NULL para auto-gerar)
 * @param jsonData Dados em formato JSON
 * @param response Resposta da operacao
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_Create(const char* collection, const char* documentId, const char* jsonData, CloudResponse* response);

/**
 * Ler documento
 * @param collection Nome da colecao
 * @param documentId ID do documento
 * @param response Resposta contendo os dados
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_Read(const char* collection, const char* documentId, CloudResponse* response);

/**
 * Atualizar documento
 * @param collection Nome da colecao
 * @param documentId ID do documento
 * @param jsonData Dados em formato JSON
 * @param response Resposta da operacao
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_Update(const char* collection, const char* documentId, const char* jsonData, CloudResponse* response);

/**
 * Deletar documento
 * @param collection Nome da colecao
 * @param documentId ID do documento
 * @param response Resposta da operacao
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_Delete(const char* collection, const char* documentId, CloudResponse* response);

/**
 * Listar documentos de uma colecao
 * @param collection Nome da colecao
 * @param limit Numero maximo de resultados (0 = sem limite)
 * @param response Resposta contendo array de documentos
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_List(const char* collection, int limit, CloudResponse* response);

/**
 * Query com filtros
 * @param collection Nome da colecao
 * @param whereField Campo para filtrar
 * @param whereOperator Operador (==, !=, >, <, >=, <=)
 * @param whereValue Valor para comparar
 * @param response Resposta contendo resultados
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_Query(const char* collection, const char* whereField, const char* whereOperator, const char* whereValue, CloudResponse* response);

/**
 * Sincronizar dados locais com nuvem
 * @param uploadLocal TRUE para enviar dados locais para nuvem
 * @param downloadCloud TRUE para baixar dados da nuvem
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_Sync(BOOL uploadLocal, BOOL downloadCloud);

/**
 * Sincronizar usuarios
 */
BOOL CloudService_SyncUsuarios(void);

/**
 * Sincronizar clientes
 */
BOOL CloudService_SyncClientes(void);

/**
 * Sincronizar relatorios
 */
BOOL CloudService_SyncRelatorios(void);

/**
 * Deletar cliente (local + nuvem)
 * @param cnpj CNPJ do cliente a excluir
 * @param response Resposta da operacao
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_DeleteCliente(const char* cnpj, CloudResponse* response);

// ===================================================
// ARMAZENAMENTO DE ARQUIVOS
// ===================================================

/**
 * Upload de arquivo
 * @param localFilePath Caminho local do arquivo
 * @param cloudPath Caminho na nuvem (ex: "relatorios/janeiro.pdf")
 * @param response Resposta contendo URL do arquivo
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_UploadFile(const char* localFilePath, const char* cloudPath, CloudResponse* response);

/**
 * Download de arquivo
 * @param cloudPath Caminho na nuvem
 * @param localFilePath Caminho local para salvar
 * @param response Resposta da operacao
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_DownloadFile(const char* cloudPath, const char* localFilePath, CloudResponse* response);

/**
 * Deletar arquivo da nuvem
 * @param cloudPath Caminho na nuvem
 * @return TRUE se sucesso, FALSE se erro
 */
BOOL CloudService_DeleteFile(const char* cloudPath);

// ===================================================
// UTILITARIOS
// ===================================================

/**
 * Liberar memoria de CloudResponse
 * @param response Resposta a ser liberada
 */
void CloudService_FreeResponse(CloudResponse* response);

/**
 * Obter ultima mensagem de erro
 * @param buffer Buffer para receber mensagem
 * @param bufferSize Tamanho do buffer
 */
void CloudService_GetLastError(char* buffer, size_t bufferSize);

/**
 * Configurar timeout das requisicoes
 * @param seconds Timeout em segundos
 */
void CloudService_SetTimeout(int seconds);

/**
 * Habilitar/desabilitar modo offline
 * @param enable TRUE para habilitar modo offline
 */
void CloudService_SetOfflineMode(BOOL enable);

/**
 * Verificar se esta em modo offline
 * @return TRUE se offline, FALSE se online
 */
BOOL CloudService_IsOfflineMode(void);

// ===================================================
// HELPERS JSON
// ===================================================

/**
 * Converter dados locais para JSON
 * @param type Tipo de dado (0=usuario, 1=cliente, 2=relatorio)
 * @param data Ponteiro para estrutura de dados
 * @param outJson Buffer para receber JSON
 * @param outJsonSize Tamanho do buffer
 * @return TRUE se sucesso
 */
BOOL CloudService_DataToJson(int type, const void* data, char* outJson, size_t outJsonSize);

/**
 * Parsear JSON para estrutura local
 * @param type Tipo de dado
 * @param json String JSON
 * @param outData Ponteiro para receber dados parseados
 * @return TRUE se sucesso
 */
BOOL CloudService_JsonToData(int type, const char* json, void* outData);

#ifdef __cplusplus
}
#endif

#endif // CLOUD_SERVICE_H
