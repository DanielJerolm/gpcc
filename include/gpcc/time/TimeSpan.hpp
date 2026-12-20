/*
    General Purpose Class Collection (GPCC)

    This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
    If a copy of the MPL was not distributed with this file,
    You can obtain one at https://mozilla.org/MPL/2.0/.

    Copyright (C) 2011, 2025 Daniel Jerolm
*/

#ifndef TIMESPAN_HPP_201701192108
#define TIMESPAN_HPP_201701192108

#include <string>
#include <cstdint>

namespace gpcc {
namespace time {

/**
 * \ingroup GPCC_TIME
 * \brief Class specifying a time span.
 *
 * Class @ref TimeSpan describes a time span with nanosecond resolution. The time span value can be positive (time span
 * ahead from _past to future_) or negative (time span back from _future to past_).
 *
 * Internally a signed 64bit integer is used allowing to describe time spans from approx. -292.471 years up to approx.
 * +292.471 years.
 *
 * Instances of class @ref TimeSpan can be created using one of the class' static factory methods:
 * - `ns(int64_t const ns)`
 * - `us(int64_t const us)`
 * - `ms(int64_t const ms)`
 * - `sec(int64_t const sec)`
 * - `min(int32_t const min)`
 * - `hr(int32_t const hr)`
 * - `days(int32_t const days)`
 * - `MinRepresentableValue(void)`
 * - `MaxRepresentableValue(void)`
 *
 * The value of an instance of class @ref TimeSpan can be retrieved using one of the following getter methods:
 * - `int64_t ns(void) const;`
 * - `int64_t us(void) const;`
 * - `int64_t ms(void) const;`
 * - `int64_t sec(void) const;`
 * - `int32_t min(void) const;`
 * - `int32_t hr(void) const;`
 * - `int32_t days(void) const;`
 *
 * Example:
 * ~~~{.cpp}
 * TimeSpan ts = TimeSpan::hr(3) + TimeSpan::min(30);
 * assert(ts.sec() == 12600);
 * ~~~
 *
 * - - -
 *
 * __Thread safety:__\n
 * Not thread safe, but non-modifying concurrent access is safe.
 */
class TimeSpan final
{
    friend class TimePoint;

  public:
    /// Precision for converting time-spans to strings.
    enum class Precison
    {
      ns,
      us,
      ms,
      sec
    };

    TimeSpan(void) noexcept;
    TimeSpan(TimeSpan const &) noexcept = default;
    TimeSpan(TimeSpan &&) noexcept = default;
    ~TimeSpan(void) = default;

    TimeSpan& operator=(TimeSpan const &) noexcept = default;
    TimeSpan& operator=(TimeSpan &&) noexcept = default;

    static TimeSpan ns(int64_t const ns) noexcept;
    static TimeSpan us(int64_t const us);
    static TimeSpan ms(int64_t const ms);
    static TimeSpan sec(int64_t const sec);
    static TimeSpan min(int32_t const min);
    static TimeSpan hr(int32_t const hr);
    static TimeSpan days(int32_t const days);
    static TimeSpan MinRepresentableValue(void) noexcept;
    static TimeSpan MaxRepresentableValue(void) noexcept;

    TimeSpan  operator+(TimeSpan const & rhv) const;
    TimeSpan  operator-(TimeSpan const & rhv) const;
    TimeSpan& operator+=(TimeSpan const & rhv);
    TimeSpan& operator-=(TimeSpan const & rhv);

    bool operator <  (TimeSpan const & rhv) const noexcept;
    bool operator <= (TimeSpan const & rhv) const noexcept;
    bool operator >  (TimeSpan const & rhv) const noexcept;
    bool operator >= (TimeSpan const & rhv) const noexcept;
    bool operator == (TimeSpan const & rhv) const noexcept;
    bool operator != (TimeSpan const & rhv) const noexcept;

    TimeSpan Abs(void) const;

    int64_t ns(void) const noexcept;
    int64_t us(void) const noexcept;
    int64_t ms(void) const noexcept;
    int64_t sec(void) const noexcept;
    int32_t min(void) const noexcept;
    int32_t hr(void) const noexcept;
    int32_t days(void) const noexcept;

    std::string ToString(void) const;
    std::string ToString(Precison const prec) const;

  private:
    /// The encapsulated time value.
    int64_t value_;

