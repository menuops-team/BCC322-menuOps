/**
 * @file main.cpp
 * @brief Runs the functional test suite for the inventory management workflow.
 */

#include "funcional_tests.h"

/**
 * @brief Executes all functional tests in sequence.
 * @return 0 when the suite completes successfully.
 */
int main() {
    testP1_cadastrarInsumo();
    testP2_cadastrarFornecedor();
    testP3_registrarEntradaDeCarga();
    testP4_abrirLotes();
    testP5_lotesPrioritarios();
    testA1_cadastrarInsumoDuplicado();
    testA2_cadastrarFornecedorCNPJInvalido();
    testA3_aceitarCargaComPesoDiferente();
    testA4_abrirLotesCargaNaoAceita();
    testA7_loteVencidoNaoAparece();
    return 0;
}