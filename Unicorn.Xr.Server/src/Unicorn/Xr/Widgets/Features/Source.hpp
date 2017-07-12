#ifndef Unicorn_Xr_Widgets_Features_Source_hpp
#define Unicorn_Xr_Widgets_Features_Source_hpp

#include <boost/optional/optional.hpp>
#include <boost/signals2/signal.hpp>

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	template <typename T>
	class Source
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (boost::optional<const T &> oldValue, boost::optional<const T &> newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			virtual ~Source() = default;

			virtual bool CanGetValue() const = 0;
			virtual const T GetValue() const = 0;
			virtual const boost::optional<T> TryGetValue() const = 0;
			virtual bool CanSetValue() const = 0;
			virtual void SetValue(const T &value) = 0;
			virtual bool TrySetValue(const T &value) = 0;

			virtual boost::signals2::connection AddValueChangedHandler(const ValueChangedHandler &handler) = 0;
	};
}
}
}
}

#endif
