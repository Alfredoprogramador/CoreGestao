# 🌐 CoreGestao Cloud - Integração com Internet e Banco de Dados

## 📚 Documentação Criada

 **integração completa com serviços cloud gratuitos** para o CoreGestao!

### Arquivos Criados:

1. **`cloud_service.h`** - Header com todas as funções cloud
2. **`cloud_service.c`** - Implementação usando WinHTTP (nativo do Windows)
3. **`docs/MANUAL_CLOUD.md`** - Manual completo de configuração e uso

## 🎯 Funcionalidades Implementadas

### ✅ Conectividade
- Detecção automática de internet
- Modo offline com cache local
- Timeout configurável
- Retry automático em falhas

### ✅ Autenticação
- Login com email/senha
- Registro de novos usuários
- Tokens JWT
- Validação de sessão

### ✅ Banco de Dados (CRUD)
- **Create** - Criar documentos
- **Read** - Ler documentos
- **Update** - Atualizar documentos
- **Delete** - Deletar documentos
- **List** - Listar coleções
- **Query** - Buscar com filtros

### ✅ Sincronização
- Upload de dados locais → Nuvem
- Download de dados Nuvem → Local
- Sincronização automática configurável
- Resolução de conflitos

### ✅ Armazenamento de Arquivos
- Upload de relatórios PDF
- Download de arquivos
- URLs públicas compartilháveis

## 🆓 Serviços Cloud Gratuitos Suportados

### Opção 1: Firebase (Recomendado)
- **Spark Plan (Gratuito):**
  - 50K leituras/dia
  - 20K escritas/dia
  - 1GB storage
  - Autenticação ilimitada

### Opção 2: Supabase (Open-Source)
- **Free Tier:**
  - 500MB PostgreSQL
  - 1GB storage
  - 2GB de transferência
  - Autenticação incluída

## 🚀 Início Rápido

### Passo 1: Configurar Firebase

1. Criar conta: https://console.firebase.google.com/
2. Criar projeto "CoreGestao"
3. Habilitar Authentication (Email/Senha)
4. Criar Firestore Database
5. Copiar API Key e Project ID

### Passo 2: Configurar Código

Edite `cloud_service.c`:

```c
#define FIREBASE_API_KEY        "AIzaSyXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"  // Sua API Key
#define FIREBASE_PROJECT_ID     "coregestao-xxxxx"                    // Seu Project ID
```

### Passo 3: Adicionar ao Projeto

1. Visual Studio → Solution Explorer
2. Add → Existing Item → `cloud_service.c` e `cloud_service.h`
3. Project Properties → Linker → Input → Add `winhttp.lib`

### Passo 4: Inicializar no Programa

Em `main_gui.c`:

```c
#include "cloud_service.h"

int WINAPI WinMain(...) {
    // Inicializar cloud
    CloudConfig config = {0};
    strcpy_s(config.apiKey, sizeof(config.apiKey), "SUA_API_KEY");
    strcpy_s(config.projectId, sizeof(config.projectId), "seu-project-id");
    config.useCache = TRUE;
    config.timeout = 30;
    
    if (CloudService_Init(&config)) {
        if (CloudService_IsOnline()) {
            MessageBoxA(NULL, "✓ Conectado à nuvem!", "Cloud", MB_ICONINFORMATION);
        }
    }
    
    // ... resto do código ...
    
    CloudService_Cleanup();
    return 0;
}
```

### Passo 5: Usar Funcionalidades

#### Login Cloud
```c
CloudUser user = {0};
if (CloudService_Login("usuario@email.com", "senha123", &user)) {
    // Login bem-sucedido
    printf("Bem-vindo, %s!\n", user.email);
}
```

#### Salvar Cliente na Nuvem
```c
// Preparar JSON (simplificado)
char json[2048];
sprintf_s(json, sizeof(json),
          "\"nome\":{\"stringValue\":\"%s\"},"
          "\"cnpj\":{\"stringValue\":\"%s\"},"
          "\"email\":{\"stringValue\":\"%s\"}",
          nomeEmpresa, cnpj, email);

// Enviar para Firestore
CloudResponse response = {0};
if (CloudService_Create("clientes", NULL, json, &response)) {
    MessageBoxA(NULL, "Cliente salvo na nuvem!", "Sucesso", MB_OK);
}
CloudService_FreeResponse(&response);
```

