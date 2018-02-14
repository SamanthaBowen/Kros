#ifndef Unicorn_Xr_Sources_PropertySource_hpp
#define Unicorn_Xr_Sources_PropertySource_hpp

#include <functional>

#include "Source.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Sources
{
	/*!
		\return A Source that contains functions to handle reading and writing.
	*/
	template <typename T>
	class PropertySource :
		public Source<T>
	{
		private:
			using PropertyValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using PropertyValueChangedHandler = typename PropertyValueChangedEvent::slot_type;

			std::function<T()> mGet;
			std::function<void(const T &value)> mSet;
			typename std::function<boost::signals2::connection(const PropertyValueChangedHandler &handler)> mAddValueChangedHandler;
		public:
			using ValueChangedHandler = PropertyValueChangedHandler;

			template <typename TGet, typename TSet, typename TAddValueHandler>
			PropertySource(TGet &&get, TSet &&set, TAddValueHandler &&addValueHandler) :
				mGet(get),
				mSet(set),
				mAddValueChangedHandler(addValueHandler)
			{
			}

			template <typename TGet, typename TSet>
			PropertySource(TGet &&get, TSet &&set, std::nullptr_t addValueHandler) :
				mGet(get),
				mSet(set),
				mAddValueChangedHandler([](const PropertyValueChangedHandler &h) { return boost::signals2::connection(); })
			{
			}

			virtual ~PropertySource() override = default;

			virtual bool CanGetValue() const override
			{
				return bool(mGet);
			}

			virtual const T GetValue() const override
			{
				return mGet();
			}

			virtual const std::optional<T> TryGetValue() const override
			{
				if (mGet)
					return mGet();
				else
					return std::nullopt;
			}

			virtual bool CanSetValue() const override
			{
				return bool(mSet);
			}

			virtual void SetValue(const T &value) override
			{
				mSet(value);
			}

			virtual bool TrySetValue(const T &value) override
			{
				if (mSet)
				{
					mSet(value);
					return true;
				}
				else
					return false;
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return mAddValueChangedHandler([handler](const T &o, const T &n) { handler(o, n); });
			}
	};
}
}
}

#endif
