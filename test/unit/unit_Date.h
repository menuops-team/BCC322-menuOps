#ifndef UNIT_DATE_H
#define UNIT_DATE_H

/**
 * @file unit_Date.h
 * @brief Declares the unit tests for Date.
 */

/**
 * @class UnitDateTests
 * @brief Testes unitários da classe Date.
 *
 * A classe é amiga de Date para que cada teste possa verificar diretamente
 * o efeito do método sob teste, sem depender de outros métodos da classe.
 */
class UnitDateTests {
public:
    /**
     * @brief Tests construction and validation of Date.
     */
    static void unit_Date_constructor();
    /**
     * @brief Tests copy construction of Date.
     */
    static void unit_Date_copyConstructor();
    /**
     * @brief Tests copy assignment for Date.
     */
    static void unit_Date_operatorAssignment();
    /**
     * @brief Tests destruction of Date.
     */
    static void unit_Date_destructor();
    /**
     * @brief Tests retrieval of Day from Date.
     */
    static void unit_Date_getDay();
    /**
     * @brief Tests retrieval of Month from Date.
     */
    static void unit_Date_getMonth();
    /**
     * @brief Tests retrieval of Year from Date.
     */
    static void unit_Date_getYear();
    /**
     * @brief Tests updating and validating Day on Date.
     */
    static void unit_Date_setDay();
    /**
     * @brief Tests updating and validating Month on Date.
     */
    static void unit_Date_setMonth();
    /**
     * @brief Tests updating and validating Year on Date.
     */
    static void unit_Date_setYear();
    /**
     * @brief Tests date validity rules.
     */
    static void unit_Date_isValid();
    /**
     * @brief Tests the operator less than behavior of Date.
     */
    static void unit_Date_operatorLessThan();
    /**
     * @brief Tests the operator equal behavior of Date.
     */
    static void unit_Date_operatorEqual();
    /**
     * @brief Tests the operator greater than behavior of Date.
     */
    static void unit_Date_operatorGreaterThan();
    /**
     * @brief Tests calendar-day arithmetic across month, year, and leap-day boundaries.
     */
    static void unit_Date_dayArithmetic();
};

/** @brief Executa todos os testes unitários da classe Date. */
void run_unit_test_Date();

#endif
