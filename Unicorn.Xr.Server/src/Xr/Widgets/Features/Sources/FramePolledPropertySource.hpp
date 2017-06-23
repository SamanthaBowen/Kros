#ifndef Unicorn_Xr_Widgets_Features_Sources_FramePolledPropertySource_hpp
#define Unicorn_Xr_Widgets_Features_Sources_FramePolledPropertySource_hpp

#include <functional>

#include <OgreFrameListener.h>
#include <OgreRoot.h>

#include "PropertySource.hpp"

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
				Ogre::Root::getSingleton().addFrameListener(this);
			}

			virtual ~FramePolledPropertySource() override
			{
				Ogre::Root::getSingleton().removeFrameListener(this);
			}

			virtual bool CanGetValue() const override
			{
				return bool(mGet);
			}

			virtual T GetValue() const override
			{
				return mGet();
			}

			virtual boost::optional<T> TryGetValue() const override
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
