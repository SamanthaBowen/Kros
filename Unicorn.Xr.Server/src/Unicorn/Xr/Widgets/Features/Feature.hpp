#ifndef Unicorn_Xr_Widgets_Features_Feature_hpp
#define Unicorn_Xr_Widgets_Features_Feature_hpp

#include <memory>
#include <string>

#include <boost/signals2/signal.hpp>
#include <boost/signals2/connection.hpp>

#include "Sources/AdapterSource.hpp"
#include "Sources/StorageSource.hpp"
#include "Sources/WrapperSource.hpp"

#include "../Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	template <typename T>
	class Feature :
		public Widget
	{
		private:
			Sources::WrapperSource<T> mWrapperSource;
			boost::signals2::connection mValueChangedConnection;
		public:
			Feature(const Utils::Text::utf8 &name) :
				Feature(name, std::make_shared<Sources::StorageSource<T>>())
			{
			}

			template <typename U>
			Feature(const Utils::Text::utf8 &name, const std::shared_ptr<Source<U>> &source) :
				Widget(name),
				mWrapperSource(source)
			{
				mValueChangedConnection =
					mWrapperSource.AddValueChangedHandler
					(
						[this](auto &&o, auto &&n)
						{
							HandleValueChanged(o, n);
						}
					);
			}

			Feature(const Utils::Text::utf8 &name, const T &value) :
				Feature(name, std::make_shared<Sources::StorageSource<T>>(value))
			{
			}

			virtual ~Feature() = default;

			std::shared_ptr<Source<T>> GetSource() const
			{
				return mWrapperSource.GetInnerSource();
			}

			void SetSource(std::shared_ptr<Source<T>> source)
			{
				mWrapperSource.SetInnerSource(source);
			}

			template <typename Func>
			boost::signals2::connection AddSourceChangedHandler(Func &&func) { return mWrapperSource.AddInnerSourceChangedHandler(func); }
			template <typename Func>
			void RemoveSourceChangedHandler(Func &&func) { mWrapperSource.RemoveInnerSourceChangedHandler(func); }

			const T GetValue() const
			{
				return mWrapperSource.GetValue();
			}

			void SetValue(const T &value)
			{
				mWrapperSource.SetValue(value);
			}

			template <typename Func>
			boost::signals2::connection AddValueChangedHandler(Func &&func) { return mWrapperSource.AddValueChangedHandler(func); }
			template <typename Func>
			void RemoveValueChangedHandler(Func &&func) { mWrapperSource.RemoveValueChangedHandler(func); }
		protected:
			Sources::WrapperSource<T> *GetWrapperSource()
			{
				return &mWrapperSource;
			}

			const Sources::WrapperSource<T> *GetWrapperSource() const
			{
				return &mWrapperSource;
			}

			virtual void HandleValueChanged(boost::optional<const T &> oldValue, boost::optional<const T &> newValue)
			{
			}
	};
}
}
}
}

#endif
