#ifndef Unicorn_Xr_Widgets_Features_Sources_WrapperSource_hpp
#define Unicorn_Xr_Widgets_Features_Sources_WrapperSource_hpp

#include <functional>

#include "../Source.hpp"
#include "AdapterSource.hpp"
#include "StorageSource.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
namespace Sources
{
	template <typename T>
	class WrapperSource :
		public Source<T>
	{
		private:
			std::shared_ptr<Source<T>> mInnerSource;
			boost::signals2::scoped_connection mInnerValueChangedConnection;
			boost::signals2::signal<void (const std::shared_ptr<Source<T>> &oldSource, const std::shared_ptr<Source<T>> &newSource)> mInnerSourceChanged;
			typename Source<T>::ValueChangedEvent mValueChanged;
		public:
			// TODO: Support null source.

			WrapperSource() = delete;

			template <typename U>
			WrapperSource(const std::shared_ptr<Source<U>> &inner)
			{
				SetInnerSource(inner);
			}

			WrapperSource(const T &value)
			{
				SetInnerSource(std::make_shared<StorageSource<T>>(value));
			}

			virtual ~WrapperSource() override = default;

			virtual bool CanGetValue() const override
			{
				return mInnerSource->CanGetValue();
			}

			virtual const T GetValue() const override
			{
				return mInnerSource->GetValue();
			}

			virtual const boost::optional<T> TryGetValue() const override
			{
				return mInnerSource->TryGetValue();
			}

			virtual bool CanSetValue() const override
			{
				return mInnerSource->CanSetValue();
			}

			virtual void SetValue(const T &value) override
			{
				mInnerSource->SetValue(value);
			}

			virtual bool TrySetValue(const T &value) override
			{
				return mInnerSource->TrySetValue(value);
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return mValueChanged.connect(handler);
			}

			std::shared_ptr<Source<T>> GetInnerSource() const
			{
				return mInnerSource;
			}

			void SetInnerSource(const std::shared_ptr<Source<T>> &inner)
			{
				auto oldSource = std::exchange(mInnerSource, inner);

				mInnerValueChangedConnection =
					inner->AddValueChangedHandler
					(
						[this](boost::optional<const T &> oldValue, boost::optional<const T &> newValue)
						{
							mValueChanged(oldValue, newValue);
						}
					);

				mInnerSourceChanged(oldSource, inner);

				boost::optional<const T> oldValueOpt = (oldSource && oldSource->CanGetValue()) ? boost::optional<const T>(oldSource->GetValue()) : boost::none;
				boost::optional<const T> newValueOpt = inner->CanGetValue() ? boost::optional<const T>(inner->GetValue()) : boost::none;

				mValueChanged
				(
					oldValueOpt ? boost::optional<const T &>(*oldValueOpt) : boost::none,
					newValueOpt ? boost::optional<const T &>(*newValueOpt) : boost::none
				);
			}

			template <typename U>
			void SetInnerSource(const std::shared_ptr<Source<U>> &inner)
			{
				SetInnerSource(std::make_shared<AdapterSource<T>>(inner));
			}

			template <typename Func>
			boost::signals2::connection AddInnerSourceChangedHandler(Func &&handler)
			{
				return mInnerSourceChanged.connect(handler);
			}
	};
}
}
}
}
}

#endif