    explicit TimeSpan(int64_t const value) noexcept;
};

/**
 * \brief Compares this @ref TimeSpan against another one for less-than.
 *
 * - - -
 *
 * __Thread safety:__\n
 * The state of the object is not modified. Concurrent accesses are safe.
 *
 * __Exception safety:__\n
 * No-throw guarantee.
 *
 * __Thread cancellation safety:__\n
 * No cancellation point included.
 *
 * - - -
 *
 * \param rhv
 * The right-hand operand.
 *
 * \retval true   This @ref TimeSpan is less than @p rhv.
 * \retval false  This @ref TimeSpan and @p rhv are equal or this is larger than @p rhv.
 */
inline bool TimeSpan::operator < (TimeSpan const & rhv) const noexcept
{
  return (value_ < rhv.value_);
}

/**
 * \brief Compares this @ref TimeSpan against another one for equality or less-than.
 *
 * - - -
 *
 * __Thread safety:__\n
 * The state of the object is not modified. Concurrent accesses are safe.
 *
 * __Exception safety:__\n
 * No-throw guarantee.
 *
 * __Thread cancellation safety:__\n
 * No cancellation point included.
 *
 * - - -
 *
 * \param rhv
 * The right-hand operand.
 *
 * \retval true   This @ref TimeSpan is less than @p rhv or equal to @p rhv.
 * \retval false  This @ref TimeSpan is larger than @p rhv.
 */
inline bool TimeSpan::operator <= (TimeSpan const & rhv) const noexcept
{
  return (value_ <= rhv.value_);
}

/**
 * \brief Compares this @ref TimeSpan against another one for greater-than.
 *
 * - - -
 *
 * __Thread safety:__\n
 * The state of the object is not modified. Concurrent accesses are safe.
 *
 * __Exception safety:__\n
 * No-throw guarantee.
 *
 * __Thread cancellation safety:__\n
 * No cancellation point included.
 *
 * - - -
 *
 * \param rhv
 * The right-hand operand.
 *
 * \retval true   This @ref TimeSpan is larger than @p rhv.
 * \retval false  This @ref TimeSpan and @p rhv are equal or this is less than @p rhv.
 */
inline bool TimeSpan::operator > (TimeSpan const & rhv) const noexcept
{
  return (value_ > rhv.value_);
}

/**
 * \brief Compares this @ref TimeSpan against another one for equality or greater-than.
 *
 * - - -
 *
 * __Thread safety:__\n
 * The state of the object is not modified. Concurrent accesses are safe.
 *
 * __Exception safety:__\n
 * No-throw guarantee.
 *
 * __Thread cancellation safety:__\n
 * No cancellation point included.
 *
 * - - -
 *
 * \param rhv
 * The right-hand operand.
 *
 * \retval true   This @ref TimeSpan is equal to or larger than @p rhv.
 * \retval false  This @ref TimeSpan is less than @p rhv.
 */
inline bool TimeSpan::operator >= (TimeSpan const & rhv) const noexcept
{
  return (value_ >= rhv.value_);
}

/**
 * \brief Compares this @ref TimeSpan against another one for equality.
 *
 * - - -
 *
 * __Thread safety:__\n
 * The state of the object is not modified. Concurrent accesses are safe.
 *
 * __Exception safety:__\n
 * No-throw guarantee.
 *
 * __Thread cancellation safety:__\n
 * No cancellation point included.
 *
 * - - -
 *
 * \param rhv
 * The right-hand operand.
 *
 * \retval true   This @ref TimeSpan is equal to @p rhv.
 * \retval false  This @ref TimeSpan is not equal to @p rhv.
 */
inline bool TimeSpan::operator == (TimeSpan const & rhv) const noexcept
{
  return (value_ == rhv.value_);
}

/**
 * \brief Compares this @ref TimeSpan against another one for inequality.
 *
 * - - -
 *
 * __Thread safety:__\n
 * The state of the object is not modified. Concurrent accesses are safe.
 *
 * __Exception safety:__\n
 * No-throw guarantee.
 *
 * __Thread cancellation safety:__\n
 * No cancellation point included.
 *
 * - - -
 *
 * \param rhv
 * The right-hand operand.
 *
 * \retval true   @ref TimeSpan is not equal to @p rhv.
 * \retval false  This @ref TimeSpan is equal to @p rhv.
 */
inline bool TimeSpan::operator != (TimeSpan const & rhv) const noexcept
{
  return (value_ != rhv.value_);
}

} // namespace time
} // namespace gpcc

#endif // TIMESPAN_HPP_201701192108
