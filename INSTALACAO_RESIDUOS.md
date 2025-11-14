# ?? Guia Rápido - Módulo de Resíduos Mensais

## ? Instalação Completa

### 1. Arquivos Criados

Os seguintes arquivos foram adicionados ao seu projeto:

```
CoreGestao/
??? residuos_mensais.h           # Header do módulo
??? residuos_mensais.c           # Implementação
??? residuos_mensais_gui.c       # Interface gráfica
??? docs/
    ??? MANUAL_RESIDUOS_MENSAIS.md   # Documentação completa
```

### 2. Modificações no Projeto

**Arquivos modificados:**
- ? `main_gui.c` - Adicionado botões e inicialização
- ? `config.ini` - Adicionadas configurações
- ? `CoreGestao.vcxproj.filters` - (Adicionar manualmente)

---

## ?? PASSO 1: Adicionar Arquivos ao Projeto Visual Studio

### Manualmente no Visual Studio:

1. **Solution Explorer** ? Clique direito em **CoreGestao**
2. **Add** ? **Existing Item...**
3. Selecione os arquivos:
   - `residuos_mensais.h`
   - `residuos_mensais.c`
   - `residuos_mensais_gui.c`
4. Clique **Add**

### Ou via .vcxproj (XML):

Abra `CoreGestao.vcxproj` em editor de texto e adicione:

```xml
<ItemGroup>
  <ClInclude Include="residuos_mensais.h" />
</ItemGroup>

<ItemGroup>
  <ClCompile Include="residuos_mensais.c" />
  <ClCompile Include="residuos_mensais_gui.c" />
</ItemGroup>
```

---

## ?? PASSO 2: Configurar Firebase (Cloud)

### 2.1 Criar Projeto Firebase

1. Acesse: https://console.firebase.google.com
2. Clique **"Add project"** (Adicionar projeto)
3. Nome: `coregestao` (ou outro nome)
4. Siga o assistente de criação

### 2.2 Obter Credenciais

1. No Console Firebase, clique **?? Project Settings**
2. Na aba **"General"**, encontre:
   - **Web API Key**
   - **Project ID**

### 2.3 Configurar no CoreGestao

Abra `config.ini` e edite:

```ini
[Cloud]
EnableCloud=true
CloudService=firebase

; ?? SUBSTITUA COM SUAS CREDENCIAIS REAIS
FirebaseAPIKey=AIzaSyC7xxxxxxxxxxxxxxxxxxxxxxxxxxx
FirebaseProjectID=coregestao-12345
FirebaseDatabaseURL=https://coregestao-12345.firebaseio.com
FirebaseStorageBucket=coregestao-12345.appspot.com
```

### 2.4 Habilitar Firestore

1. No Console Firebase ? **Build** ? **Firestore Database**
2. Clique **"Create database"**
3. Escolha **"Start in production mode"** (ou test mode para desenvolvimento)
4. Selecione localização (ex: us-central1)

### 2.5 Configurar Regras de Segurança (Opcional para desenvolvimento)

```javascript
rules_version = '2';
service cloud.firestore {
  match /databases/{database}/documents {
    // Permitir leitura/escrita para teste (?? NÃO USE EM PRODUÇÃO)
    match /{document=**} {
 allow read, write: if true;
    }
  }
}
```

---

## ?? PASSO 3: Compilar o Projeto

### 3.1 No Visual Studio:

1. **Build** ? **Rebuild Solution** (Ctrl + Shift + B)
2. Aguardar compilação
3. Verificar se não há erros

### 3.2 Erros Comuns:

**Erro: "Cannot open include file 'residuos_mensais.h'"**
- ? Solução: Adicionar arquivos ao projeto (Passo 1)

**Erro: "Unresolved external symbol"**
- ? Solução: Adicionar .c files ao projeto

**Erro: "InternetGetConnectedState not found"**
- ? Solução: Já foi corrigido no cloud_service.c

---

## ?? PASSO 4: Testar o Sistema

### 4.1 Executar

1. Pressione **F5** (Debug) ou **Ctrl + F5** (Release)
2. Fazer login:
   - Usuário: `admin`
   - Senha: `admin123`

### 4.2 Novo Menu

Você verá o novo menu:

```
??? COREGESTAO - MENU PRINCIPAL ???

[Cadastro de Clientes]
[Cadastro de Funcionários]

??? RESÍDUOS AMBIENTAIS ???
[?? Atualização Mensal de Resíduos]     ? NOVO!
[?? Estatísticas de Resíduos]           ? NOVO!

??? RELATÓRIOS ???
[Relatório Mensal]  [Relatório Global]
[Listagem de Relatórios]

[Sair]
```

### 4.3 Testar Funcionalidades

