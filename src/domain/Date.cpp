/**
 * @file Date.cpp
 * @brief Implements date validation and comparison operations.
 */

#include "../include/Date.h"
#include "bodies/DateBody.h"
#include "bodies/CopyOnWrite.h"
using namespace std;

/**
 * @brief Constructs Date and initializes the object.
 */
Date::Date(int day, int month, int year) {
    pImpl_->day = day;
    pImpl_->month = month;
    pImpl_->year = year;
}

/**
 * @brief Constructs Date and copies the existing state into the new object.
 */
Date::Date(const Date& other) : Handle<DateBody>(other) {}

/**
 * @copydoc Date::operator=
 */
Date& Date::operator=(const Date& other) {
    Handle<DateBody>::operator=(other);
    return *this;
}

/**
 * @copydoc Date::~Date
 */
Date::~Date() = default;

/**
 * @copydoc Date::getDay
 */
int Date::getDay() const {
    return pImpl_->day;
}

/**
 * @copydoc Date::getMonth
 */
int Date::getMonth() const {
    return pImpl_->month;
}

/**
 * @copydoc Date::getYear
 */
int Date::getYear() const {
    return pImpl_->year;
}

/**
 * @copydoc Date::setDay
 */
void Date::setDay(int day) {
    makeUnique(pImpl_);
    pImpl_->day = day;
}

/**
 * @copydoc Date::setMonth
 */
void Date::setMonth(int month) {
    makeUnique(pImpl_);
    pImpl_->month = month;
}

/**
 * @copydoc Date::setYear
 */
void Date::setYear(int year) {
    makeUnique(pImpl_);
    pImpl_->year = year;
}

/**
 * @copydoc Date::isValid
 */
bool Date::isValid() const {
    if (pImpl_->year < 1 || pImpl_->month < 1 || pImpl_->month > 12 || pImpl_->day < 1) {
        return false;
    }

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (pImpl_->month == 2 && ((pImpl_->year % 4 == 0 && pImpl_->year % 100 != 0) || (pImpl_->year % 400 == 0))) {
        daysInMonth[1] = 29; // Leap year
    }

    return pImpl_->day <= daysInMonth[pImpl_->month - 1];
}

/**
 * @copydoc Date::operator<
 */
bool Date::operator<(const Date& other) const {
    if (pImpl_->year != other.pImpl_->year) return pImpl_->year < other.pImpl_->year;
    if (pImpl_->month != other.pImpl_->month) return pImpl_->month < other.pImpl_->month;
    return pImpl_->day < other.pImpl_->day;
}

/**
 * @copydoc Date::operator==
 */
bool Date::operator==(const Date& other) const {
    return pImpl_->day == other.pImpl_->day && pImpl_->month == other.pImpl_->month && pImpl_->year == other.pImpl_->year;
}

/**
 * @copydoc Date::operator>
 */
bool Date::operator>(const Date& other) const {
    return !(*this < other) && !(*this == other);
}
