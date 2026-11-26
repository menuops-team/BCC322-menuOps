#ifndef UNIT_DATE_H
#define UNIT_DATE_H

/**
 * @brief Testes unitários da classe Date.
 *
 * A classe é amiga de Date para que cada teste possa verificar diretamente
 * o efeito do método sob teste, sem depender de outros métodos da classe.
 */
class UnitDateTests {
public:
    static void unit_Date_constructor();
    static void unit_Date_copyConstructor();
    static void unit_Date_operatorAssignment();
    static void unit_Date_destructor();
    static void unit_Date_getDay();
    static void unit_Date_getMonth();
    static void unit_Date_getYear();
    static void unit_Date_setDay();
    static void unit_Date_setMonth();
    static void unit_Date_setYear();
    static void unit_Date_isValid();
    static void unit_Date_operatorLessThan();
    static void unit_Date_operatorEqual();
    static void unit_Date_operatorGreaterThan();
};

/** @brief Executa todos os testes unitários da classe Date. */
void run_unit_test_Date();

#endif
