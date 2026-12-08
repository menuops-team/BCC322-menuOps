/**
 * @file Date.cpp
 * @brief Implements date validation and comparison operations.
 */

#include "../include/Date.h"
#include "bodies/DateBody.h"
using namespace std;

Date::Date(int day, int month, int year) : pImpl_(new DateBody) {
    pImpl_->day = day;
    pImpl_->month = month;
    pImpl_->year = year;
}

Date::Date(const Date& other) : pImpl_(other.pImpl_) {}

Date& Date::operator=(const Date& other) {
    pImpl_ = other.pImpl_;
    return *this;
}

Date::~Date() = default;

int Date::getDay() const {
    return pImpl_->day;
}

int Date::getMonth() const {
    return pImpl_->month;
}

int Date::getYear() const {
    return pImpl_->year;
}

void Date::setDay(int day) {
    pImpl_->day = day;
}

void Date::setMonth(int month) {
    pImpl_->month = month;
}

void Date::setYear(int year) {
    pImpl_->year = year;
}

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

bool Date::operator<(const Date& other) const {
    if (pImpl_->year != other.pImpl_->year) return pImpl_->year < other.pImpl_->year;
    if (pImpl_->month != other.pImpl_->month) return pImpl_->month < other.pImpl_->month;
    return pImpl_->day < other.pImpl_->day;
}

bool Date::operator==(const Date& other) const {
    return pImpl_->day == other.pImpl_->day && pImpl_->month == other.pImpl_->month && pImpl_->year == other.pImpl_->year;
}

bool Date::operator>(const Date& other) const {
    return !(*this < other) && !(*this == other);
}
