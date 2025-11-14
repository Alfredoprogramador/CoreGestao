# CoreGestao - Projeto de Testes

Este diretório contém um projeto simples de testes de integração/validação rápida.

Como executar (via Visual Studio):
- Adicione um novo projeto Console (C) chamado `CoreGestao.Tests` na solução.
- Inclua os arquivos existentes:
 - `tests/test_main.c`
 - `test_data.c`, `test_data.h`
 - `relatorios.c`, `relatorios.h`
 - `empresas.c`, `empresas.h`
 - `criptografia.c`, `criptografia.h`
- Defina `tests/test_main.c` como `Item Type: C/C++ Compiler`.
- Ajuste diretórios de include do projeto para a pasta raiz do repo.
- Ajuste a `Working Directory` para a raiz da solução (para gerar/ler pasta `data`).

Como executar (via MSBuild/CLI):
- Não há `.vcxproj` aqui. Você pode compilar com um comando único usando cl.exe:
 - cl /std:c11 tests\\test_main.c relatorios.c empresas.c criptografia.c /I. /Fe:CoreGestao.Tests.exe

Observações:
- O executável criará/atualizará a pasta `data` e exibirá MessageBox com o status dos testes.
- Testes usam o relógio do sistema para determinar o último semestre.
