# CoreGestao.Tests (Google Test)

Siga os passos para criar um projeto de testes mínimo usando Google Test e integrar ao Test Explorer.

1) Criar projeto de testes Google Test
- File > New > Project > "Google Test" (C++)
- Nome: CoreGestao.Tests
- Plataforma: x64, Configuração: Debug

2) Adicionar arquivos do CoreGestao ao projeto de testes
- Add > Existing Item:
 - criptografia.c, criptografia.h
 - empresas.c, empresas.h
 - relatorios.c, relatorios.h
 - test_data.c, test_data.h
 - (não adicione arquivos *_gui.c nem main_gui.c)

3) Compilar arquivos .c como C
- Para cada .c adicionado: Right-click > Properties
 - Configuration Properties > C/C++ > Advanced > Compile As: Compile as C Code (/TC)

4) Diretórios de include
- Project > Properties > C/C++ > General > Additional Include Directories:
 - $(SolutionDir)CoreGestao\ (ajuste conforme sua solução)
 - ou simplesmente a raiz do repo se a solução estiver na raiz

5) Definições de pré-processador
- Project > Properties > C/C++ > Preprocessor > Preprocessor Definitions:
 - Adicione: UNIT_TESTING
 - Isso suprime MessageBoxA nos testes (via macro em test_data.c)

6) Padrão de linguagem
- Project > Properties > C/C++ > Language > C++ Language Standard: ISO C++14 (/std:c++14)

7) Símbolos de depuração
- C/C++ > General > Debug Information Format: Program Database (/Zi)
- Linker > Debugging > Generate Debug Info: Yes (/DEBUG)

8) Working Directory (arquivos em .\data)
- Project > Properties > Debugging > Working Directory:
 - Aponte para a raiz do repo: D:\HOME\VISUAL STUDIO DP\CoreGestao\

9) Copiar arquivo de testes
- Adicione `tests\gtest\relatorios_tests.cpp` ao projeto de testes.

10) Test Explorer
- Build o projeto CoreGestao.Tests (Debug/x64)
- Abra Test > Test Explorer > Run All Tests

Resolução de problemas
- LNK2019 em funções de C: verifique se os .c estão /TC e fazem parte do projeto
- Includes não encontrados: ajuste Additional Include Directories
- MessageBox abrindo: confirme que UNIT_TESTING está definido no projeto de testes
- Dados não encontrados: confirme Working Directory para raiz do repo
