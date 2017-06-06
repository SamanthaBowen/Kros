#ifndef Unicorn_Core_Expressive_Common_Standard_Chrono_hpp
#define Unicorn_Core_Expressive_Common_Standard_Chrono_hpp

#include <memory>

#include "../../Symbolic/Common/detail/DeclarationMacros.hpp"
#include "../../Symbolic/Common/Standard.hpp"

#define DECLARE_MONTH(x) \
	DECLARE_GLOBAL_MEMBER(Standard::Chrono::Month, x)

#define DECLARE_DAYOFWEEK(x) \
	DECLARE_GLOBAL_MEMBER(Standard::Chrono::DayOfWeek, x)

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Common
{
	namespace Standard
	{
		DECLARE_STANDARD_GLOBAL_NAMESPACE(Chrono)
		{
			DECLARE_GLOBAL_NAMESPACE(Chrono, Date)
			{
				DECLARE_FIELD(Year);
				DECLARE_FIELD(Month);
				DECLARE_FIELD(Day);
			}

			DECLARE_GLOBAL_NAMESPACE(Chrono, Month)
			{
				DECLARE_MONTH(January);
				DECLARE_MONTH(February);
				DECLARE_MONTH(March);
				DECLARE_MONTH(April);
				DECLARE_MONTH(May);
				DECLARE_MONTH(June);
				DECLARE_MONTH(July);
				DECLARE_MONTH(August);
				DECLARE_MONTH(September);
				DECLARE_MONTH(October);
				DECLARE_MONTH(November);
				DECLARE_MONTH(December);
			}

			DECLARE_GLOBAL_NAMESPACE(Chrono, DayOfWeek)
			{
				DECLARE_DAYOFWEEK(Monday);
				DECLARE_DAYOFWEEK(Tuesday);
				DECLARE_DAYOFWEEK(Wednesday);
				DECLARE_DAYOFWEEK(Thursday);
				DECLARE_DAYOFWEEK(Friday);
				DECLARE_DAYOFWEEK(Saturday);
				DECLARE_DAYOFWEEK(Sunday);
			}

			DECLARE_GLOBAL_NAMESPACE(Chrono, Time)
			{
				DECLARE_FIELD(Hour);
				DECLARE_FIELD(Minute);
				DECLARE_FIELD(Second);
				DECLARE_FIELD(Millisecond);
				DECLARE_FIELD(Microsecond);
				DECLARE_FIELD(Nanosecond);
			}

			DECLARE_GLOBAL_NAMESPACE(Chrono, Datetime)
			{
				DECLARE_FIELD(Date);
				DECLARE_FIELD(Time);
			}

			DECLARE_GLOBAL_NAMESPACE(Chrono, Timezone)
			{
				DECLARE_GLOBAL_MEMBER(Timezone, Utc);

				DECLARE_FIELD(GetOffset);
			}

			DECLARE_GLOBAL_NAMESPACE(Chrono, ZonedDatetime)
			{
				DECLARE_FIELD(UtcDatetime);
				DECLARE_FIELD(Timezone);
			}

			DECLARE_GLOBAL_NAMESPACE(Chrono, Duration)
			{
				DECLARE_FIELD(TotalNanoseconds);
			}
		}
	}
}
}
}
}

#endif
