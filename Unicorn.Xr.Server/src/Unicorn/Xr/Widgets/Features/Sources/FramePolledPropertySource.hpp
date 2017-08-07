#ifndef Unicorn_Xr_Widgets_Features_Sources_FramePolledPropertySource_hpp
#define Unicorn_Xr_Widgets_Features_Sources_FramePolledPropertySource_hpp

#include <functional>

#include <OgreFrameListener.h>
#include <OgreRoot.h>

#include "detail/MasterOgreFrameListener.hpp"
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
	/*!
		\return A Source that is similar to PropertySource, but triggers (and only triggers) ValueChanged on each frame.
	*/
	template <typename T>
	class FramePolledPropertySource :
		public Source<T>,
		private Ogre::FrameListener
	{
		private:
			std::function<T()> mGet;
			std::function<void(const T &value)> mSet;
			typename Source<T>::ValueChangedEvent mValueChanged;
		public:
			template <typename TGet, typename TSet>
			FramePolledPropertySource(TGet &&get, TSet &&set) :
				mGet(get),
				mSet(set)
			{
				detail::MasterOgreFrameListener::Instance.AddListener(this);
			}

			virtual ~FramePolledPropertySource() override
			{
				detail::MasterOgreFrameListener::Instance.RemoveListener(this);
			}

			virtual bool CanGetValue() const override
			{
				return bool(mGet);
			}

			virtual const T GetValue() const override
			{
				return mGet();
			}

			virtual const boost::optional<T> TryGetValue() const override
			{
				if (mGet)
					return mGet();
				else
					return boost::none;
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
				return mValueChanged.connect(handler);
			}
		private:
			virtual bool frameStarted(const Ogre::FrameEvent& evt) override
			{
				const auto &valOpt = TryGetValue();

				mValueChanged
				(
					boost::none,
					valOpt ? boost::optional<const T &>(*valOpt) : boost::none
				);

				return true;
			}
	};
}
}
}
}
}

#endif
