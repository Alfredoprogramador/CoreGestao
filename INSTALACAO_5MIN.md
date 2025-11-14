# ?? GUIA VISUAL - Instalação em 5 Minutos

## ? Instalação Rápida

### ?? PASSO 1: Adicionar Arquivos (2 minutos)

1. **Abra o Visual Studio 2022**
   ```
   Abrir ? CoreGestao.sln
   ```

2. **No Solution Explorer:**
   ```
   Clique direito em "CoreGestao" (projeto, não solution)
   ?
   Add
   ?
   Existing Item...
   ```

3. **Selecione os 3 arquivos:**
   ```
   ? residuos_mensais.h
   ? residuos_mensais.c
   ? residuos_mensais_gui.c
   ```

4. **Clique Add**

? Arquivos adicionados!

---

### ?? PASSO 2: Descomentar Código (1 minuto)

**Abra:** `main_gui.c`

**Encontre e descomente (remover //):**

#### Linha ~9:
```c
// ANTES:
// #include "residuos_mensais.h"

// DEPOIS:
#include "residuos_mensais.h"
```

#### Linhas ~27-30:
```c
// ANTES:
// void AbrirJanelaResiduoMensal(HWND hwndParent);
// void AbrirJanelaEstatisticasResiduos(HWND hwndParent);
// BOOL ResiduoMensal_VerificarPendenciasAtualizacao(void);

// DEPOIS:
void AbrirJanelaResiduoMensal(HWND hwndParent);
void AbrirJanelaEstatisticasResiduos(HWND hwndParent);
BOOL ResiduoMensal_VerificarPendenciasAtualizacao(void);
```

#### Dentro de MenuWndProc (linha ~140):
```c
// ANTES:
// case ID_MENU_RESIDUOS:    AbrirJanelaResiduoMensal(hwnd); break;
// case ID_MENU_ESTATISTICAS: AbrirJanelaEstatisticasResiduos(hwnd); break;

// DEPOIS:
case ID_MENU_RESIDUOS:    AbrirJanelaResiduoMensal(hwnd); break;
case ID_MENU_ESTATISTICAS: AbrirJanelaEstatisticasResiduos(hwnd); break;
```

#### Dentro de WinMain (linha ~175):
```c
// ANTES (bloco comentado):
/*
SYSTEMTIME st;
GetLocalTime(&st);
...
*/

// DEPOIS (remover /* e */):
SYSTEMTIME st;
GetLocalTime(&st);

if (st.wDay == 5) {
    if (ResiduoMensal_VerificarPendenciasAtualizacao()) {
        MessageBoxA(NULL,
      "?? ATUALIZAÇÃO MENSAL PENDENTE!\n\n"
       "Há clientes sem atualização de resíduos neste mês.\n"
          "Por favor, atualize os dados.",
       "Resíduos Ambientais", MB_ICONWARNING);
    }
}
```

? Código descomentado!

---

### ?? PASSO 3: Compilar (1 minuto)

1. **No Visual Studio:**
   ```
   Build ? Rebuild Solution
   
   OU
   
   Ctrl + Shift + B
   ```

2. **Aguardar...**
   ```
   Building CoreGestao...
   ========== Rebuild All: 1 succeeded, 0 failed ==========
   ```

? Compilado com sucesso!

---

### ?? PASSO 4: Testar (1 minuto)

1. **Executar:**
   ```
   Debug ? Start Without Debugging
 
   OU
   
   Ctrl + F5
   ```

2. **Login:**
   ```
   Usuário: admin
   Senha: admin123
   ```

3. **Verificar Menu:**
   ```
   Você deve ver:
   
   ??? COREGESTAO - MENU PRINCIPAL ???
   
   [Cadastro de Clientes]
[Cadastro de Funcionários]
   
   ??? RESÍDUOS AMBIENTAIS ???
   [?? Atualização Mensal de Resíduos]   ? DEVE APARECER!
   [?? Estatísticas de Resíduos]         ? DEVE APARECER!
   ```

4. **Testar Funcionalidade:**
   ```
   Clique em "?? Atualização Mensal de Resíduos"
   ?
   Preencha:
     - CNPJ: 12345678000199
     - Nome: Empresa Teste LTDA
     - Orgânicos: 100
     - Custo Coleta: 500
   ?
   Clique "Calcular Totais"
   ?
   Clique "Salvar Registro"
   ?
   ? "Registro salvo com sucesso!"
   ```

? Funcionando perfeitamente!

---

## ?? Configuração Opcional do Firebase

### Se quiser usar sincronização cloud:

#### 1. Criar Projeto Firebase:
```
https://console.firebase.google.com
?
Add Project
?
Nome: coregestao
?
Create
```

#### 2. Obter Credenciais:
```
?? Project Settings
?
General Tab
?
Copiar:
  • Web API Key
  • Project ID
```

#### 3. Habilitar Firestore:
```
Build ? Firestore Database
?
Create Database
?
Start in Test Mode (ou Production)
?
Select Location: us-central1
?
Enable
```

#### 4. Configurar no Sistema:
```
Abrir: config.ini
?
Editar [Cloud]:

FirebaseAPIKey=AIzaSyC_SUA_KEY_AQUI
FirebaseProjectID=coregestao-12345
```

? Cloud configurado!

---

## ?? Uso Diário

### Atualização Mensal (Todo mês):

```
1. Abrir CoreGestao
 ?
2. Login
   ?
3. Menu ? "?? Atualização Mensal de Resíduos"
   ?
4. Para cada cliente:
   • Selecionar Mês/Ano
   • Informar CNPJ
   • Preencher resíduos (kg)
   • Preencher custos (R$)
   • Calcular Totais
   • Salvar
   ?
5. Dados sincronizam automaticamente (se online)
```

### Ver Estatísticas:

```
Menu ? "?? Estatísticas de Resíduos"
?
Mostra:
  • Total de clientes
  • Total de resíduos (kg)
  • Custo total (R$)
  • Médias
  • Variação vs mês anterior (%)
```

---

## ?? Checklist Rápido

Marque conforme completar:

- [ ] ? Arquivos adicionados ao Visual Studio
- [ ] ? Código descomentado em main_gui.c
- [ ] ? Compilação bem-sucedida (sem erros)
- [ ] ? Menu mostra novos botões
- [ ] ? Teste de registro funcionou
- [ ] ? Dados salvos em data/residuos_mensais.dat
- [ ] ?? (Opcional) Firebase configurado
- [ ] ?? (Opcional) Sincronização testada

---

## ?? Problemas Comuns

### ? Erro: "Cannot open include file 'residuos_mensais.h'"

**Solução:**
```
1. Verificar se adicionou os 3 arquivos ao projeto
2. Solution Explorer ? CoreGestao ? ver se arquivos estão lá
3. Se não, repetir Passo 1
```

### ? Botões não aparecem no menu

**Solução:**
```
1. Verificar se descomentou as linhas em MenuWndProc
2. Recompilar (Ctrl + Shift + B)
3. Executar novamente (Ctrl + F5)
```

### ? "Unresolved external symbol"

**Solução:**
```
1. Verificar se adicionou residuos_mensais.c E residuos_mensais_gui.c
2. Não basta só o .h, precisa dos .c também
3. Rebuild Solution
```

### ? Cloud não sincroniza

**Solução:**
```
1. Verificar internet
2. Verificar config.ini ? EnableCloud=true
3. Verificar credenciais Firebase
4. Se offline, funciona localmente e sincroniza depois
```

---

## ?? Documentação Completa

Para detalhes:

- **Manual Completo:** `docs/MANUAL_RESIDUOS_MENSAIS.md`
- **Guia de Instalação:** `INSTALACAO_RESIDUOS.md`
- **Resumo Final:** `README_RESIDUOS_FINAL.md`
- **Configuração Cloud:** `docs/MANUAL_CLOUD.md`

---

## ?? Precisa de Ajuda?

### Consulte:

1. **Este guia** - Instalação básica
2. **INSTALACAO_RESIDUOS.md** - Instalação detalhada
3. **docs/MANUAL_RESIDUOS_MENSAIS.md** - Manual completo de uso
4. **README_RESIDUOS_FINAL.md** - Resumo e referências

### Contato:

- Documentação local completa
- Todos os manuais estão no projeto

---

## ? Pronto!

Após seguir estes 4 passos simples (5 minutos), você terá:

? Módulo de resíduos mensais funcionando  
? Registro de quantidades por tipo  
? Registro de custos estimados  
? Cálculos automáticos  
? Estatísticas mensais  
? Comparações entre meses  
? Exportação de relatórios  
? (Opcional) Sincronização cloud  

**Tempo total:** ~5 minutos  
**Dificuldade:** ?? Fácil  
**Status:** ? Pronto para uso

---

**Última atualização:** Novembro 2024  
**Versão:** 1.0.0  
**Compatível com:** CoreGestao 1.0.0+
