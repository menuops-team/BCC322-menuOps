/**
 * @file DateBody.h
 * @brief Declares the private state for Date.
 */

#ifndef DATEBODY_H
#define DATEBODY_H

#include "HandleBody.h"

/** @brief Private calendar components shared by Date handles. */
struct DateBody : public Body {
    int day; ///< Day of the month.
    int month; ///< Month of the year.
    int year; ///< Calendar year.

    /** @brief Copies all calendar components from another date body. */
    void copyFrom(const DateBody& other) {
        day = other.day;
        month = other.month;
        year = other.year;
    }
};

#endif
