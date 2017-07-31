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
			WrapperSource() = delete;

			template <typename S>
			WrapperSource(const std::shared_ptr<S> &inner)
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
				if (mInnerSource)
					return mInnerSource->CanGetValue();
				else
					return false;
			}

			virtual const T GetValue() const override
			{
				return mInnerSource->GetValue();
			}

			virtual const boost::optional<T> TryGetValue() const override
			{
				if (mInnerSource)
					return mInnerSource->TryGetValue();
				else
					return boost::none;
			}

			virtual bool CanSetValue() const override
			{
				if (mInnerSource)
					return mInnerSource->CanSetValue();
				else
					return false;
			}

			virtual void SetValue(const T &value) override
			{
				mInnerSource->SetValue(value);
			}

			virtual bool TrySetValue(const T &value) override
			{
				if (mInnerSource)
					return mInnerSource->TrySetValue(value);
				else
					return false;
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

				mInnerValueChangedConnection.disconnect();

				if (mInnerSource)
				{
					mInnerValueChangedConnection =
						mInnerSource->AddValueChangedHandler
						(
							[this](boost::optional<const T &> oldValue, boost::optional<const T &> newValue)
							{
								mValueChanged(oldValue, newValue);
							}
						);
				}

				mInnerSourceChanged(oldSource, inner);

				boost::optional<const T> oldValueOpt = (oldSource && oldSource->CanGetValue()) ? boost::optional<const T>(oldSource->GetValue()) : boost::none;
				boost::optional<const T> newValueOpt = (mInnerSource && mInnerSource->CanGetValue()) ? boost::optional<const T>(mInnerSource->GetValue()) : boost::none;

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
