/**
 * @file Date.h
 * @brief Declares the Date type used throughout the inventory domain.
 */

#ifndef DATE_H
#define DATE_H

#include <cstdint>

#include "HandleBody.h"
struct DateBody;

/**
 * @class Date
 * @brief Represents a civil date and provides comparison and validation operations.
 */
class Date : public Handle<DateBody> {
    friend class UnitHandleBodyTests;
    friend class UnitDateTests;

private:

public:
    Date() = delete;

    /**
     * @brief Constructs a date.
     * @param day Day of the month.
     * @param month Month of the year.
     * @param year Year number.
     */
    Date(int day, int month, int year);

    /**
     * @brief Copy constructor.
     * @param other Date to copy from.
     */
    Date(const Date& other);

    /**
     * @brief Copies the content of another date.
     * @param other Date to assign.
     * @return Reference to this date.
     */
    Date& operator=(const Date& other);

    /**
     * @brief Destroys the date object.
     */
    virtual ~Date();

    /**
     * @brief Returns the day component.
     * @return Day of month.
     */
    int getDay() const;

    /**
     * @brief Returns the month component.
     * @return Month of year.
     */
    int getMonth() const;

    /**
     * @brief Returns the year component.
     * @return Year number.
     */
    int getYear() const;

    /**
     * @brief Sets the day component.
     * @param day New day value.
     */
    void setDay(int day);

    /**
     * @brief Sets the month component.
     * @param month New month value.
     */
    void setMonth(int month);

    /**
     * @brief Sets the year component.
     * @param year New year value.
     */
    void setYear(int year);

    /**
     * @brief Verifies whether the current date is valid.
     * @return true if the date is valid, false otherwise.
     */
    bool isValid() const;

    /** Shifts by calendar days, with negative values moving backward. */
    Date addDays(int days) const;

    /** Returns the signed number of calendar days from this date to another. */
    std::int64_t daysBetween(const Date& other) const;

    /**
     * @brief Compares this date with another date.
     * @param other Date to compare against.
     * @return true if this date is earlier than the other date.
     */
    bool operator<(const Date& other) const;

    /**
     * @brief Checks if this date is equal to another date.
     * @param other Date to compare against.
     * @return true if both dates are equal.
     */
    bool operator==(const Date& other) const;

    /**
     * @brief Compares this date with another date.
     * @param other Date to compare against.
     * @return true if this date is later than the other date.
     */
    bool operator>(const Date& other) const;

};

#endif
