# ?? Documentação Completa - CoreGestao

## ?? Índice de Documentos

Toda a documentação do sistema CoreGestao está organizada nos seguintes arquivos:

### ?? Manuais Principais

1. **[README.md](../README.md)**
   - Visão geral do projeto
   - Instalação rápida
   - Links para outros manuais

2. **[MANUAL_INSTALACAO.md](MANUAL_INSTALACAO.md)**
   - Requisitos do sistema
   - Instalação para usuário final
   - Instalação para desenvolvimento
   - Primeira execução
   - Desinstalação

3. **[MANUAL_USUARIO.md](MANUAL_USUARIO.md)**
   - Como usar o sistema
   - Tela de login
   - Cadastros (clientes e funcionários)
   - Relatórios
   - Perguntas frequentes

4. **[MANUAL_DESENVOLVEDOR.md](MANUAL_DESENVOLVEDOR.md)**
   - Configuração do ambiente
   - Como compilar
   - Como depurar
   - Estrutura do código
   - Boas práticas

5. **[MANUAL_TESTES.md](MANUAL_TESTES.md)**
   - Testes automatizados
   - Testes manuais
   - Planos de teste
   - Relatórios de teste
   - Checklist completo

6. **[CONFIGURACAO.md](CONFIGURACAO.md)**
   - Arquivo config.ini
   - Todas as configurações explicadas
   - Cenários de uso
   - Solução de problemas

### ?? Arquivos de Configuração

7. **[config.ini](../config.ini)**
   - Arquivo de configuração do sistema
   - Comentários detalhados
   - Valores padrão

### ??? Scripts

8. **[install.bat](../install.bat)**
   - Script de instalação automatizada (Windows)

9. **[build_release.bat](../build_release.bat)**
   - Script de compilação Release

---

## ?? Início Rápido

### Para Usuários

1. Leia: [MANUAL_INSTALACAO.md](MANUAL_INSTALACAO.md) ? Seção 2 (Instalação)
2. Execute: `install.bat` como Administrador
3. Login: `admin` / `admin123`
4. Consulte: [MANUAL_USUARIO.md](MANUAL_USUARIO.md) para usar o sistema

### Para Desenvolvedores

1. Leia: [MANUAL_DESENVOLVEDOR.md](MANUAL_DESENVOLVEDOR.md) ? Seção 1 e 2
2. Instale Visual Studio 2019/2022 com C++ workload
3. Abra `CoreGestao.sln`
4. Compile: `Ctrl + Shift + B`
5. Execute: `Ctrl + F5`

### Para Testadores

1. Leia: [MANUAL_TESTES.md](MANUAL_TESTES.md)
2. Gere dados de teste (descomente `GerarArquivosTeste()` em `main_gui.c`)
3. Execute testes unitários (descomente `RodarTestesUnitarios()`)
4. Siga planos de teste manual

---

## ?? Estrutura dos Documentos

```
docs/
??? README_DOCS.md              (Este arquivo)
??? MANUAL_INSTALACAO.md        (Instalação completa)
??? MANUAL_USUARIO.md           (Como usar)
??? MANUAL_DESENVOLVEDOR.md     (Desenvolvimento)
??? MANUAL_TESTES.md            (Testes)
??? CONFIGURACAO.md             (Configurações)
```

---

## ?? Guia por Perfil

### ?? Usuário Final

**O que ler:**
1. ? MANUAL_INSTALACAO.md (Seções 2, 3, 4)
2. ? MANUAL_USUARIO.md (Completo)
3. ?? CONFIGURACAO.md (Apenas se precisar personalizar)

**Pular:**
- ? MANUAL_DESENVOLVEDOR.md
- ? MANUAL_TESTES.md (seções técnicas)

### ?? Desenvolvedor

**O que ler:**
1. ? MANUAL_DESENVOLVEDOR.md (Completo)
2. ? MANUAL_TESTES.md (Completo)
3. ? CONFIGURACAO.md (Completo)
4. ?? MANUAL_INSTALACAO.md (Seção 3 - Desenvolvimento)

**Opcional:**
- MANUAL_USUARIO.md (para entender fluxo)

### ?? Testador/QA

**O que ler:**
1. ? MANUAL_TESTES.md (Completo)
2. ? MANUAL_USUARIO.md (Para entender funcionalidades)
3. ?? MANUAL_INSTALACAO.md (Preparar ambiente)
4. ?? CONFIGURACAO.md (Configurar para testes)

### ?? Gerente/Líder de Projeto

**O que ler:**
1. ? README.md (Visão geral)
2. ?? Resumos executivos de cada manual
3. ?? MANUAL_TESTES.md (Seção 5 - Relatórios)

---

## ?? Como Encontrar Informação

### Por Tópico

