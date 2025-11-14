#include <windows.h>
#include <stdio.h>
#include "../test_data.h"
#include "../relatorios.h"

int main(void)
{
    // Gera dados de teste consistentes
    GerarArquivosTeste();

    // Executa a suíte de testes (inclui validações de Regra4 e5)
    RodarTestesUnitarios();

    printf("\nExecução de testes finalizada.\n");
    return 0;
}
