#include "Standard.Chrono.hpp"

using namespace std;

using namespace Unicorn::Core::Expressive;
using namespace Unicorn::Core::Expressive::Common;

#define DEFINE_MEMBER(container, memberInteropName, memberCommonName) \
	const shared_ptr<Symbol> container :: memberInteropName ::symbol = \
		container ::symbol->CreateSubsymbol( #memberCommonName );

DEFINE_MEMBER(Standard, Chrono, Chrono);

DEFINE_MEMBER(Standard::Chrono, Date, date);
	DEFINE_MEMBER(Standard::Chrono::Date, Year, Year);
	DEFINE_MEMBER(Standard::Chrono::Date, Month, Month);
	DEFINE_MEMBER(Standard::Chrono::Date, Day, Day);

DEFINE_MEMBER(Standard::Chrono, Month, month);
	DEFINE_MEMBER(Standard::Chrono::Month, January, January);
	DEFINE_MEMBER(Standard::Chrono::Month, February, February);
	DEFINE_MEMBER(Standard::Chrono::Month, March, March);
	DEFINE_MEMBER(Standard::Chrono::Month, April, April);
	DEFINE_MEMBER(Standard::Chrono::Month, May, May);
	DEFINE_MEMBER(Standard::Chrono::Month, June, June);
	DEFINE_MEMBER(Standard::Chrono::Month, July, July);
	DEFINE_MEMBER(Standard::Chrono::Month, August, August);
	DEFINE_MEMBER(Standard::Chrono::Month, September, September);
	DEFINE_MEMBER(Standard::Chrono::Month, October, October);
	DEFINE_MEMBER(Standard::Chrono::Month, November, November);
	DEFINE_MEMBER(Standard::Chrono::Month, December, December);

DEFINE_MEMBER(Standard::Chrono, DayOfWeek, dayofweek);
	DEFINE_MEMBER(Standard::Chrono::DayOfWeek, Monday, Monday);
	DEFINE_MEMBER(Standard::Chrono::DayOfWeek, Tuesday, Tuesday);
	DEFINE_MEMBER(Standard::Chrono::DayOfWeek, Wednesday, Wednesday);
	DEFINE_MEMBER(Standard::Chrono::DayOfWeek, Thursday, Thursday);
	DEFINE_MEMBER(Standard::Chrono::DayOfWeek, Friday, Friday);
	DEFINE_MEMBER(Standard::Chrono::DayOfWeek, Saturday, Saturday);
	DEFINE_MEMBER(Standard::Chrono::DayOfWeek, Sunday, Sunday);

DEFINE_MEMBER(Standard::Chrono, Time, time);
	DEFINE_MEMBER(Standard::Chrono::Time, Hour, Hour);
	DEFINE_MEMBER(Standard::Chrono::Time, Minute, Minute);
	DEFINE_MEMBER(Standard::Chrono::Time, Second, Second);
	DEFINE_MEMBER(Standard::Chrono::Time, Millisecond, Millisecond);
	DEFINE_MEMBER(Standard::Chrono::Time, Microsecond, Microsecond);
	DEFINE_MEMBER(Standard::Chrono::Time, Nanosecond, Nanosecond);

DEFINE_MEMBER(Standard::Chrono, Datetime, datetime);
	DEFINE_MEMBER(Standard::Chrono::Datetime, Date, Date);
	DEFINE_MEMBER(Standard::Chrono::Datetime, Time, Time);

DEFINE_MEMBER(Standard::Chrono, Timezone, timezone);
	DEFINE_MEMBER(Standard::Chrono::Timezone, Utc, Utc);
	DEFINE_MEMBER(Standard::Chrono::Timezone, GetOffset, GetOffset);

DEFINE_MEMBER(Standard::Chrono, ZonedDatetime, zoneddatetime);
	DEFINE_MEMBER(Standard::Chrono::ZonedDatetime, UtcDatetime, UtcDatetime);
	DEFINE_MEMBER(Standard::Chrono::ZonedDatetime, Timezone, Timezone);

DEFINE_MEMBER(Standard::Chrono, Duration, duration);
	DEFINE_MEMBER(Standard::Chrono::Duration, TotalNanoseconds, TotalNanoseconds);
