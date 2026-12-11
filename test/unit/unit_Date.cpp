/**
 * @file unit_Date.cpp
 * @brief Implements the unit tests for Date.
 */

#include "unit_Date.h"

#include <cassert>
#include <stdexcept>

#include "Date.h"
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/ResourceBody.h"
#include "bodies/SupplierBody.h"
#include "bodies/ShipmentBody.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"


void UnitDateTests::unit_Date_constructor() {
    const Date date(25, 11, 2026);
    assert(date.pImpl_->day == 25);
    assert(date.pImpl_->month == 11);
    assert(date.pImpl_->year == 2026);
}

void UnitDateTests::unit_Date_copyConstructor() {
    const Date original(25, 11, 2026);
    const Date copied(original);
    assert(copied.pImpl_->day == 25);
    assert(copied.pImpl_->month == 11);
    assert(copied.pImpl_->year == 2026);
}

void UnitDateTests::unit_Date_operatorAssignment() {
    Date assigned(1, 1, 2000);
    const Date source(25, 11, 2026);

    Date& result = (assigned = source);
    assert(&result == &assigned);
    assert(assigned.pImpl_->day == 25);
    assert(assigned.pImpl_->month == 11);
    assert(assigned.pImpl_->year == 2026);
}

void UnitDateTests::unit_Date_destructor() {
    {
        const Date date(25, 11, 2026);
        (void)date;
    }
}

void UnitDateTests::unit_Date_getDay() {
    const Date date(25, 11, 2026);
    assert(date.getDay() == 25);
}

void UnitDateTests::unit_Date_getMonth() {
    const Date date(25, 11, 2026);
    assert(date.getMonth() == 11);
}

void UnitDateTests::unit_Date_getYear() {
    const Date date(25, 11, 2026);
    assert(date.getYear() == 2026);
}

void UnitDateTests::unit_Date_setDay() {
    Date date(1, 11, 2026);
    date.setDay(25);
    assert(date.pImpl_->day == 25);
}

void UnitDateTests::unit_Date_setMonth() {
    Date date(25, 1, 2026);
    date.setMonth(11);
    assert(date.pImpl_->month == 11);
}

void UnitDateTests::unit_Date_setYear() {
    Date date(25, 11, 2000);
    date.setYear(2026);
    assert(date.pImpl_->year == 2026);
}

void UnitDateTests::unit_Date_isValid() {
    assert(Date(1, 1, 2026).isValid());
    assert(Date(29, 2, 2024).isValid());
    assert(Date(29, 2, 2000).isValid());
    assert(!Date(29, 2, 2023).isValid());
    assert(!Date(29, 2, 1900).isValid());
    assert(!Date(31, 4, 2026).isValid());
    assert(!Date(0, 1, 2026).isValid());
    assert(!Date(1, 0, 2026).isValid());
    assert(!Date(1, 13, 2026).isValid());
    assert(!Date(1, 1, 0).isValid());
}

void UnitDateTests::unit_Date_operatorLessThan() {
    const Date earlierYear(31, 12, 2025);
    const Date earlierMonth(30, 10, 2026);
    const Date earlierDay(24, 11, 2026);
    const Date later(25, 11, 2026);
    assert(earlierYear < later);
    assert(earlierMonth < later);
    assert(earlierDay < later);
    assert(!(later < later));
}

void UnitDateTests::unit_Date_operatorEqual() {
    const Date date(25, 11, 2026);
    const Date sameDate(25, 11, 2026);
    const Date differentDate(26, 11, 2026);
    assert(date == sameDate);
    assert(!(date == differentDate));
}

void UnitDateTests::unit_Date_operatorGreaterThan() {
    const Date laterDay(26, 11, 2026);
    const Date laterMonth(1, 12, 2026);
    const Date laterYear(1, 1, 2027);
    const Date earlier(25, 11, 2026);
    assert(laterDay > earlier);
    assert(laterMonth > earlier);
    assert(laterYear > earlier);
    assert(!(earlier > earlier));
}

void UnitDateTests::unit_Date_dayArithmetic() {
    const Date januaryEnd(31, 1, 2026);
    const Date leapDay(29, 2, 2024);
    assert(januaryEnd.addDays(1) == Date(1, 2, 2026));
    assert(Date(31, 12, 2026).addDays(1) == Date(1, 1, 2027));
    assert(Date(28, 2, 2024).addDays(1) == leapDay);
    assert(Date(1, 3, 2024).addDays(-1) == leapDay);

    assert(januaryEnd.daysBetween(Date(2, 2, 2026)) == 2);
    assert(Date(2, 2, 2026).daysBetween(januaryEnd) == -2);
    assert(leapDay.daysBetween(Date(1, 3, 2024)) == 1);

    bool invalidAddRejected = false;
    try {
        Date(31, 2, 2026).addDays(1);
    } catch (const std::invalid_argument&) {
        invalidAddRejected = true;
    }
    assert(invalidAddRejected);

    bool invalidDifferenceRejected = false;
    try {
        januaryEnd.daysBetween(Date(31, 2, 2026));
    } catch (const std::invalid_argument&) {
        invalidDifferenceRejected = true;
    }
    assert(invalidDifferenceRejected);
}

void run_unit_test_Date() {
    UnitDateTests::unit_Date_constructor();
    UnitDateTests::unit_Date_copyConstructor();
    UnitDateTests::unit_Date_operatorAssignment();
    UnitDateTests::unit_Date_destructor();
    UnitDateTests::unit_Date_getDay();
    UnitDateTests::unit_Date_getMonth();
    UnitDateTests::unit_Date_getYear();
    UnitDateTests::unit_Date_setDay();
    UnitDateTests::unit_Date_setMonth();
    UnitDateTests::unit_Date_setYear();
    UnitDateTests::unit_Date_isValid();
    UnitDateTests::unit_Date_operatorLessThan();
    UnitDateTests::unit_Date_operatorEqual();
    UnitDateTests::unit_Date_operatorGreaterThan();
    UnitDateTests::unit_Date_dayArithmetic();
}