| Tópico | Documento | Seção |
|--------|-----------|-------|
| **Como instalar** | MANUAL_INSTALACAO.md | 2, 3 |
| **Como fazer login** | MANUAL_USUARIO.md | 3 |
| **Como cadastrar cliente** | MANUAL_USUARIO.md | 5 |
| **Como cadastrar funcionário** | MANUAL_USUARIO.md | 6 |
| **Como gerar relatório** | MANUAL_USUARIO.md | 7 |
| **Como compilar** | MANUAL_DESENVOLVEDOR.md | 3 |
| **Como depurar** | MANUAL_DESENVOLVEDOR.md | 4 |
| **Como testar** | MANUAL_TESTES.md | 2, 3 |
| **Como configurar** | CONFIGURACAO.md | 3 |
| **Solução de problemas** | Todos (última seção) | 6-8 |

### Por Problema

| Problema | Onde Buscar |
|----------|-------------|
| Programa não inicia | MANUAL_INSTALACAO.md ? Seção 6 |
| Erro de compilação | MANUAL_DESENVOLVEDOR.md ? Seção 8 |
| Login não funciona | MANUAL_USUARIO.md ? FAQ ? Seção 9.1 |
| Configuração não aplicada | CONFIGURACAO.md ? Seção 5 |
| Teste falhou | MANUAL_TESTES.md ? Seção 5 |

---

## ?? Convenções Usadas

### Símbolos

| Símbolo | Significado |
|---------|-------------|
| ? | Obrigatório/Recomendado |
| ?? | Atenção/Cuidado |
| ? | Não fazer/Evitar |
| ?? | Dica útil |
| ?? | Relacionado à segurança |
| ?? | Observação importante |

### Formatação

- `Código ou comando` - Formatação de código
- **Negrito** - Ação importante ou destaque
- *Itálico* - Termo técnico ou referência
- `> Citação` - Trecho de código ou output

### Blocos de Código

```
# Comentário
comando exemplo
```

---

## ?? Atualizações

### Histórico de Versões

| Versão | Data | Mudanças |
|--------|------|----------|
| 1.0.0 | Out/2025 | Documentação inicial completa |

### Como Atualizar Documentação

1. **Editar arquivo .md relevante**
2. **Atualizar número de versão** no rodapé
3. **Atualizar data** no rodapé
4. **Adicionar entrada** no histórico de versões
5. **Commitar** com mensagem: `docs: Atualiza [nome do manual]`

---

## ?? Suporte

### Dúvidas sobre Documentação

- Verifique índice acima
- Use `Ctrl + F` para buscar palavra-chave no documento
- Consulte FAQ em MANUAL_USUARIO.md (Seção 9)

### Reportar Erros na Documentação

- Abra issue no repositório
- Título: `[DOCS] Descrição do erro`
- Indique: Documento, seção, problema

### Contribuir com Documentação

1. Fork do repositório
2. Editar arquivo .md
3. Enviar Pull Request
4. Descrever mudanças claramente

---

## ?? Recursos Adicionais

### Relacionados ao CoreGestao

- Código-fonte: `../src/`
- Configurações: `../config.ini`
- Testes: `../src/test_data.c`

### Recursos Externos

- **Windows API:** https://docs.microsoft.com/windows/win32/api/
- **C/C++:** https://docs.microsoft.com/cpp/
- **Visual Studio:** https://docs.microsoft.com/visualstudio/
- **Git:** https://git-scm.com/doc

---

## ? Checklist de Leitura

Use este checklist para acompanhar sua leitura:

### Usuário Final
- [ ] MANUAL_INSTALACAO.md (Seção 2-4)
- [ ] MANUAL_USUARIO.md (Completo)
- [ ] FAQ (MANUAL_USUARIO.md - Seção 9)

### Desenvolvedor
- [ ] MANUAL_DESENVOLVEDOR.md (Seção 1-2)
- [ ] MANUAL_DESENVOLVEDOR.md (Seção 3-4)
- [ ] MANUAL_DESENVOLVEDOR.md (Seção 5-7)
- [ ] MANUAL_TESTES.md (Seção 2)
- [ ] CONFIGURACAO.md (Seção 3)

### Testador
- [ ] MANUAL_TESTES.md (Seção 1-3)
- [ ] MANUAL_TESTES.md (Seção 4-6)
- [ ] MANUAL_USUARIO.md (Visão geral)
- [ ] MANUAL_TESTES.md (Seção 7 - Checklist)

---

## ?? Melhores Práticas

### Ao Ler a Documentação

1. **Comece pelo README.md** para visão geral
2. **Identifique seu perfil** (Usuário/Dev/QA)
3. **Siga o guia** específico para seu perfil
4. **Use o índice** para navegar rapidamente
5. **Marque páginas importantes** (favoritos do browser)

### Ao Usar a Documentação

1. **Busque palavras-chave** com Ctrl+F
2. **Leia os avisos** (??) cuidadosamente
3. **Siga exemplos** fornecidos
4. **Teste em ambiente seguro** antes de produção
5. **Consulte FAQ** antes de pedir ajuda

---

## ?? Contato

**Documentação mantida por:** [Seu Nome/Equipe]  
**E-mail:** documentacao@coregestao.com (se aplicável)  
**Última revisão:** Outubro 2025

---

**Versão dos Docs:** 1.0.0  
**Compatível com CoreGestao:** 1.0.0  
**Formato:** Markdown (GitHub Flavored)
