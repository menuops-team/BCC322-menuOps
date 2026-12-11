/**
 * @file Date.cpp
 * @brief Implements date validation and comparison operations.
 */

#include "Date.h"

#include <limits>
#include <stdexcept>
#include "bodies/DateBody.h"
#include "bodies/CopyOnWrite.h"

namespace {

std::int64_t daysFromCivil(std::int64_t y, int m, int d) {
    y -= m <= 2;
    const std::int64_t era = (y >= 0 ? y : y - 399) / 400;
    const std::int64_t yoe = y - era * 400;
    const std::int64_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const std::int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

/**
 * @brief Converts a day count from the Unix epoch to a Gregorian date.
 * @param z Number of days from 1970-01-01.
 * @return Date represented by the day count.
 */
Date civilFromDays(std::int64_t z) {
    z += 719468;
    const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const std::int64_t doe = z - era * 146097;
    const std::int64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    std::int64_t y = yoe + era * 400;
    const std::int64_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const std::int64_t mp = (5 * doy + 2) / 153;
    const int d = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
    const int m = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
    y += (m <= 2);
    if (y < 1 || y > std::numeric_limits<int>::max()) {
        throw std::out_of_range("Date is outside the supported calendar.");
    }
    return Date(d, m, static_cast<int>(y));
}

} // namespace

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

Date Date::addDays(int days) const {
    if (!isValid()) throw std::invalid_argument("Invalid date.");
    return civilFromDays(daysFromCivil(getYear(), getMonth(), getDay()) + days);
}

std::int64_t Date::daysBetween(const Date& other) const {
    if (!isValid() || !other.isValid()) throw std::invalid_argument("Invalid date.");
    return daysFromCivil(other.getYear(), other.getMonth(), other.getDay()) -
           daysFromCivil(getYear(), getMonth(), getDay());
}
