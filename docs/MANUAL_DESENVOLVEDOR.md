# Manual do Desenvolvedor - CoreGestao

## Sumário
1. [Ambiente de Desenvolvimento](#1-ambiente-de-desenvolvimento)
2. [Configuração do Projeto](#2-configuração-do-projeto)
3. [Compilação](#3-compilação)
4. [Depuração](#4-depuração)
5. [Estrutura do Código](#5-estrutura-do-código)
6. [Arquitetura](#6-arquitetura)
7. [Boas Práticas](#7-boas-práticas)
8. [Solução de Problemas](#8-solução-de-problemas)

---

## 1. Ambiente de Desenvolvimento

### 1.1 Requisitos

**Hardware:**
- Processador: Intel Core i5 ou superior
- RAM: 8 GB mínimo, 16 GB recomendado
- Disco: 10 GB livres (Visual Studio + SDK)
- SSD recomendado para melhor performance

**Software:**
- Windows 10/11 (64-bit)
- Visual Studio 2019 ou 2022
- Windows SDK 10.0.26100.0 ou superior
- Git (opcional, recomendado)

### 1.2 Instalação do Visual Studio

#### Download e Instalação

1. **Baixar Visual Studio:**
```
URL: https://visualstudio.microsoft.com/downloads/
Versão: Community (gratuita) ou superior
```

2. **Selecionar Workloads:**

Durante a instalação, marque:

```
? Desenvolvimento para desktop com C++
   ?? MSVC v142/v143 - VS 2019/2022 C++ build tools (x64/x86)
   ?? Windows 10 SDK (10.0.26100.0)
   ?? C++ core features
   ?? Just-In-Time debugger
   ?? C++ profiling tools
   ?? C++ AddressSanitizer
   ?? C++ ATL for latest build tools
```

**Componentes Individuais Adicionais:**
```
? Git for Windows
? GitHub extension for Visual Studio
? IntelliCode
? Live Share
```

3. **Concluir Instalação:**
```
Tempo estimado: 30-60 minutos
Espaço necessário: ~5-8 GB
Reinicialização pode ser necessária
```

### 1.3 Configuração Inicial do Visual Studio

#### Preferências Recomendadas

**Ferramentas ? Opções:**

```
Ambiente ? Geral
?? Tema de Cores: Dark/Blue (preferência)
?? Restaurar layout de janela ao iniciar
?? Otimizar renderização para telas com diferentes densidades

Editor de Texto ? C/C++ ? Formatação
?? Espaçamento automático
?? Formatação automática ao colar
?? Smart Indenting

Depurador
?? Habilitar Just My Code
?? Habilitar diagnóstico de heap
?? Avisar se não houver símbolos ao iniciar

Projetos e Soluções
?? Sempre mostrar Error List se build concluir com erros
?? Rastrear projetos ativos no Solution Explorer
```

---

## 2. Configuração do Projeto

### 2.1 Clonar/Baixar Código-Fonte

#### Via Git (Recomendado)

```
# Clone o repositório
git clone https://github.com/seu-usuario/CoreGestao.git

# Navegue até o diretório
cd CoreGestao

# Verifique a branch
git branch
```

#### Via Download ZIP

```
1. Acesse o repositório no GitHub
2. Code ? Download ZIP
3. Extraia para: D:\Projetos\CoreGestao
```

### 2.2 Abrir Projeto no Visual Studio

```
1. Visual Studio ? Arquivo ? Abrir ? Projeto/Solução
2. Navegue até: D:\Projetos\CoreGestao
3. Selecione: CoreGestao.sln
4. Aguarde carregamento completo
```

### 2.3 Estrutura do Projeto

```
CoreGestao/
?
??? CoreGestao.sln              # Solução Visual Studio
??? CoreGestao.vcxproj          # Arquivo de projeto
??? CoreGestao.vcxproj.filters  # Organização de arquivos
?
??? src/                        # Código-fonte
?   ??? criptografia.c/.h      # Módulo de segurança
?   ??? empresas.c/.h          # Lógica de empresas
?   ??? funcionarios.c/.h      # Lógica de funcionários
?   ??? relatorios.c/.h        # Lógica de relatórios
?   ??? empresas_gui.c         # Interface de empresas
?   ??? funcionarios_gui.c     # Interface de funcionários
?   ??? relatorios_gui.c       # Interface de relatórios
?   ??? main_gui.c             # Ponto de entrada
?   ??? test_data.c/.h         # Dados e testes
?
??? docs/                       # Documentação
?   ??? MANUAL_USUARIO.md
?   ??? MANUAL_INSTALACAO.md
?   ??? MANUAL_DESENVOLVEDOR.md
?   ??? MANUAL_TESTES.md
?
??? config.ini                  # Configurações
??? README.md                   # Informações gerais
??? build_release.bat           # Script de build
```

### 2.4 Configurações do Projeto Visual Studio

#### Propriedades Gerais

**Clique direito no projeto ? Propriedades:**

```
Configuration Properties ? General
?? Configuration Type: Application (.exe)
?? Platform Toolset: v143 (Visual Studio 2022)
?? Windows SDK Version: 10.0 (latest installed)
?? C++ Language Standard: ISO C++14 Standard (/std:c++14)
?? Character Set: Use Multi-Byte Character Set
?? Output Directory: $(SolutionDir)$(Platform)\$(Configuration)\
```

#### C/C++ Settings

**C/C++ ? General:**
```
?? Additional Include Directories: $(ProjectDir);%(AdditionalIncludeDirectories)
?? Debug Information Format: Program Database (/Zi)
?? Warning Level: Level3 (/W3)
?? Treat Warnings As Errors: No
?? SDL checks: Yes (/sdl)
```

**C/C++ ? Preprocessor:**
```
Debug Configuration:
WIN32;_DEBUG;_WINDOWS;%(PreprocessorDefinitions)

Release Configuration:
WIN32;NDEBUG;_WINDOWS;%(PreprocessorDefinitions)
```

**C/C++ ? Code Generation:**
```
Runtime Library:
?? Debug: Multi-threaded Debug (/MTd)
?? Release: Multi-threaded (/MT)

Security Check: Enable Security Check (/GS)
Control Flow Guard: Yes (/guard:cf)
Floating Point Model: Precise (/fp:precise)
Enable Enhanced Instruction Set: Not Set
```

**C/C++ ? Language:**
```
C++ Language Standard: ISO C++14 Standard (/std:c++14)
Enable Run-Time Type Information: Yes (/GR)
Conformance mode: No
```

**C/C++ ? Precompiled Headers:**
```
Precompiled Header: Not Using Precompiled Headers
```

#### Linker Settings

**Linker ? General:**
```
Output File: $(OutDir)$(TargetName)$(TargetExt)
Enable Incremental Linking: Yes (/INCREMENTAL) [Debug]
                            No (/INCREMENTAL:NO) [Release]
```

**Linker ? Debugging:**
```
Generate Debug Info: Yes (/DEBUG:FULL) [Debug]
                     Optimize for Faster Linking (/DEBUG:FASTLINK) [Release]
Generate Map File: No
```

**Linker ? System:**
```
SubSystem: Windows (/SUBSYSTEM:WINDOWS)
Heap Reserve Size: 1048576 (1 MB)
Heap Commit Size: 4096 (4 KB)
Stack Reserve Size: 1048576 (1 MB)
Stack Commit Size: 4096 (4 KB)
```

**Linker ? Advanced:**
```
Entry Point: (leave blank - uses WinMain by default)
Target Machine: MachineX64 (/MACHINE:X64)
```

**Linker ? Command Line:**
```
Additional Options: (none needed)
```

### 2.5 Configurações de Build

#### Debug Configuration

Uso: Desenvolvimento e depuração

```
Properties ? Configuration: Debug | Platform: x64

Otimizações: Disabled (/Od)
Inline Function Expansion: Default
Intrinsic Functions: No
Favor Size Or Speed: Neither
Whole Program Optimization: No
```

#### Release Configuration

Uso: Distribuição final

```
Properties ? Configuration: Release | Platform: x64

Otimizações: Maximize Speed (/O2)
Inline Function Expansion: Any Suitable (/Ob2)
Intrinsic Functions: Yes (/Oi)
Favor Size Or Speed: Favor fast code (/Ot)
Whole Program Optimization: Yes (/GL)
```

---

## 3. Compilação

### 3.1 Compilar via Visual Studio

#### Método 1: Menu Build

```
1. Menu: Build ? Build Solution
   Atalho: Ctrl + Shift + B
   
2. Aguarde conclusão na janela Output
   
3. Verifique resultado:
   ========== Build: 1 succeeded, 0 failed, 0 up-to-date, 0 skipped ==========
```

#### Método 2: Barra de Ferramentas

```
1. Selecione configuração: [Debug ?] ou [Release ?]
2. Selecione plataforma: [x64 ?]
3. Clique no botão: ? Build
```

#### Método 3: Atalhos de Teclado

```
Ctrl + Shift + B    - Build Solution
Ctrl + B            - Build Project
F7                  - Build (depende de configuração)
Ctrl + Break        - Cancel Build
```

### 3.2 Rebuild vs Clean

**Rebuild Solution:**
```
Build ? Rebuild Solution (Ctrl + Alt + F7)

Ação:
1. Deleta todos os arquivos de saída
2. Recompila tudo do zero
3. Uso: Quando há mudanças estruturais ou problemas de linking
```

**Clean Solution:**
```
Build ? Clean Solution

Ação:
1. Remove apenas arquivos intermediários (.obj, .pdb, .exe)
2. Não recompila automaticamente
3. Uso: Limpar antes de Rebuild ou liberar espaço
```

### 3.3 Compilar via Linha de Comando

#### Developer Command Prompt

```
# Abrir Developer Command Prompt
Iniciar ? Visual Studio 2022 ? Developer Command Prompt for VS 2022

# Navegar até projeto
cd D:\Projetos\CoreGestao

# Compilar Debug x64
msbuild CoreGestao.sln /p:Configuration=Debug /p:Platform=x64 /v:minimal

# Compilar Release x64
msbuild CoreGestao.sln /p:Configuration=Release /p:Platform=x64 /v:minimal

# Rebuild
msbuild CoreGestao.sln /t:Rebuild /p:Configuration=Release /p:Platform=x64

# Clean
msbuild CoreGestao.sln /t:Clean /p:Configuration=Debug /p:Platform=x64
```

#### Opções do MSBuild

```
/p:Configuration=Debug|Release     - Configuração
/p:Platform=x64|x86               - Plataforma
/t:Build|Rebuild|Clean            - Target
/v:quiet|minimal|normal|detailed  - Verbosidade
/m                                - Multi-core build
/nr:false                         - Não usar nodes reutilizáveis
```

### 3.4 Script Automatizado

Use o `build_release.bat` fornecido:

```
# Executar script
build_release.bat

# O script automaticamente:
1. Limpa builds anteriores
2. Compila versão Release x64
3. Cria pasta de distribuição
4. Copia executável e arquivos necessários
5. Opcionalmente cria arquivo ZIP
```

### 3.5 Arquivos de Saída

Após compilação bem-sucedida:

```
Debug x64:
x64/Debug/CoreGestao.exe          - Executável debug
x64/Debug/CoreGestao.pdb          - Símbolos de debug
x64/Debug/*.obj                   - Arquivos intermediários

Release x64:
x64/Release/CoreGestao.exe        - Executável otimizado
x64/Release/CoreGestao.pdb        - Símbolos (se gerado)
x64/Release/*.obj                 - Arquivos intermediários
```

### 3.6 Verificar Compilação

#### Error List

```
View ? Error List (Ctrl + \, E)

Tipos de mensagens:
?? Errors (vermelho) - Impedem compilação
?? Warnings (amarelo) - Não impedem, mas devem ser revisados
?? Messages (azul) - Informações
```

#### Output Window

```
View ? Output (Ctrl + Alt + O)

Show output from: [Build ?]

Informações detalhadas:
- Comandos executados
- Arquivos compilados
- Erros e avisos completos
- Tempo de compilação
```

---

## 4. Depuração

### 4.1 Configurar Depuração

#### Debug Properties

```
Projeto ? Properties ? Configuration Properties ? Debugging

Command: $(TargetPath)
Command Arguments: (vazio)
Working Directory: $(ProjectDir)
Debugger Type: Auto
Environment: (vazio)
Merge Environment: Yes
SQL Debugging: No
```

### 4.2 Iniciar Depuração

#### Métodos de Execução

```
Start Debugging (F5):
- Anexa depurador
- Para em breakpoints
- Permite inspeção de variáveis
- Uso: Desenvolvimento e correção de bugs

Start Without Debugging (Ctrl + F5):
- Executa sem depurador
- Mais rápido
- Não para em breakpoints
- Uso: Testar funcionalidade rapidamente
```

#### Comandos de Depuração

```
F5          - Start Debugging / Continue
F10         - Step Over (executa linha atual)
F11         - Step Into (entra em função)
Shift+F11   - Step Out (sai da função atual)
Ctrl+F10    - Run to Cursor
Shift+F5    - Stop Debugging
Ctrl+Shift+F5 - Restart
```

### 4.3 Breakpoints

#### Adicionar Breakpoints

```
Método 1: Clique na margem esquerda da linha de código
Método 2: Posicione cursor e pressione F9
Método 3: Debug ? Toggle Breakpoint
```

#### Tipos de Breakpoints

**Breakpoint Simples:**
```c
int ValidarLogin(const char* usuario, const char* senha)
{
    FILE* f = fopen("data/usuarios.txt", "r");  // ? Clique aqui
    if (!f) {
        // ...
    }
}
```

**Breakpoint Condicional:**
```
1. Adicione breakpoint normal
2. Clique direito no breakpoint vermelho
3. Conditions...
4. Configure:
   ? Conditional Expression
   ?? Is true
   ?? strcmp(usuario, "admin") == 0
```

**Breakpoint com Hit Count:**
```
Conditions ? Hit Count
?? Break when hit count: is equal to 5
?? Útil para loops: para na 5ª iteração
```

**Breakpoint com Actions:**
```
Actions ? Log a message to Output Window
Mensagem: Usuario tentando login: {usuario}
```

#### Gerenciar Breakpoints

```
Debug ? Windows ? Breakpoints (Ctrl + Alt + B)

Ações disponíveis:
?? Enable/Disable All
?? Delete All
?? Export/Import
?? Conditions
?? Actions
```

### 4.4 Janelas de Depuração

#### Autos Window

```
Debug ? Windows ? Autos (Ctrl + Alt + V, A)

Mostra: Variáveis da linha atual e anterior
Útil: Inspeção rápida durante step-by-step
```

#### Locals Window

```
Debug ? Windows ? Locals (Ctrl + Alt + V, L)

Mostra: Todas as variáveis locais da função atual
Inclui: Parâmetros, variáveis locais, this
```

#### Watch Windows

```
Debug ? Windows ? Watch ? Watch 1 (Ctrl + Alt + W, 1)

Uso:
1. Digite expressão para observar
2. Exemplos:
   - usuario
   - strlen(senha)
   - *f
   - usuarios[i].nome
```

**Expressões Avançadas:**
```
Ponteiros:
*ptr                    - Valor apontado
ptr[0], ptr[1]          - Array notation

Casting:
(char*)buffer           - Cast de tipo
((Usuario*)ptr)->nome   - Struct casting

Memória:
&variavel               - Endereço
*(int*)0x12345678       - Valor em endereço específico

Chamadas de função:
strlen(str)             - Chamar função (pode ter side-effects!)
```

#### Call Stack

```
Debug ? Windows ? Call Stack (Ctrl + Alt + C)

Mostra: Sequência de chamadas de função
Uso: Entender fluxo de execução, voltar para funções anteriores
```

#### Memory Windows

```
Debug ? Windows ? Memory ? Memory 1 (Ctrl + Alt + M, 1)

Uso: Inspecionar memória bruta
Endereço: &variavel ou 0x12345678
Display: 1 byte, 2 bytes, 4 bytes, 8 bytes
```

### 4.5 Técnicas de Depuração

#### Debug printf / OutputDebugString

```c
#include <windows.h>

void FuncaoQualquer() {
    char buffer[256];
    sprintf_s(buffer, sizeof(buffer), "Valor de x: %d\n", x);
    OutputDebugStringA(buffer);
    // Aparece na janela Output durante depuração
}
```

#### Conditional Compilation

```c
#ifdef _DEBUG
    // Código apenas em Debug
    MessageBoxA(NULL, "Debug: Entrou na funcao", "Debug", MB_OK);
#endif
```

#### Assert

```c
#include <assert.h>

void ProcessarDados(int* dados) {
    assert(dados != NULL);  // Crash em debug se NULL
    // ...
}
```

#### Data Breakpoint

```
Debug ? New Breakpoint ? Data Breakpoint

Uso: Para quando variável específica é modificada
Endereço: &minhaVariavel
Tamanho: 4 bytes (para int)
```

#### Tracepoint

```
1. Adicione breakpoint
2. Actions ? Log message to Output
3. Desmarque: Continue execution
4. Resultado: Log sem parar execução
```

### 4.6 Análise de Crash

#### Exception Settings

```
Debug ? Windows ? Exception Settings (Ctrl + Alt + E)

Configure:
? Break when thrown:
  ?? C++ Exceptions
  ?? Win32 Exceptions
  ?   ?? Access Violation
  ?   ?? Stack Overflow
  ?? Todas as outras
```

#### Minidump Debugging

```
Se crash em produção:
1. Configure:
   Linker ? Debugging ? Generate Program Database File: Yes
2. Distribua .pdb junto com .exe (ou mantenha separado)
3. Se crash ocorrer, carregue minidump no VS
4. Debug ? Open Crash Dump
```

### 4.7 Performance Profiling

#### Diagnostic Tools

```
Debug ? Windows ? Show Diagnostic Tools (Ctrl + Alt + F2)

Durante depuração, mostra:
?? CPU Usage
?? Memory Usage
?? Events (breakpoints, exceptions)
?? IntelliTrace (se disponível)
```

#### Performance Profiler

```
Alt + F2 ou Debug ? Performance Profiler

Opções:
?? CPU Usage
?? Memory Usage
?? .NET Object Allocation
?? Events

1. Selecione tipo de análise
2. Start
3. Use o aplicativo
4. Stop Collection
5. Analise resultados
```

---

## 5. Estrutura do Código

### 5.1 Arquitetura de Módulos

```
CoreGestao
?? main_gui.c           - Entry point, login, menu
?? criptografia         - Segurança (hash, salt, crypto)
?? empresas             - Lógica de empresas/clientes
?? funcionarios         - Lógica de funcionários/usuários
?? relatorios           - Lógica de relatórios
?? empresas_gui         - UI de empresas
?? funcionarios_gui     - UI de funcionários
?? relatorios_gui       - UI de relatórios
?? test_data            - Testes e dados de exemplo
```

### 5.2 Fluxo de Execução

```
1. WinMain (main_gui.c)
   ?? (Opcional) GerarArquivosTeste()
   ?? (Opcional) RodarTestesUnitarios()
   ?? AbrirTelaLogin(NULL)

2. Tela de Login
   ?? Usuário/Senha digitados
   ?? ValidarLogin()
   ?   ?? Lê data/usuarios.txt
   ?   ?? Compara hash com senha digitada
   ?   ?? Retorna 1 (sucesso) ou 0 (falha)
   ?? Se sucesso ? AbrirMenuInicial()

3. Menu Principal
   ?? Cadastro de Clientes ? AbrirJanelaCadastroCliente()
   ?? Cadastro de Funcionários ? AbrirJanelaCadastroFuncionario()
   ?? Relatório Mensal ? AbrirJanelaRelatorioMensal()
   ?? Relatório Global ? AbrirJanelaRelatorioGlobal()
   ?? Listagem ? AbrirJanelaListagemRelatorios()
   ?? Sair ? DestroyWindow() + PostQuitMessage(0)

4. Message Loop
   ?? GetMessage()
   ?? TranslateMessage()
   ?? DispatchMessage()
```

### 5.3 Convenções de Código

#### Naming Conventions

```c
// Funções públicas: PascalCase
void AbrirTelaLogin(HWND parent);
void GerarArquivosTeste(void);

// Funções estáticas/privadas: camelCase
static void escrever_usuarios_teste(void);
static int ValidarLogin(const char* usuario, const char* senha);

// Constantes: UPPER_CASE
#define ID_LOGIN_BTN  2003
#define MAX_BUFFER_SIZE 1024

// Variáveis locais: camelCase ou snake_case
char userName[128];
int user_count = 0;

// Handles Windows: h + PascalCase
HWND hUser, hPass;
HINSTANCE hInstance;
```

#### Comentários

```c
// Comentário de linha única para explicações rápidas

/*
 * Comentário de bloco para:
 * - Descrição de funções
 * - Explicações complexas
 * - TODOs importantes
 */

/**
 * Documentação estilo Doxygen (recomendado)
 * @param usuario Nome do usuário
 * @param senha Senha em texto plano
 * @return 1 se válido, 0 se inválido
 */
static int ValidarLogin(const char* usuario, const char* senha)
```

#### Formatação

```c
// Indentação: 4 espaços (ou Tab configurado como 4)

// Chaves: Estilo K&R ou Allman (seja consistente)
if (condicao) {
    // código
} else {
    // código
}

// OU

if (condicao)
{
    // código
}
else
{
    // código
}

// Espaçamento
int x = 10;                    // espaço ao redor de =
if (x == 10) { }              // espaço ao redor de ==
funcao(a, b, c);              // espaço após vírgula
```

### 5.4 Padrões de Código

#### Error Handling

```c
// Sempre verificar retornos de funções
FILE* f = fopen("arquivo.txt", "r");
if (!f) {
    // Tratar erro
    MessageBoxA(NULL, "Erro ao abrir arquivo", "Erro", MB_ICONERROR);
    return -1;
}

// Liberar recursos
fclose(f);
```

#### Buffer Management

```c
// Sempre inicializar buffers
char buffer[256] = {0};

// Usar funções seguras
strcpy_s(dest, sizeof(dest), src);
sprintf_s(buffer, sizeof(buffer), "%s", texto);
```

#### Windows API

```c
// Verificar retornos
HWND hwnd = CreateWindowExA(...);
if (!hwnd) {
    MessageBoxA(NULL, "Falha ao criar janela", "Erro", MB_ICONERROR);
    return 0;
}
```

---

## 6. Arquitetura

### 6.1 Camadas

```
???????????????????????????????????????????
?         Camada de Apresentação          ?
?    (main_gui, *_gui.c - Win32 API)     ?
???????????????????????????????????????????
?         Camada de Aplicação             ?
?  (empresas, funcionarios, relatorios)   ?
???????????????????????????????????????????
?         Camada de Segurança             ?
?        (criptografia.c/.h)              ?
???????????????????????????????????????????
?         Camada de Dados                 ?
?       (Arquivos .txt em data/)          ?
???????????????????????????????????????????
```

### 6.2 Módulo de Criptografia

**Responsabilidades:**
- Gerar salt aleatório
- Hash de senhas (FNV-1a 64-bit)
- Criptografia XOR simples (opcional)

**Funções Principais:**
```c
void gerar_salt(char* outHex, size_t outSize);
void hash_senha(const char* senha, const char* saltHex, char* outHex, size_t outSize);
void criptografar(char* texto);
void descriptografar(char* texto);
```

### 6.3 Formato de Dados

#### usuarios.txt
```
Formato: usuario;hash;salt;nome;cpf;rg;email

Exemplo:
admin;a1b2c3d4e5f60708;1234567890abcdef1234567890abcdef;Administrador;;;admin@sistema.com
```

#### clientes.txt
```
Formato: cnpj;empresa;razao;fantasia;tel;email;respNome;respCPF;respRG;respEmail;rua;num;bairro;cidade;estado;cep;abertura

Exemplo:
12.345.678/0001-00;Empresa Alpha;Alpha SA;Alpha;(11)99999-9999;...
```

#### relatorios.txt
```
Formato: codigo;cnpj;periodo;descricao;valor;data

Exemplo:
REL001;12.345.678/0001-00;Janeiro/2024;Relatorio Mensal;10000.00;15/01/2024
```

---

## 7. Boas Práticas

### 7.1 Controle de Versão

#### Git Workflow

```
# Criar branch para nova feature
git checkout -b feature/nova-funcionalidade

# Fazer mudanças e commits
git add .
git commit -m "Adiciona funcionalidade X"

# Atualizar com main
git checkout main
git pull origin main
git checkout feature/nova-funcionalidade
git rebase main

# Merge após revisão
git checkout main
git merge feature/nova-funcionalidade
```

#### Mensagens de Commit

```
Boas:
? "Fix: Corrige validação de CNPJ no cadastro de clientes"
? "Feature: Adiciona exportação de relatórios para PDF"
? "Refactor: Melhora performance da função de busca"

Ruins:
? "fix bug"
? "mudanças"
? "asdfasdf"
```

### 7.2 Code Review

**Checklist de Revisão:**

```
? Código compila sem erros
? Código compila sem avisos (ou avisos justificados)
? Testes passam
? Código segue convenções do projeto
? Funções documentadas
? Sem código comentado/morto
? Sem magic numbers (use constantes)
? Tratamento de erros adequado
? Sem vazamentos de memória
? Sem buffers sem inicialização
```

### 7.3 Documentação

#### Comentários de Código

```c
/**
 * Valida credenciais de login do usuário
 * 
 * @param usuario Nome de usuário (não null, max 127 chars)
 * @param senha Senha em texto plano (não null)
 * @return 1 se credenciais válidas, 0 caso contrário
 * 
 * @note Cria usuário admin automaticamente se arquivo não existir
 * @warning Senha é case-sensitive
 */
static int ValidarLogin(const char* usuario, const char* senha)
```

#### README do Código

Em cada arquivo .c/.h, adicione cabeçalho:

```c
/**
 * @file criptografia.c
 * @brief Módulo de segurança e criptografia
 * @author [Seu Nome]
 * @date 2024-10-23
 * @version 1.0.0
 *
 * Implementa funções de hash, salt e criptografia XOR
 * para proteção de senhas e dados sensíveis.
 */
```

### 7.4 Performance

#### Otimizações

```c
// Use const para parâmetros não modificados
void processar(const char* texto);

// Evite strlen() em loops
size_t len = strlen(texto);
for (size_t i = 0; i < len; i++) { ... }

// Use static para dados constantes
static const char* MESES[] = {"Jan", "Fev", "Mar", ...};

// Cache resultados de cálculos repetidos
int resultado = calcular_complexo();
// Use 'resultado' múltiplas vezes
```

---

## 8. Solução de Problemas

### 8.1 Erros de Compilação Comuns

#### LNK2019: Unresolved External Symbol

**Erro:**
```
error LNK2019: unresolved external symbol _criptografar referenced in function _cadastrarFuncionario
```

**Causa:** Função declarada mas não definida, ou arquivo não incluído no projeto

**Solução:**
```
1. Verifique se criptografia.c está em Source Files no Solution Explorer
2. Verifique se a função está implementada
3. Rebuild Solution (Ctrl + Alt + F7)
```

#### C2065: Undeclared Identifier

**Erro:**
```
error C2065: 'FILE' : undeclared identifier
```

**Causa:** Falta include

**Solução:**
```c
#include <stdio.h>  // Para FILE, fopen, etc.
```

#### C4996: Function Unsafe

**Aviso:**
```
warning C4996: 'strcpy': This function may be unsafe. Consider using strcpy_s instead.
```

**Solução:**
```c
// Use versões seguras
strcpy_s(dest, sizeof(dest), src);
sprintf_s(buffer, sizeof(buffer), "%s", texto);
fopen_s(&f, "arquivo.txt", "r");
```

### 8.2 Erros de Execução

#### Access Violation

**Sintoma:** Crash com "Access violation reading location 0x..."

**Causas Comuns:**
```c
// Ponteiro NULL não verificado
FILE* f = fopen("arquivo.txt", "r");
fprintf(f, "texto");  // ? Se f == NULL, crash

// Solução:
if (f) {
    fprintf(f, "texto");
    fclose(f);
}

// Buffer overflow
char buffer[10];
strcpy(buffer, "texto muito longo");  // ? Overflow

// Solução:
strcpy_s(buffer, sizeof(buffer), "texto");
```

#### Heap Corruption

**Sintoma:** Crash aleatório em malloc/free, ou "HEAP CORRUPTION DETECTED"

**Causas:**
```c
// Escrever além do buffer alocado
char* buf = (char*)malloc(10);
strcpy(buf, "texto muito longo");  // ?

// Double free
free(ptr);
free(ptr);  // ? Crash

// Use after free
free(ptr);
*ptr = 'a';  // ? Acesso a memória liberada
```

**Ferramenta de Diagnóstico:**
```
1. Project Properties ? C/C++ ? General
2. Enable Address Sanitizer: Yes
3. Rebuild e execute
4. ASan irá detectar e reportar problemas de memória
```

### 8.3 Problemas de Depuração

#### Símbolos Não Carregados

**Sintoma:** "No symbols have been loaded for this document"

**Solução:**
```
1. Verify:
   C/C++ ? General ? Debug Information Format: /Zi
   Linker ? Debugging ? Generate Debug Info: Yes

2. Debug ? Options ? Symbols
   Add symbol file (.pdb) location

3. Rebuild Solution
```

#### Breakpoint Não Para

**Causas:**
```
1. Código não executado (verifique fluxo)
2. Compilado em Release com otimizações (use Debug)
3. Breakpoint em código morto (eliminado pelo compilador)
4. Depurador não anexado corretamente
```

**Solução:**
```
- Use Configuration: Debug
- Disable optimizations (C/C++ ? Optimization ? Disabled)
- Verifique se código realmente executa (adicione OutputDebugString)
```

---

## Apêndices

### A. Atalhos Úteis do Visual Studio

| Ação | Atalho |
|------|--------|
| Build Solution | Ctrl + Shift + B |
| Start Debugging | F5 |
| Start Without Debugging | Ctrl + F5 |
| Toggle Breakpoint | F9 |
| Step Over | F10 |
| Step Into | F11 |
| Step Out | Shift + F11 |
| Go To Definition | F12 |
| Find in Files | Ctrl + Shift + F |
| Comment Selection | Ctrl + K, C |
| Uncomment Selection | Ctrl + K, U |
| Format Document | Ctrl + K, D |
| IntelliSense | Ctrl + Space |

### B. Ferramentas Externas Úteis

- **Dependency Walker:** Verificar DLLs necessárias
- **Process Monitor:** Monitorar acessos a arquivos
- **WinDbg:** Debugging avançado de crashes
- **Valgrind (via WSL):** Análise de memória
- **Doxygen:** Gerar documentação do código

### C. Recursos de Aprendizado

- Microsoft Docs: https://docs.microsoft.com/cpp/
- Win32 API Reference: https://docs.microsoft.com/windows/win32/api/
- Stack Overflow: https://stackoverflow.com/questions/tagged/visual-c++
- GitHub: Projetos open-source similares

---

**Versão do Manual:** 1.0.0  
**Última Atualização:** Outubro 2025  
**Autor:** [Seu Nome]
