#ifndef Unicorn_Core_Expressive_Common_Standard_Chrono_hpp
#define Unicorn_Core_Expressive_Common_Standard_Chrono_hpp

#include <memory>

#include "Standard.hpp"

#define DECLARE_FIELD(x) \
	namespace x \
	{ \
		extern const std::shared_ptr<Symbol> symbol; \
	}

#define DECLARE_MONTH(x) \
	namespace x \
	{ \
		extern const std::shared_ptr<Symbol> symbol; \
		Access expression() \
		{ \
			return Standard::Chrono::Month::expression().Acs(symbol); \
		} \
	}

#define DECLARE_DAYOFWEEK(x) \
	namespace x \
	{ \
		extern const std::shared_ptr<Symbol> symbol; \
		Access expression() \
		{ \
			return Standard::Chrono::DayOfWeek::expression().Acs(symbol); \
		} \
	}

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
namespace Common
{
	namespace Standard
	{
		namespace Chrono
		{
			extern const std::shared_ptr<Symbol> symbol;
			Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			namespace Date
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Chrono::expression().Acs(symbol);
				}

				DECLARE_FIELD(Year);
				DECLARE_FIELD(Month);
				DECLARE_FIELD(Day);
			}

			namespace Month
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Chrono::expression().Acs(symbol);
				}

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

			namespace DayOfWeek
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Chrono::expression().Acs(symbol);
				}

				DECLARE_DAYOFWEEK(Monday);
				DECLARE_DAYOFWEEK(Tuesday);
				DECLARE_DAYOFWEEK(Wednesday);
				DECLARE_DAYOFWEEK(Thursday);
				DECLARE_DAYOFWEEK(Friday);
				DECLARE_DAYOFWEEK(Saturday);
				DECLARE_DAYOFWEEK(Sunday);
			}

			namespace Time
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Chrono::expression().Acs(symbol);
				}

				DECLARE_FIELD(Hour);
				DECLARE_FIELD(Minute);
				DECLARE_FIELD(Second);
				DECLARE_FIELD(Millisecond);
				DECLARE_FIELD(Microsecond);
				DECLARE_FIELD(Nanosecond);
			}

			namespace Datetime
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Chrono::expression().Acs(symbol);
				}

				DECLARE_FIELD(Date);
				DECLARE_FIELD(Time);
			}

			namespace Timezone
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Chrono::expression().Acs(symbol);
				}

				namespace Utc
				{
					extern const std::shared_ptr<Symbol> symbol;
					Access expression()
					{
						return Timezone::expression().Acs(symbol);
					}
				}

				DECLARE_FIELD(GetOffset);
			}

			namespace ZonedDatetime
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Chrono::expression().Acs(symbol);
				}

				DECLARE_FIELD(UtcDatetime);
				DECLARE_FIELD(Timezone);
			}

			namespace Duration
			{
				extern const std::shared_ptr<Symbol> symbol;
				Access expression()
				{
					return Chrono::expression().Acs(symbol);
				}

				DECLARE_FIELD(TotalNanoseconds);
			}
		}
	}
}
}
}
}

#endif