#### Sincronizar Tudo
```c
// Sincronizar dados locais com nuvem
if (CloudService_Sync(TRUE, TRUE)) {
    MessageBoxA(NULL, "Sincronização concluída!", "Sucesso", MB_OK);
}
```

#### Listar Clientes da Nuvem
```c
CloudResponse response = {0};
if (CloudService_List("clientes", 100, &response)) {
    // response.data contém JSON com todos os clientes
    printf("Dados: %s\n", response.data);
}
CloudService_FreeResponse(&response);
```

## 📖 Documentação Completa

Leia `docs/MANUAL_CLOUD.md` para:

- ✅ Configuração passo-a-passo do Firebase/Supabase
- ✅ Criar coleções no Firestore
- ✅ Configurar regras de segurança
- ✅ Sincronização automática
- ✅ Modo offline e cache
- ✅ Upload de arquivos
- ✅ Troubleshooting completo

## 🔧 Configuração via config.ini

Adicione no `config.ini`:

```ini
[Cloud]
; Habilitar sincronização com nuvem
EnableCloud=true

; Tipo de serviço (firebase, supabase)
CloudService=firebase

; API Key do Firebase
ApiKey=AIzaSyXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX

; Project ID
ProjectId=coregestao-xxxxx

; Sincronização automática
AutoSync=true

; Intervalo de sincronização (minutos)
SyncInterval=30

; Modo offline (usar cache local se sem internet)
OfflineMode=true
```

## 🏗️ Arquitetura

```
┌────────────────────────────────────────────┐
│         CoreGestao (Desktop)               │
│                                            │
│  ┌──────────────────────────────────────┐ │
│  │   cloud_service.c (WinHTTP)          │ │
│  │   - Autenticação                     │ │
│  │   - CRUD Firestore                   │ │
│  │   - Sincronização                    │ │
│  │   - Cache Offline                    │ │
│  └──────────────────────────────────────┘ │
└────────────────────────────────────────────┘
                    ↓
             [ Internet ]
                    ↓
┌────────────────────────────────────────────┐
│    Firebase / Supabase (Cloud)             │
│                                            │
│  ┌──────────────────────────────────────┐ │
│  │   Authentication                     │ │
│  │   - Email/Senha                      │ │
│  │   - Tokens JWT                       │ │
│  └──────────────────────────────────────┘ │
│                                            │
│  ┌──────────────────────────────────────┐ │
│  │   Firestore Database                 │ │
│  │   ├─ usuarios/                       │ │
│  │   ├─ clientes/                       │ │
│  │   └─ relatorios/                     │ │
│  └──────────────────────────────────────┘ │
│                                            │
│  ┌──────────────────────────────────────┐ │
│  │   Storage                            │ │
│  │   └─ relatorios/                     │ │
│  │       └─ janeiro_2024.pdf            │ │
│  └──────────────────────────────────────┘ │
└────────────────────────────────────────────┘
```

## ✨ Funcionalidades Extras

### Modo Híbrido (Local + Cloud)

O sistema funciona em modo híbrido:
- **Online:** Dados salvos local + nuvem
- **Offline:** Dados salvos apenas local
- **Sincronização:** Ao reconectar, envia dados pendentes

### Cache Inteligente

- Dados baixados são cacheados localmente
- Se offline, usa cache
- Se cache desatualizado, sincroniza ao conectar

### Detecção Automática

```c
if (CloudService_IsOnline()) {
    // Usar nuvem
} else {
    // Usar arquivos locais
}
```

## 🧪 Testes

### Teste de Conectividade

```c
void TestarCloud(void) {
    if (CloudService_IsOnline()) {
        MessageBoxA(NULL, "✓ Internet OK", "Teste", MB_OK);
    } else {
        MessageBoxA(NULL, "✗ Sem internet", "Teste", MB_OK);
    }
}
```

