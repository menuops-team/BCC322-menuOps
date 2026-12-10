/**
 * @file main.cpp
 * @brief Entry point of the unit test suite.
 */

#include "unit_Date.h"
#include "unit_BurgerStore.h"
#include "unit_Batch.h"
#include "unit_Inventory.h"
#include "unit_Resource.h"
#include "unit_Shipment.h"
#include "unit_ShelfLifeTable.h"
#include "unit_Supplier.h"
#include "unit_ResourceBatchService.h"
#include "unit_ResourceBatchQueryService.h"
#include "unit_HandleBody.h"

/**
 * @brief Runs the unit test suite.
 * @return 0 when the suite finishes successfully.
 */
int main() {
    run_unit_test_Date();
    run_unit_test_BurgerStore();
    run_unit_test_Batch();
    run_unit_test_Inventory();
    run_unit_test_Resource();
    run_unit_test_Shipment();
    run_unit_test_ShelfLifeTable();
    run_unit_test_Supplier();
    run_unit_test_ResourceBatchService();
    run_unit_test_ResourceBatchQueryService();
    run_unit_test_HandleBody();
    return 0;
}