**Teste 1: Registrar Resíduo**
1. Clique **"?? Atualização Mensal de Resíduos"**
2. Preencha:
   - Mês: Outubro (ou mês atual)
   - Ano: 2024
   - CNPJ: 12345678000199
   - Nome: Empresa Teste LTDA
   - Resíduos Orgânicos: 150.50
   - Custo Coleta: 500.00
3. Clique **"Calcular Totais"**
4. Clique **"Salvar Registro"**
5. ? Deve aparecer: "Registro salvo com sucesso!"

**Teste 2: Ver Estatísticas**
1. Clique **"?? Estatísticas de Resíduos"**
2. ? Deve mostrar resumo do mês

**Teste 3: Sincronização Cloud**
1. Na janela de atualização, clique **"Sincronizar Cloud"**
2. ? Se configurado corretamente, sincroniza com Firebase
3. ?? Se sem internet, mostra aviso mas salva localmente

---

## ?? PASSO 5: Verificar Dados

### 5.1 Arquivo Local

Verificar se criou: `data/residuos_mensais.dat`

### 5.2 Firebase Console

1. Acesse Console Firebase
2. **Firestore Database**
3. Procurar coleção: `residuos_mensais`
4. ? Deve ter documento com dados cadastrados

---

## ?? Configurações Opcionais

### Alertas Automáticos

Editar `config.ini`:

```ini
[ResiduosMensais]
AlertarPendencias=true
DiaAlerta=5              # Alertar no dia 5 de cada mês
```

### Exportação Automática

```ini
ExportarAutomatico=true
FormatoExportacao=csv    # ou txt, ou ambos
```

### Sincronização Automática

```ini
[Cloud]
AutoSyncOnConnect=true
AutoSyncInterval=60      # Sincronizar a cada 60 minutos
```

---

## ?? Uso Mensal

### Fluxo de Trabalho Mensal:

**Todo mês:**

1. **Dia 1-5:** Sistema alerta pendências
2. **Até dia 10:** Atualizar dados de todos os clientes
3. **Dia 15:** Gerar relatórios
4. **Fim do mês:** Exportar dados para backup

### Atualizar Dados:

```
Menu ? ?? Atualização Mensal de Resíduos

Para cada cliente:
1. Selecionar Mês/Ano
2. Informar CNPJ
3. Preencher quantidades de resíduos
4. Preencher custos
5. Calcular Totais
6. Salvar
```

### Ver Comparações:

```
Menu ? ?? Estatísticas de Resíduos
```

Mostra:
- Total de clientes atualizados
- Total de resíduos do mês
- Custo total do mês
- Médias por cliente
- Comparação com mês anterior (%)

---

## ?? Troubleshooting

### Problema: Botões não aparecem no menu

**Solução:**
- Verificar se compilou sem erros
- Verificar se includes foram adicionados em `main_gui.c`

### Problema: Erro ao salvar dados

**Solução:**
- Verificar se pasta `data/` existe
- Verificar permissões de escrita

### Problema: Sincronização cloud falha

**Possíveis causas:**
1. Sem internet ? ? Normal, salva localmente
2. Firebase não configurado ? ? Configure credenciais
3. Firestore não habilitado ? ? Habilitar no Console

**Verificar:**
```c
// Em WinMain, descomentar linha:
MessageBoxA(NULL, "? Cloud conectado!", "CoreGestao", MB_ICONINFORMATION);
```

### Problema: Dados não sincronizam

**Debug:**
1. Verificar `config.ini` ? `EnableCloud=true`
2. Verificar credenciais Firebase
3. Verificar regras de segurança no Firestore
4. Verificar conectividade de internet

---

## ?? Documentação Completa

Para detalhes completos, consulte:
- `docs/MANUAL_RESIDUOS_MENSAIS.md` - Manual completo
- `docs/MANUAL_CLOUD.md` - Configuração Firebase
- `README_CLOUD.md` - Guia rápido cloud

---

## ?? Próximos Passos

Após instalação e testes:

1. ? Cadastrar clientes reais
2. ? Configurar Firebase com credenciais reais
3. ? Ajustar regras de segurança do Firestore
4. ? Configurar alertas mensais
5. ? Testar exportação de relatórios
6. ? Fazer backup regular de `data/`

---

## ?? Suporte

**Dúvidas sobre:**
- Instalação ? Este arquivo
- Uso ? `docs/MANUAL_RESIDUOS_MENSAIS.md`
- Firebase ? `docs/MANUAL_CLOUD.md`
- Desenvolvimento ? `docs/MANUAL_DESENVOLVEDOR.md`

---

**Versão:** 1.0.0  
**Data:** Novembro 2024  
**Status:** ? Pronto para uso
