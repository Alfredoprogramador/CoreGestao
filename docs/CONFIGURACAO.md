# Manual de Configuração - CoreGestao

## Sumário
1. [Introdução](#1-introdução)
2. [Arquivo config.ini](#2-arquivo-configini)
3. [Configurações por Seção](#3-configurações-por-seção)
4. [Cenários de Uso](#4-cenários-de-uso)
5. [Solução de Problemas](#5-solução-de-problemas)
6. [Variáveis de Ambiente](#6-variáveis-de-ambiente)

---

## 1. Introdução

### 1.1 Sobre a Configuração

O CoreGestao utiliza um arquivo de configuração em formato INI para permitir personalização do comportamento do sistema sem necessidade de recompilação.

**Características:**
- Formato simples e legível (INI)
- Comentários com instruções
- Valores padrão seguros
- Validação básica

### 1.2 Localização do Arquivo

```
Localização Padrão:
C:\Program Files\CoreGestao\config.ini

Alternativa (Desenvolvimento):
D:\Projetos\CoreGestao\config.ini
```

### 1.3 Sintaxe Básica

```ini
; Comentário (linha ignorada)

[SecaoNome]  ; Nome da seção
Chave=Valor  ; Par chave-valor
ChaveTexto=Meu Texto
ChaveBoolean=true
ChaveNumero=123
```

**Regras:**
- Linhas com `;` são comentários
- Seções entre `[colchetes]`
- Formato: `Chave=Valor` (sem espaços ao redor do `=`)
- Valores booleanos: `true` ou `false` (minúsculas)
- Caminhos: use `/` ou `\\` (não `\`)

---

## 2. Arquivo config.ini

### 2.1 Estrutura Geral

```
config.ini
?? [Geral]               - Configurações gerais
?? [Diretorios]          - Caminhos de diretórios
?? [Login]               - Autenticação
?? [Interface]           - Aparência
?? [Seguranca]           - Criptografia e segurança
?? [Arquivos]            - Nomes de arquivos
?? [Debug]               - Desenvolvimento
?? [Backup]              - Backup automático
?? [Performance]         - Otimizações
?? [Relatorios]          - Exportação
?? [Validacoes]          - Validações de dados
?? [Avancado]            - Configurações avançadas
?? [Rede]                - Rede (futuro)
```

### 2.2 Como Editar

#### Via Notepad

```
1. Navegar até C:\Program Files\CoreGestao\
2. Clicar direito em config.ini
3. Abrir com ? Notepad
4. Fazer alterações
5. Salvar (Ctrl+S)
6. Fechar Notepad
7. Reiniciar CoreGestao
```

#### Via Visual Studio Code (Recomendado)

```
1. Abrir VS Code
2. File ? Open File
3. Selecionar config.ini
4. Editar (IntelliSense disponível para sintaxe INI)
5. Salvar
6. Reiniciar CoreGestao
```

### 2.3 Backup Antes de Editar

```
# Windows PowerShell
Copy-Item "C:\Program Files\CoreGestao\config.ini" "C:\Program Files\CoreGestao\config.ini.backup"

# Prompt de Comando
copy "C:\Program Files\CoreGestao\config.ini" "C:\Program Files\CoreGestao\config.ini.backup"
```

---

## 3. Configurações por Seção

### 3.1 Seção [Geral]

#### AppName
```ini
AppName=CoreGestao
```
**Descrição:** Nome da aplicação exibido em títulos de janela  
**Tipo:** String  
**Padrão:** `CoreGestao`  
**Exemplo:** `AppName=Meu Sistema de Gestão`

#### Version
```ini
Version=1.0.0
```
**Descrição:** Versão do sistema  
**Tipo:** String (formato: X.Y.Z)  
**Padrão:** `1.0.0`  
**Uso:** Informacional, exibido em "Sobre"

#### Language
```ini
Language=pt-BR
```
**Descrição:** Idioma da interface  
**Tipo:** String  
**Valores:** `pt-BR`, `en-US`  
**Padrão:** `pt-BR`  
**Nota:** ?? Apenas `pt-BR` implementado atualmente

---

### 3.2 Seção [Diretorios]

#### DataDir
```ini
DataDir=data
```
**Descrição:** Diretório onde arquivos de dados são armazenados  
**Tipo:** String (caminho relativo ou absoluto)  
**Padrão:** `data`  
**Exemplos:**
```ini
DataDir=data                          ; Relativo ao executável
DataDir=C:/CoreGestao/Dados           ; Absoluto (use / ou \\)
DataDir=D:\\Projetos\\CoreGestao\\data ; Absoluto (escape \\)
```

#### AutoCreateDataDir
```ini
AutoCreateDataDir=true
```
**Descrição:** Criar diretório automaticamente se não existir  
**Tipo:** Boolean  
**Valores:** `true`, `false`  
**Padrão:** `true`  
**Recomendação:** Mantenha `true` para conveniência

#### BackupDir
```ini
BackupDir=backup
```
**Descrição:** Diretório para backups automáticos  
**Tipo:** String  
**Padrão:** `backup`  
**Nota:** Usado apenas se `AutoBackup=true` em [Backup]

---

### 3.3 Seção [Login]

#### AutoCreateAdmin
```ini
AutoCreateAdmin=true
```
**Descrição:** Criar usuário admin automaticamente na 1ª execução  
**Tipo:** Boolean  
**Padrão:** `true`  
**Comportamento:**
- `true`: Cria admin/admin123 se usuarios.txt não existir
- `false`: Não cria usuário automaticamente

#### DefaultUser
```ini
DefaultUser=admin
```
**Descrição:** Nome do usuário administrador padrão  
**Tipo:** String  
**Padrão:** `admin`  
**Nota:** Senha padrão é hardcoded como `admin123`

#### SessionTimeout
```ini
SessionTimeout=0
```
**Descrição:** Timeout de sessão em minutos  
**Tipo:** Integer  
**Valores:** `0` = sem timeout, `> 0` = minutos até logout automático  
**Padrão:** `0`  
**Nota:** ?? Funcionalidade em desenvolvimento

---

### 3.4 Seção [Interface]

#### Theme
```ini
Theme=light
```
**Descrição:** Tema visual  
**Tipo:** String  
**Valores:** `light`, `dark`  
**Padrão:** `light`  
**Nota:** ?? Apenas `light` implementado

#### FontSize
```ini
FontSize=12
```
**Descrição:** Tamanho da fonte em pontos  
**Tipo:** Integer  
**Faixa:** `8` a `20`  
**Padrão:** `12`  
**Recomendações:**
- `10`: Telas pequenas
- `12`: Padrão
- `14-16`: Acessibilidade/telas grandes

#### FontName
```ini
FontName=Segoe UI
```
**Descrição:** Nome da fonte  
**Tipo:** String  
**Padrão:** `Segoe UI`  
**Alternativas:** `Arial`, `Tahoma`, `Verdana`, `Calibri`  
**Nota:** Fonte deve estar instalada no sistema

---

### 3.5 Seção [Seguranca]

#### SaltSize
```ini
SaltSize=16
```
**Descrição:** Tamanho do salt em bytes  
**Tipo:** Integer  
**Padrão:** `16` (gera 32 caracteres hexadecimais)  
**Faixa:** `8` a `32`  
**?? CRÍTICO:** NÃO ALTERE após cadastrar usuários! Senhas antigas não funcionarão.

#### HashAlgorithm
```ini
HashAlgorithm=fnv1a64
```
**Descrição:** Algoritmo de hash  
**Tipo:** String  
**Valores:** `fnv1a64`  
**Padrão:** `fnv1a64`  
**?? CRÍTICO:** NÃO ALTERE após cadastrar usuários!

#### EnableEncryption
```ini
EnableEncryption=false
```
**Descrição:** Habilitar criptografia XOR adicional  
**Tipo:** Boolean  
**Padrão:** `false`  
**Uso:** Criptografia opcional de dados sensíveis além do hash

#### RequireStrongPasswords
```ini
RequireStrongPasswords=false
```
**Descrição:** Forçar senhas fortes  
**Tipo:** Boolean  
**Padrão:** `false`  
**Nota:** ?? Funcionalidade em desenvolvimento

#### MinPasswordLength
```ini
MinPasswordLength=6
```
**Descrição:** Tamanho mínimo da senha  
**Tipo:** Integer  
**Padrão:** `6`  
**Recomendação:** `8` ou mais  
**Nota:** ?? Funcionalidade em desenvolvimento

---

### 3.6 Seção [Arquivos]

#### UsersFile
```ini
UsersFile=usuarios.txt
```
**Descrição:** Nome do arquivo de usuários/funcionários  
**Tipo:** String  
**Padrão:** `usuarios.txt`  
**Localização:** Dentro de `DataDir`

#### ClientsFile
```ini
ClientsFile=clientes.txt
```
**Descrição:** Nome do arquivo de clientes/empresas  
**Tipo:** String  
**Padrão:** `clientes.txt`

#### ReportsFile
```ini
ReportsFile=relatorios.txt
```
**Descrição:** Nome do arquivo de relatórios  
**Tipo:** String  
**Padrão:** `relatorios.txt`

#### FileEncoding
```ini
FileEncoding=ANSI
```
**Descrição:** Codificação dos arquivos de dados  
**Tipo:** String  
**Valores:** `ANSI`, `UTF-8`  
**Padrão:** `ANSI`  
**Nota:** ANSI para compatibilidade com sistemas legados

---

### 3.7 Seção [Debug]

#### DebugMode
```ini
DebugMode=false
```
**Descrição:** Ativar modo de depuração  
**Tipo:** Boolean  
**Padrão:** `false`  
**?? Aviso:** Use APENAS em desenvolvimento. Exibe mensagens de debug.

#### GenerateTestData
```ini
GenerateTestData=false
```
**Descrição:** Gerar dados de teste na inicialização  
**Tipo:** Boolean  
**Padrão:** `false`  
**Efeito:** Cria 3 usuários, 3 clientes, 3 relatórios de exemplo

#### RunUnitTests
```ini
RunUnitTests=false
```
**Descrição:** Executar testes unitários na inicialização  
**Tipo:** Boolean  
**Padrão:** `false`  
**Efeito:** Exibe MessageBoxes com resultados dos testes

#### EnableLogging
```ini
EnableLogging=false
```
**Descrição:** Gravar log de operações  
**Tipo:** Boolean  
**Padrão:** `false`  
**Arquivo:** Definido em `LogFile`

#### LogFile
```ini
LogFile=coregestao.log
```
**Descrição:** Nome do arquivo de log  
**Tipo:** String  
**Padrão:** `coregestao.log`  
**Localização:** Mesmo diretório do executável

#### LogLevel
```ini
LogLevel=INFO
```
**Descrição:** Nível de detalhe do log  
**Tipo:** String  
**Valores:**
- `ERROR`: Apenas erros
- `WARNING`: Erros e avisos
- `INFO`: Erros, avisos e informações
- `DEBUG`: Tudo (muito verboso)
**Padrão:** `INFO`

---

### 3.8 Seção [Backup]

#### AutoBackup
```ini
AutoBackup=false
```
**Descrição:** Habilitar backup automático  
**Tipo:** Boolean  
**Padrão:** `false`  
**Recomendação:** `true` para produção

#### BackupInterval
```ini
BackupInterval=7
```
**Descrição:** Intervalo entre backups em dias  
**Tipo:** Integer  
**Padrão:** `7` (semanal)  
**Exemplos:**
- `1`: Diário
- `7`: Semanal
- `30`: Mensal

#### BackupDir
```ini
BackupDir=backup
```
**Descrição:** Diretório para backups  
**Tipo:** String  
**Padrão:** `backup`  
**Exemplo:** `C:/Backups/CoreGestao`

#### MaxBackups
```ini
MaxBackups=10
```
**Descrição:** Número máximo de backups mantidos  
**Tipo:** Integer  
**Padrão:** `10`  
**Comportamento:** Backups mais antigos são deletados automaticamente  
**`0`**: Ilimitado (não recomendado)

#### BackupTimestamp
```ini
BackupTimestamp=true
```
**Descrição:** Incluir timestamp no nome do backup  
**Tipo:** Boolean  
**Padrão:** `true`  
**Exemplo de nome:** `usuarios_2024-10-23_14-30-00.txt`

---

### 3.9 Seção [Performance]

#### ReadBufferSize
```ini
ReadBufferSize=4096
```
**Descrição:** Tamanho do buffer de leitura em bytes  
**Tipo:** Integer  
**Valores típicos:** `1024`, `2048`, `4096`, `8192`  
**Padrão:** `4096`  
**Nota:** Maior = mais rápido, mais memória

#### EnableCache
```ini
EnableCache=false
```
**Descrição:** Manter dados em cache na memória  
**Tipo:** Boolean  
**Padrão:** `false`  
**Efeito:** Reduz acessos ao disco, aumenta uso de RAM

#### MaxCacheSize
```ini
MaxCacheSize=50
```
**Descrição:** Tamanho máximo do cache em MB  
**Tipo:** Integer  
**Padrão:** `50`  
**Usado:** Apenas se `EnableCache=true`

#### PreloadData
```ini
PreloadData=false
```
**Descrição:** Pré-carregar dados na inicialização  
**Tipo:** Boolean  
**Padrão:** `false`  
**Efeito:** Sistema mais rápido, inicialização mais lenta

---

### 3.10 Seção [Relatorios]

#### DefaultExportFormat
```ini
DefaultExportFormat=TXT
```
**Descrição:** Formato padrão de exportação  
**Tipo:** String  
**Valores:** `TXT`, `CSV`, `PDF`  
**Padrão:** `TXT`  
**Nota:** ?? Apenas `TXT` implementado

#### ExportDir
```ini
ExportDir=relatorios_exportados
```
**Descrição:** Diretório padrão para exportação  
**Tipo:** String  
**Padrão:** `relatorios_exportados`

#### IncludeHeader
```ini
IncludeHeader=true
```
**Descrição:** Incluir cabeçalho nos relatórios exportados  
**Tipo:** Boolean  
**Padrão:** `true`

#### CSVSeparator
```ini
CSVSeparator=;
```
**Descrição:** Separador de campos em CSV  
**Tipo:** String (1 caractere)  
**Valores:** `;`, `,`, `\t` (tab)  
**Padrão:** `;` (ponto-e-vírgula, padrão brasileiro)

---

### 3.11 Seção [Validacoes]

#### ValidateCPF
```ini
ValidateCPF=false
```
**Descrição:** Validar formato/dígitos verificadores de CPF  
**Tipo:** Boolean  
**Padrão:** `false`  
**Nota:** ?? Funcionalidade em desenvolvimento

#### ValidateCNPJ
```ini
ValidateCNPJ=false
```
**Descrição:** Validar formato/dígitos verificadores de CNPJ  
**Tipo:** Boolean  
**Padrão:** `false`  
**Nota:** ?? Funcionalidade em desenvolvimento

#### ValidateEmail
```ini
ValidateEmail=false
```
**Descrição:** Validar formato de e-mail  
**Tipo:** Boolean  
**Padrão:** `false`  
**Nota:** ?? Funcionalidade em desenvolvimento

#### AllowEmptyOptionalFields
```ini
AllowEmptyOptionalFields=true
```
**Descrição:** Permitir campos opcionais vazios  
**Tipo:** Boolean  
**Padrão:** `true`

---

### 3.12 Seção [Avancado]

#### DateFormat
```ini
DateFormat=DD/MM/YYYY
```
**Descrição:** Formato de data  
**Tipo:** String  
**Valores:** `DD/MM/YYYY`, `MM/DD/YYYY`, `YYYY-MM-DD`  
**Padrão:** `DD/MM/YYYY` (padrão brasileiro)

#### TimeFormat
```ini
TimeFormat=24h
```
**Descrição:** Formato de hora  
**Tipo:** String  
**Valores:** `12h`, `24h`  
**Padrão:** `24h`

#### DecimalSeparator
```ini
DecimalSeparator=,
```
**Descrição:** Separador decimal  
**Tipo:** String (1 caractere)  
**Valores:** `,`, `.`  
**Padrão:** `,` (vírgula, padrão brasileiro)

#### ThousandsSeparator
```ini
ThousandsSeparator=.
```
**Descrição:** Separador de milhares  
**Tipo:** String (1 caractere)  
**Valores:** `.`, `,`, ` ` (espaço), `` (nenhum)  
**Padrão:** `.` (ponto, padrão brasileiro)

---

## 4. Cenários de Uso

### 4.1 Desenvolvimento

```ini
[Debug]
DebugMode=true
GenerateTestData=true
RunUnitTests=true
EnableLogging=true
LogLevel=DEBUG

[Performance]
EnableCache=true
PreloadData=false
```

### 4.2 Produção

```ini
[Debug]
DebugMode=false
GenerateTestData=false
RunUnitTests=false
EnableLogging=true
LogLevel=WARNING

[Backup]
AutoBackup=true
BackupInterval=1
MaxBackups=30

[Performance]
EnableCache=true
ReadBufferSize=8192
PreloadData=true
```

### 4.3 Testes/QA

```ini
[Debug]
DebugMode=true
GenerateTestData=true
RunUnitTests=true
EnableLogging=true
LogLevel=INFO

[Backup]
AutoBackup=false
```

### 4.4 Instalação Portátil

```ini
[Diretorios]
DataDir=.\data
BackupDir=.\backup

[Relatorios]
ExportDir=.\exportados
```

### 4.5 Instalação em Rede (Experimental)

```ini
[Diretorios]
DataDir=Z:/Compartilhado/CoreGestao/data

[Backup]
AutoBackup=true
BackupDir=Z:/Compartilhado/CoreGestao/backup
```

?? **Aviso:** Uso em rede não é oficialmente suportado e pode causar corrupção de dados.

---

## 5. Solução de Problemas

### 5.1 Configuração Não Aplicada

**Problema:** Alterações no config.ini não surtem efeito

**Soluções:**
```
1. Verificar sintaxe:
   - Chave=Valor (sem espaços)
   - Booleanos em minúsculas (true/false)
   - Seção [entre colchetes]

2. Reiniciar o programa completamente

3. Verificar se o arquivo está sendo lido do local correto:
   - Use EnableLogging=true
   - Verifique log para mensagens de erro

4. Restaurar de backup se corrompido
```

### 5.2 Arquivo Corrompido

**Sintoma:** Programa não inicia ou comportamento estranho

**Solução:**
```
1. Restaurar backup:
   copy config.ini.backup config.ini

2. Ou baixar/recriar config.ini padrão

3. Ou deletar config.ini (programa usará valores padrão hardcoded)
```

### 5.3 Valores Inválidos

**Problema:** Valores fora da faixa esperada

**Solução:**
```
Valores seguros:

FontSize: 8-20
SaltSize: 16 (não alterar)
ReadBufferSize: 1024-8192
MaxBackups: 1-50
LogLevel: ERROR, WARNING, INFO, DEBUG
```

### 5.4 Caminhos Não Funcionam

**Problema:** Diretórios não são encontrados

**Soluções:**
```
1. Usar barras corretas:
   ? C:/Dados ou C:\\Dados
   ? C:\Dados

2. Usar caminhos absolutos se relativos não funcionam:
   DataDir=C:/Program Files/CoreGestao/data

3. Verificar permissões de escrita

4. Usar diretório do usuário se sem permissões:
   DataDir=C:/Users/SeuNome/AppData/Local/CoreGestao/data
```

---

## 6. Variáveis de Ambiente

### 6.1 Sobrescrever Configurações

O sistema pode aceitar variáveis de ambiente (se implementado):

```
# PowerShell
$env:COREGESTAO_DATA_DIR = "D:\Dados\CoreGestao"
$env:COREGESTAO_DEBUG = "true"
.\CoreGestao.exe

# Prompt de Comando
set COREGESTAO_DATA_DIR=D:\Dados\CoreGestao
set COREGESTAO_DEBUG=true
CoreGestao.exe
```

### 6.2 Variáveis Suportadas

```
COREGESTAO_DATA_DIR      - Sobrescreve DataDir
COREGESTAO_DEBUG         - Sobrescreve DebugMode
COREGESTAO_CONFIG_FILE   - Caminho alternativo para config.ini
```

**Nota:** ?? Verificar implementação real no código.

---

## Apêndices

### A. Exemplo de config.ini Completo

Ver arquivo `config.ini` fornecido no pacote.

### B. Validação de config.ini

**Script PowerShell para validar:**

```powershell
# ValidarConfig.ps1
$configPath = "C:\Program Files\CoreGestao\config.ini"

if (Test-Path $configPath) {
    Write-Host "? Arquivo encontrado" -ForegroundColor Green
    
    $content = Get-Content $configPath
    $linhas = $content | Where-Object { $_ -match "^[^;]" -and $_ -match "=" }
    
    Write-Host "Total de configurações: $($linhas.Count)"
    
    # Verificar sintaxe básica
    foreach ($linha in $linhas) {
        if ($linha -notmatch "^\w+=.+$") {
            Write-Host "? Sintaxe suspeita: $linha" -ForegroundColor Yellow
        }
    }
} else {
    Write-Host "? Arquivo não encontrado" -ForegroundColor Red
}
```

### C. Template de Seção Personalizada

Se desejar adicionar suas próprias configurações:

```ini
[MinhaSecao]
; Suas configurações personalizadas
MinhaConfiguracao=valor
OutraConfiguracao=123
```

**Nota:** Código precisa ser modificado para ler estas configurações.

---

**Versão do Manual:** 1.0.0  
**Última Atualização:** Outubro 2025  
**Autor:** [Seu Nome]
