#ifndef Unicorn_Xr_Widgets_Features_Sources_AdapterSource_hpp
#define Unicorn_Xr_Widgets_Features_Sources_AdapterSource_hpp

#include <functional>

#include "../Source.hpp"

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
	class AdapterSource :
		public Source<T>
	{
		private:
			std::shared_ptr<void> mInnerSource;
			std::function<bool(void *t)> mCanGet;
			std::function<T(void *t)> mGet;
			std::function<boost::optional<T>(void *t)> mTryGet;
			std::function<bool(void *t)> mCanSet;
			std::function<void(void *t, const T &v)> mSet;
			std::function<bool(void *t, const T &v)> mTrySet;
			boost::signals2::scoped_connection mInnerValueChangedConnection;
			typename Source<T>::ValueChangedEvent mValueChanged;
		public:
			template <typename U>
			AdapterSource(const std::shared_ptr<Source<U>> &inner)
			{
				mInnerSource = inner;
				mCanGet = [](void *t) { return static_cast<Source<U>*>(t)->CanGet(); };
				mGet = [](void *t) { return T(static_cast<Source<U>*>(t)->Get()); };
				mTryGet = [](void *t) { return T(static_cast<Source<U>*>(t)->TryGet()); };
				mCanSet = [](void *t) { return static_cast<Source<U>*>(t)->CanSet(); };
				mSet = [](void *t, const T &val) { static_cast<Source<U>*>(t)->Set(U(val)); };
				mTrySet = [](void *t, const T &val) { return static_cast<Source<U>*>(t)->TrySet(U(val)); };

				mInnerValueChangedConnection =
					inner->AddValueChangedHandler
					(
						[this](const boost::optional<U> &oldValue, const boost::optional<U> &newValue)
						{
							mValueChanged(oldValue ? T(*oldValue) : boost::none, newValue ? T(*newValue) : boost::none);
						}
					);
			}

			virtual ~AdapterSource() override = default;

			virtual bool CanGetValue() const override
			{
				return mCanGet(mInnerSource.get());
			}

			virtual const T GetValue() const override
			{
				return mGet(mInnerSource.get());
			}

			virtual const boost::optional<T> TryGetValue() const override
			{
				return mTryGet(mInnerSource.get());
			}

			virtual bool CanSetValue() const override
			{
				return mCanSet(mInnerSource.get());
			}

			virtual void SetValue(const T &value) override
			{
				mSet(mInnerSource.get(), value);
			}

			virtual bool TrySetValue(const T &value) override
			{
				return mTrySet(mInnerSource.get(), value);
			}

			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<T>::ValueChangedHandler &handler) override
			{
				return mValueChanged.connect(handler);
			}
	};
}
}
}
}
}

#endif
