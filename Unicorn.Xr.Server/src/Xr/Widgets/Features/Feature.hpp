#ifndef Unicorn_Xr_Widgets_Features_Feature_hpp
#define Unicorn_Xr_Widgets_Features_Feature_hpp

#include <memory>
#include <string>

#include <boost/signals2/signal.hpp>

#include "Sources/StorageSource.hpp"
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
		// TODO: Support null source.

		private:
			std::shared_ptr<Source<T>> mSource;
			boost::signals2::connection mSourceValueChangedConnection;
			boost::signals2::signal<void (const std::shared_ptr<Source<T>> &oldSource, const std::shared_ptr<Source<T>> &newSource)> mSourceChanged;
			boost::signals2::signal<void (const T &oldValue, const T &newValue)> mValueChanged;
		public:
			Feature() = default;

			Feature(const std::string &name) :
				Widget(name),
				mSource(std::make_shared<Sources::StorageSource<T>>())
			{
			}

			Feature(const std::string &name, const std::shared_ptr<Source<T>> &source) :
				Widget(name),
				mSource(source)
			{
			}

			Feature(const std::string &name, const T &value) :
				Widget(name),
				mSource(std::make_shared<Sources::StorageSource<T>>(value))
			{
			}

			virtual ~Feature() = default;

			std::shared_ptr<Source<T>> GetSource() const
			{
				return mSource;
			}

			void SetSource(std::shared_ptr<Source<T>> source)
			{
				auto oldSource = std::exchange(mSource, source);

				if (mSource)
				{
					mSourceValueChangedConnection =
						mSource->AddValueChangedHandler
						(
							[this](auto &&ov, auto &&nv)
							{
								mValueChanged(ov, nv);
							}
						);
				}

				mSourceChanged(oldSource, mSource);

				if (oldSource->CanGetValue() && mSource->CanGetValue())
					mValueChanged(oldSource->GetValue(), mSource->GetValue());
			}

			template <typename Func>
			boost::signals2::connection AddSourceChangedHandler(Func &&func) { return mSourceChanged.connect(func); }
			template <typename Func>
			void RemoveSourceChangedHandler(Func &&func) { mSourceChanged.disconnect(func); }
	};
}
}
}
}

#endif
