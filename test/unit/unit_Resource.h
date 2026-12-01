/**
 * @file unit_Resource.h
 * @brief Declares the unit tests of the Resource class.
 */

#ifndef UNIT_RESOURCE
#define UNIT_RESOURCE

/**
 * @class UnitResourceTests
 * @brief Groups the unit tests of Resource (friend of Resource).
 */
class UnitResourceTests {
public:
    /**
     * @brief Tests construction and validation of Resource.
     */
    static void unit_Resource_constructor();
    /**
     * @brief Tests copy construction of Resource.
     */
    static void unit_Resource_copyConstructor();
    /**
     * @brief Tests copy assignment for Resource.
     */
    static void unit_Resource_operatorAssignment();
    /**
     * @brief Tests destruction of Resource.
     */
    static void unit_Resource_destructor();
    /**
     * @brief Tests retrieval of Id from Resource.
     */
    static void unit_Resource_getId();
    /**
     * @brief Tests retrieval of Name from Resource.
     */
    static void unit_Resource_getName();
    /**
     * @brief Tests updating and validating Id on Resource.
     */
    static void unit_Resource_setId();
    /**
     * @brief Tests updating and validating Name on Resource.
     */
    static void unit_Resource_setName();
};

/** @brief Runs every unit test of the Resource class. */
void run_unit_test_Resource();

#endif