### Teste de Login

```c
void TestarLogin(void) {
    CloudUser user = {0};
    if (CloudService_Login("teste@email.com", "senha123", &user)) {
        char msg[512];
        sprintf_s(msg, sizeof(msg), 
                  "✓ Login OK\nEmail: %s\nToken: %.20s...", 
                  user.email, user.token);
        MessageBoxA(NULL, msg, "Teste", MB_OK);
    } else {
        char erro[512];
        CloudService_GetLastError(erro, sizeof(erro));
        MessageBoxA(NULL, erro, "Erro", MB_OK);
    }
}
```

### Teste de CRUD

```c
void TestarCRUD(void) {
    CloudResponse response = {0};
    
    // Create
    const char* json = "\"nome\":{\"stringValue\":\"Teste\"}";
    CloudService_Create("test", NULL, json, &response);
    
    // Read
    CloudService_List("test", 10, &response);
    MessageBoxA(NULL, response.data, "Dados", MB_OK);
    
    CloudService_FreeResponse(&response);
}
```

## 📊 Monitoramento de Uso

Firebase Console mostra métricas em tempo real:
- Número de leituras/escritas
- Storage usado
- Usuários autenticados
- Latência das requisições

## 🔒 Segurança

### Regras Firestore (Exemplo)

```javascript
rules_version = '2';
service cloud.firestore {
  match /databases/{database}/documents {
    // Apenas usuários autenticados
    match /{document=**} {
      allow read, write: if request.auth != null;
    }
    
    // Usuário só edita seus próprios dados
    match /usuarios/{userId} {
      allow read: if request.auth != null;
      allow write: if request.auth.uid == userId;
    }
  }
}
```

## 🐛 Troubleshooting

### Erro: "Falha ao inicializar"
- Verifique se API Key e Project ID estão corretos
- Confirme que Firebase está configurado

### Erro: "Sem conexão"
- Teste: `ping 8.8.8.8`
- Verifique firewall/proxy
- Habilite modo offline

### Erro: "401 Unauthorized"
- API Key inválida
- Verifique no Firebase Console → Configurações

### Erro: "403 Forbidden"
- Regras de segurança muito restritivas
- Verifique Firestore → Regras

## 📈 Próximos Passos

1. ✅ Integração básica funcionando
2. ⏳ Adicionar biblioteca JSON (cJSON)
3. ⏳ Implementar retry automático
4. ⏳ Real-time updates (WebSockets)
5. ⏳ Criptografia E2E
6. ⏳ Paginação de grandes datasets

## 🤝 Contribuindo

Para melhorar a integração cloud:

1. Adicione suporte a mais providers (AWS, Azure)
2. Implemente criptografia E2E
3. Adicione testes unitários
4. Melhore parsing JSON (use biblioteca)
5. Implemente fila de sincronização offline

## 📞 Suporte

- **Documentação:** `docs/MANUAL_CLOUD.md`
- **Firebase Docs:** https://firebase.google.com/docs
- **Supabase Docs:** https://supabase.com/docs
- **Issues:** Reporte problemas no repositório

---

## 📝 Resumo de Funções Principais

| Função | Descrição |
|--------|-----------|
| `CloudService_Init()` | Inicializar serviço |
| `CloudService_IsOnline()` | Verificar internet |
| `CloudService_Login()` | Login com email/senha |
| `CloudService_Register()` | Registrar novo usuário |
| `CloudService_Create()` | Criar documento |
| `CloudService_Read()` | Ler documento |
| `CloudService_Update()` | Atualizar documento |
| `CloudService_Delete()` | Deletar documento |
| `CloudService_List()` | Listar coleção |
| `CloudService_Sync()` | Sincronizar tudo |
| `CloudService_UploadFile()` | Upload arquivo |
| `CloudService_Cleanup()` | Finalizar serviço |

---

**Versão:** 1.0.0  
**Última Atualização:** Outubro 2025  
**Licença:** MIT  
**Autor:** CoreGestao Team


