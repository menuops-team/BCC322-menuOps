#ifndef UNIT_HANDLEBODY_H
#define UNIT_HANDLEBODY_H

/**
 * @file unit_HandleBody.h
 * @brief Declares tests for the Handle/Body ownership pattern.
 */

/**
 * @class UnitHandleBodyTests
 * @brief Groups tests for handle/body lifetime and copy behavior.
 */
class UnitHandleBodyTests {
public:
    /** @brief Tests handle assignment, reference counts, and polymorphic use. */
    static void unit_Handle_systemMain();
    /** @brief Verifies handle and body destruction after scope exit. */
    static void unit_Handle_lifeCycle();
    /** @brief Tests copy-on-write behavior in domain classes. */
    static void unit_Handle_domainClasses();
    /** @brief Tests deep-copy behavior in Inventory. */
    static void unit_Handle_deepCopy();
};

/** @brief Runs every handle/body unit test. */
void run_unit_test_HandleBody();

#endif
