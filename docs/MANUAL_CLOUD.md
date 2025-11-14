# Guia de Configuração Firebase/Cloud - CoreGestao

## Sumário
1. [Escolha do Serviço Cloud](#1-escolha-do-serviço-cloud)
2. [Configurar Firebase (Recomendado)](#2-configurar-firebase-recomendado)
3. [Configurar Supabase (Alternativa Open-Source)](#3-configurar-supabase-alternativa)
4. [Integrar no CoreGestao](#4-integrar-no-coregestao)
5. [Testar Conexão](#5-testar-conexão)
6. [Sincronização de Dados](#6-sincronização-de-dados)
7. [Modo Offline](#7-modo-offline)
8. [Troubleshooting](#8-troubleshooting)

---

## 1. Escolha do Serviço Cloud

### Comparação

| Característica | Firebase | Supabase |
|----------------|----------|----------|
| **Preço** | Gratuito até 50K leituras/dia | Gratuito até 500MB DB |
| **Autenticação** | ? Email/Senha/Google/etc | ? Email/Senha/OAuth |
| **Banco de Dados** | Firestore (NoSQL) | PostgreSQL (SQL) |
| **Storage** | Firebase Storage | Supabase Storage |
| **API** | REST + SDK | REST + PostgREST |
| **Facilidade** | ????? | ???? |
| **Open-Source** | ? | ? |

**Recomendação:** Firebase para começar (mais fácil), Supabase se preferir open-source.

---

## 2. Configurar Firebase (Recomendado)

### 2.1 Criar Conta e Projeto

1. **Acessar Firebase Console:**
```
https://console.firebase.google.com/
```

2. **Criar novo projeto:**
   - Clique em "Adicionar projeto"
   - Nome: `CoreGestao` (ou seu nome preferido)
   - ID do Projeto: `coregestao-xxxxx` (anote este ID!)
   - Google Analytics: Opcional (pode desabilitar)
   - Clique em "Criar projeto"

### 2.2 Habilitar Autenticação

1. **No console do projeto:**
   - Menu lateral ? **Authentication**
   - Clique em "Começar"

2. **Habilitar Email/Senha:**
   - Aba "Sign-in method"
   - Clique em "Email/Password"
   - Toggle "Enable"
   - Salvar

### 2.3 Criar Banco de Dados Firestore

1. **No console:**
   - Menu lateral ? **Firestore Database**
   - Clique em "Criar banco de dados"

2. **Configurar:**
   - Modo: **Modo de produção** (para segurança)
   - Local: Escolha mais próximo (ex: `us-central1`, `southamerica-east1`)
   - Clique em "Ativar"

3. **Criar Coleções:**

   Clique em "Iniciar coleção":

   **Coleção: usuarios**
   ```
   ID do documento: (auto-gerar)
   Campos:
   - nome (string)
   - email (string)
   - cpf (string)
   - rg (string)
   - usuario (string)
   - hashSenha (string)
   - salt (string)
   - dataCriacao (timestamp)
   ```

   **Coleção: clientes**
   ```
   ID do documento: (auto-gerar)
   Campos:
   - cnpj (string)
   - nomeEmpresa (string)
   - razaoSocial (string)
   - telefone (string)
   - email (string)
   - responsavel (map)
     - nome (string)
     - cpf (string)
     - email (string)
   - endereco (map)
     - rua (string)
     - numero (string)
     - cidade (string)
     - estado (string)
     - cep (string)
   ```

   **Coleção: relatorios**
   ```
   ID do documento: (auto-gerar)
   Campos:
   - codigo (string)
   - cnpjCliente (string)
   - periodo (string)
   - descricao (string)
   - valor (number)
   - dataGeracao (timestamp)
   ```

### 2.4 Configurar Storage (Opcional)

1. **No console:**
   - Menu lateral ? **Storage**
   - Clique em "Começar"
   - Modo de produção
   - Mesmo local do Firestore
   - Clique em "Concluir"

### 2.5 Obter Credenciais

1. **Web API Key:**
   - Menu lateral ? **Configurações do projeto** (ícone de engrenagem)
   - Aba "Geral"
   - Seção "Seus aplicativos"
   - Se não houver app web, clique em **</>** (Web)
   - Apelido: `CoreGestao Web`
   - Registrar app
   - **Copie a Web API Key**

2. **Anote as informações:**
```javascript
// Configuração Firebase (copie estes valores)
const firebaseConfig = {
  apiKey: "AIzaSyXXXXXXXXXXXXXXXXXXXXXXXXXXXXX",
  authDomain: "coregestao-xxxxx.firebaseapp.com",
  projectId: "coregestao-xxxxx",
  storageBucket: "coregestao-xxxxx.appspot.com",
  messagingSenderId: "123456789012",
  appId: "1:123456789012:web:abcdef123456"
};
```

**? Anote:** `apiKey` e `projectId` - você precisará deles!

### 2.6 Configurar Regras de Segurança

**Firestore Rules:**

Vá em **Firestore Database ? Regras**:

```javascript
rules_version = '2';
service cloud.firestore {
  match /databases/{database}/documents {
    // Permitir leitura/escrita apenas para usuários autenticados
    match /{document=**} {
      allow read, write: if request.auth != null;
    }
    
    // Regra específica para usuários
    match /usuarios/{userId} {
      allow read: if request.auth != null;
      allow write: if request.auth != null && request.auth.uid == userId;
    }
    
    // Clientes e relatórios: qualquer usuário autenticado
    match /clientes/{clienteId} {
      allow read, write: if request.auth != null;
    }
    
    match /relatorios/{relatorioId} {
      allow read, write: if request.auth != null;
    }
  }
}
```

Clique em **Publicar**.

**Storage Rules (se usando):**

Vá em **Storage ? Regras**:

```javascript
rules_version = '2';
service firebase.storage {
  match /b/{bucket}/o {
    match /{allPaths=**} {
      allow read, write: if request.auth != null;
    }
  }
}
```

Clique em **Publicar**.

---

## 3. Configurar Supabase (Alternativa)

### 3.1 Criar Conta

1. Acesse: https://supabase.com/
2. Clique em "Start your project"
3. Login com GitHub (recomendado)

### 3.2 Criar Projeto

1. Dashboard ? "New project"
2. Nome: `CoreGestao`
3. Database Password: (crie uma senha forte e anote!)
4. Region: Escolha mais próxima
5. Pricing: **Free tier**
6. Clique em "Create new project"

Aguarde ~2 minutos para provisioning.

### 3.3 Criar Tabelas

1. **No dashboard do projeto:**
   - Menu lateral ? **SQL Editor**
   - Clique em "New query"

2. **Execute este SQL:**

```sql
-- Tabela usuarios
CREATE TABLE usuarios (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    nome VARCHAR(255),
    email VARCHAR(255) UNIQUE,
    cpf VARCHAR(14),
    rg VARCHAR(20),
    usuario VARCHAR(100) UNIQUE NOT NULL,
    hash_senha VARCHAR(64) NOT NULL,
    salt VARCHAR(64) NOT NULL,
    created_at TIMESTAMP DEFAULT NOW()
);

-- Tabela clientes
CREATE TABLE clientes (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    cnpj VARCHAR(18) UNIQUE NOT NULL,
    nome_empresa VARCHAR(255) NOT NULL,
    razao_social VARCHAR(255),
    nome_fantasia VARCHAR(255),
    telefone VARCHAR(20),
    email VARCHAR(255),
    resp_nome VARCHAR(255),
    resp_cpf VARCHAR(14),
    resp_rg VARCHAR(20),
    resp_email VARCHAR(255),
    endereco_rua VARCHAR(255),
    endereco_numero VARCHAR(10),
    endereco_bairro VARCHAR(100),
    endereco_cidade VARCHAR(100),
    endereco_estado VARCHAR(2),
    endereco_cep VARCHAR(9),
    data_abertura DATE,
    created_at TIMESTAMP DEFAULT NOW()
);

-- Tabela relatorios
CREATE TABLE relatorios (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    codigo VARCHAR(50) UNIQUE NOT NULL,
    cnpj_cliente VARCHAR(18) REFERENCES clientes(cnpj),
    periodo VARCHAR(50),
    descricao TEXT,
    valor DECIMAL(12,2),
    data_geracao DATE,
    created_at TIMESTAMP DEFAULT NOW()
);

-- Índices para performance
CREATE INDEX idx_usuarios_email ON usuarios(email);
CREATE INDEX idx_usuarios_usuario ON usuarios(usuario);
CREATE INDEX idx_clientes_cnpj ON clientes(cnpj);
CREATE INDEX idx_relatorios_cliente ON relatorios(cnpj_cliente);
```

3. Clique em **Run** (ou Ctrl+Enter)

### 3.4 Habilitar Autenticação

1. Menu lateral ? **Authentication**
2. Providers ? **Email**
3. Toggle "Enable Email provider"
4. Clique em "Save"

### 3.5 Obter Credenciais

1. Menu lateral ? **Settings** ? **API**
2. **Anote:**
   - **Project URL:** `https://xxxxxxxxxxxxx.supabase.co`
   - **anon/public key:** `eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...`

---

## 4. Integrar no CoreGestao

### 4.1 Editar cloud_service.c

Abra `cloud_service.c` e encontre:

```c
// ?? SUBSTITUA COM SUAS CREDENCIAIS REAIS
#define FIREBASE_API_KEY        "YOUR_FIREBASE_API_KEY"
#define FIREBASE_PROJECT_ID     "your-project-id"
```

**Substitua por suas credenciais:**

```c
#define FIREBASE_API_KEY        "AIzaSyXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"  // Sua Web API Key
#define FIREBASE_PROJECT_ID     "coregestao-xxxxx"                    // Seu Project ID
#define FIREBASE_AUTH_DOMAIN    "coregestao-xxxxx.firebaseapp.com"
#define FIREBASE_DATABASE_URL   "https://coregestao-xxxxx.firebaseio.com"
#define FIREBASE_STORAGE_BUCKET "coregestao-xxxxx.appspot.com"
```

### 4.2 Adicionar ao Projeto Visual Studio

1. **Solution Explorer:**
   - Clique direito em "Source Files"
   - Add ? Existing Item
   - Selecione `cloud_service.c`

2. **Clique direito em "Header Files":**
   - Add ? Existing Item
   - Selecione `cloud_service.h`

3. **Configurar Linker:**
   - Clique direito no projeto ? Properties
   - Linker ? Input ? Additional Dependencies
   - Adicione: `winhttp.lib`
   - Apply ? OK

### 4.3 Atualizar config.ini

Edite `config.ini` e adicione seção:

```ini
[Cloud]
; Habilitar sincronização com nuvem
EnableCloud=true

; Tipo de serviço (firebase, supabase)
CloudService=firebase

; API Key
ApiKey=AIzaSyXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX

; Project ID
ProjectId=coregestao-xxxxx

; Sincronização automática
AutoSync=false

; Intervalo de sincronização (minutos)
SyncInterval=30

; Modo offline (usar cache local se sem internet)
OfflineMode=true
```

### 4.4 Modificar main_gui.c

Adicione no início de `WinMain`:

```c
#include "cloud_service.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   LPSTR lpCmdLine, int nCmdShow)
{
    g_hInstance = hInstance;
    
    // Inicializar serviço cloud
    CloudConfig cloudConfig = {0};
    strcpy_s(cloudConfig.apiKey, sizeof(cloudConfig.apiKey), "SUA_API_KEY");
    strcpy_s(cloudConfig.projectId, sizeof(cloudConfig.projectId), "seu-project-id");
    cloudConfig.useCache = TRUE;
    cloudConfig.timeout = 30;
    
    if (CloudService_Init(&cloudConfig)) {
        if (CloudService_IsOnline()) {
            MessageBoxA(NULL, "Conectado à nuvem!", "Cloud", MB_ICONINFORMATION);
        } else {
            MessageBoxA(NULL, "Modo offline ativado", "Cloud", MB_ICONWARNING);
        }
    }
    
    // Resto do código...
    AbrirTelaLogin(NULL);
    
    // ... message loop ...
    
    // Cleanup
    CloudService_Cleanup();
    return 0;
}
```

---

## 5. Testar Conexão

### 5.1 Teste Simples de Conectividade

Crie arquivo `test_cloud.c`:

```c
#include <windows.h>
#include <stdio.h>
#include "cloud_service.h"

void TestarConexao(void) {
    // Configurar
    CloudConfig config = {0};
    strcpy_s(config.apiKey, sizeof(config.apiKey), "SUA_API_KEY");
    strcpy_s(config.projectId, sizeof(config.projectId), "seu-project-id");
    config.timeout = 10;
    
    // Inicializar
    if (!CloudService_Init(&config)) {
        MessageBoxA(NULL, "Falha ao inicializar", "Erro", MB_ICONERROR);
        return;
    }
    
    // Verificar internet
    if (CloudService_IsOnline()) {
        MessageBoxA(NULL, "? Internet OK", "Teste", MB_ICONINFORMATION);
    } else {
        MessageBoxA(NULL, "? Sem internet", "Teste", MB_ICONWARNING);
        return;
    }
    
    // Testar login
    CloudUser user = {0};
    if (CloudService_Login("teste@example.com", "senha123", &user)) {
        char msg[512];
        sprintf_s(msg, sizeof(msg), "? Login OK\nEmail: %s", user.email);
        MessageBoxA(NULL, msg, "Teste", MB_ICONINFORMATION);
    } else {
        char erro[512];
        CloudService_GetLastError(erro, sizeof(erro));
        MessageBoxA(NULL, erro, "Erro Login", MB_ICONERROR);
    }
    
    // Cleanup
    CloudService_Cleanup();
}
```

### 5.2 Compilar e Testar

```
1. Compile o projeto
2. Execute
3. Verifique mensagens
```

---

## 6. Sincronização de Dados

### 6.1 Sincronizar Manualmente

Adicione botão no menu principal:

```c
case IDC_BTN_SYNC:
{
    if (!CloudService_IsOnline()) {
        MessageBoxA(hwnd, "Sem conexão com internet", "Erro", MB_ICONERROR);
        break;
    }
    
    MessageBoxA(hwnd, "Sincronizando dados...", "Cloud", MB_ICONINFORMATION);
    
    if (CloudService_Sync(TRUE, TRUE)) {
        MessageBoxA(hwnd, "Sincronização concluída!", "Sucesso", MB_ICONINFORMATION);
    } else {
        char erro[512];
        CloudService_GetLastError(erro, sizeof(erro));
        MessageBoxA(hwnd, erro, "Erro", MB_ICONERROR);
    }
    break;
}
```

### 6.2 Sincronização Automática

Em `WinMain`, após `AbrirTelaLogin`:

```c
// Timer para sincronização automática
SetTimer(NULL, 0, 30 * 60 * 1000, (TIMERPROC)TimerSyncCallback);

// Callback
void CALLBACK TimerSyncCallback(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime) {
    if (CloudService_IsOnline() && g_userLogado) {
        CloudService_Sync(TRUE, TRUE);
    }
}
```

### 6.3 Sincronizar Após Cada Cadastro

Modifique funções de cadastro:

```c
// Exemplo em empresas_gui.c
static void SalvarCliente(...) {
    // ... código existente para salvar localmente ...
    
    // Sincronizar com nuvem
    if (CloudService_IsOnline()) {
        char json[2048];
        // Converter cliente para JSON
        sprintf_s(json, sizeof(json),
                  "\"nome\":{\"stringValue\":\"%s\"},"
                  "\"cnpj\":{\"stringValue\":\"%s\"},"
                  "\"email\":{\"stringValue\":\"%s\"}",
                  nomeEmpresa, cnpj, email);
        
        CloudResponse response = {0};
        if (CloudService_Create("clientes", NULL, json, &response)) {
            // Sucesso
        }
        CloudService_FreeResponse(&response);
    }
}
```

---

## 7. Modo Offline

### 7.1 Habilitar Cache Local

No `config.ini`:

```ini
[Cloud]
OfflineMode=true
EnableCache=true
```

### 7.2 Lógica de Fallback

```c
BOOL LerDados(const char* collection, CloudResponse* response) {
    if (CloudService_IsOnline()) {
        // Tentar nuvem
        if (CloudService_List(collection, 0, response)) {
            // Salvar em cache local
            SalvarCache(collection, response->data);
            return TRUE;
        }
    }
    
    // Fallback para cache local
    if (CarregarCache(collection, response)) {
        return TRUE;
    }
    
    // Fallback para arquivos .txt originais
    return CarregarArquivoLocal(collection, response);
}
```

---

## 8. Troubleshooting

### 8.1 Erro: "Falha ao criar sessão HTTP"

**Causa:** WinHTTP não disponível ou bloqueado

**Solução:**
```
1. Verifique se winhttp.lib está linkado
2. Execute como Administrador
3. Verifique firewall/antivírus
```

### 8.2 Erro: "401 Unauthorized"

**Causa:** API Key inválida ou token expirado

**Solução:**
```
1. Verifique API Key no Firebase Console
2. Confirme que API Key foi copiada corretamente
3. Para Firestore, verifique regras de segurança
```

### 8.3 Erro: "403 Forbidden"

**Causa:** Regras de segurança muito restritivas

**Solução:**
```
1. Firebase Console ? Firestore ? Regras
2. Temporariamente teste com:
   allow read, write: if true;
3. Após confirmar funcionamento, restrinja novamente
```

### 8.4 Erro: "Sem conexão com internet"

**Causa:** Firewall ou proxy bloqueando

**Solução:**
```
1. Teste conexão: ping 8.8.8.8
2. Verifique proxy corporativo
3. Habilite modo offline no config.ini
```

### 8.5 Dados Não Sincronizam

**Verificar:**
```
1. CloudService_IsOnline() retorna TRUE?
2. Usuário está autenticado?
3. Formato JSON correto?
4. Regras de segurança permitem escrita?
```

**Debug:**
```c
// Adicione logs
CloudResponse response = {0};
if (!CloudService_Create("clientes", NULL, json, &response)) {
    char erro[512];
    sprintf_s(erro, sizeof(erro), 
              "Status: %d\nErro: %s", 
              response.statusCode, response.errorMessage);
    MessageBoxA(NULL, erro, "Debug", MB_OK);
}
```

---

## 9. Próximos Passos

### 9.1 Melhorias Recomendadas

1. **Biblioteca JSON:**
   - Usar `cJSON` ou `RapidJSON`
   - Facilita parsing e geração de JSON

2. **Tratamento de Erros:**
   - Retry automático em falhas de rede
   - Fila de sincronização offline

3. **Criptografia E2E:**
   - Criptografar dados antes de enviar
   - Descriptografar ao receber

4. **Paginação:**
   - Implementar paginação para grandes datasets
   - Carregar dados sob demanda

5. **Real-time:**
   - Implementar WebSockets para atualizações em tempo real
   - Usar Firebase Realtime Database

### 9.2 Recursos Adicionais

- **Firebase Docs:** https://firebase.google.com/docs
- **Supabase Docs:** https://supabase.com/docs
- **WinHTTP API:** https://docs.microsoft.com/windows/win32/winhttp/
- **cJSON Library:** https://github.com/DaveGamble/cJSON

---

## Apêndice A: Exemplo de Uso Completo

```c
#include "cloud_service.h"

int main() {
    // 1. Inicializar
    CloudConfig config = {0};
    strcpy_s(config.apiKey, sizeof(config.apiKey), "AIza...");
    strcpy_s(config.projectId, sizeof(config.projectId), "coregestao-xxx");
    CloudService_Init(&config);
    
    // 2. Login
    CloudUser user = {0};
    CloudService_Login("user@example.com", "senha", &user);
    
    // 3. Criar documento
    CloudResponse response = {0};
    const char* json = "\"nome\":{\"stringValue\":\"João\"}";
    CloudService_Create("usuarios", NULL, json, &response);
    
    // 4. Ler documento
    CloudService_Read("usuarios", "doc123", &response);
    printf("Dados: %s\n", response.data);
    
    // 5. Sincronizar
    CloudService_Sync(TRUE, TRUE);
    
    // 6. Cleanup
    CloudService_FreeResponse(&response);
    CloudService_Cleanup();
    
    return 0;
}
```

---

**Versão:** 1.0.0  
**Última Atualização:** Outubro 2025  
**Suporte:** Firebase/Supabase free tier
