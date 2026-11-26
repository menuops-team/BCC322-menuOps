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
    static void unit_Resource_constructor();
    static void unit_Resource_copyConstructor();
    static void unit_Resource_operatorAssignment();
    static void unit_Resource_destructor();
    static void unit_Resource_getId();
    static void unit_Resource_getName();
    static void unit_Resource_setId();
    static void unit_Resource_setName();
};

/** @brief Runs every unit test of the Resource class. */
void run_unit_test_Resource();

#endif
