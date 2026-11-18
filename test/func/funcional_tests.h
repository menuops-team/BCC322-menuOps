/**
 * @file funcional_tests.h
 * @brief Declares the functional tests for the inventory and logistics domain.
 */

#ifndef FUNCIONAL_TESTS_H
#define FUNCIONAL_TESTS_H

/**
 * @brief Validates the registration of a resource and its shelf life configuration.
 */
void testP1_cadastrarInsumo();

/**
 * @brief Validates supplier registration in the system.
 */
void testP2_cadastrarFornecedor();

/**
 * @brief Validates the creation of a shipment associated with a supplier.
 */
void testP3_registrarEntradaDeCarga();

/**
 * @brief Validates opening inventory batches from an accepted shipment.
 */
void testP4_abrirLotes();

/**
 * @brief Validates the priority order of batches for consumption.
 */
void testP5_lotesPrioritarios();

/**
 * @brief Ensures duplicate resource registration is rejected.
 */
void testA1_cadastrarInsumoDuplicado();

/**
 * @brief Ensures a supplier with invalid CNPJ data is rejected.
 */
void testA2_cadastrarFornecedorCNPJInvalido();

/**
 * @brief Ensures shipment acceptance fails when measured quantities differ.
 */
void testA3_aceitarCargaComPesoDiferente();

/**
 * @brief Ensures batches cannot be opened for non-accepted shipments.
 */
void testA4_abrirLotesCargaNaoAceita();

/**
 * @brief Ensures expired batches do not appear in the priority list.
 */
void testA7_loteVencidoNaoAparece();

#endif