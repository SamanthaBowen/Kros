#ifndef Unicorn_Xr_XrSession_hpp
#define Unicorn_Xr_XrSession_hpp

#include <atomic>
#include <future>
#include <memory>
#include <mutex>
#include <thread>

#include <boost/qvm/vec.hpp>

#include <OgreString.h>
#include <OgreFrameListener.h>
#include <OgreRenderObjectListener.h>

#include <Unicorn/Utils/locked_ptr.hpp>
#include <Unicorn/Utils/Threadsafe/threadsafe_queue.hpp>

#include "Geolocation/Earth.hpp"

namespace Ogre
{
	class Root;
	class RenderWindow;
	class SceneManager;
	class FontManager;
	class Camera;
}

namespace OIS
{
	class InputManager;
}

namespace Unicorn::Xr
{
	class Entity;
	class Root;
	class Cursor;
	class Viewer;

	namespace Gestures
	{
		class AbsolutePointing;
		class AbsoluteTouch;
		class AbsoluteGrab;
	}

	/*!
		\brief A Unicorn Session where an XR interface is provided.
	*/
	class XrSession :
		private Ogre::FrameListener, private Ogre::RenderObjectListener
	{
		friend Xr::Entity;
		friend Xr::Root;
		friend Xr::Viewer;

		public:
			static XrSession &GetInstance();

			XrSession();
			~XrSession();

			void WaitForStop();

			/*!
				\brief Stop the session's execution loop.
			*/
			void Stop();

			template <typename Func, typename... Args>
			std::future<std::invoke_result_t<Func, Args...>> InvokeOnUiThread(Func &&func, Args&&... args);
		private:
			static XrSession *sInstance;

			std::thread mThreadUi;
			Utils::Threadsafe::threadsafe_queue<std::function<void()>> mUiInvokes;

			std::recursive_mutex mOgreMutex;
			std::unique_ptr<Ogre::Root> mOgreRoot;
			Ogre::String mConfigResources;
			Ogre::String mConfigPlugins;
			Ogre::RenderWindow *mWindow;
			Ogre::SceneManager *mSceneManager;
			std::unique_ptr<Ogre::FontManager> mFontManager;

			OIS::InputManager* mInputManager;

			std::shared_ptr<Xr::Geolocation::Earth> mEarth;
			std::shared_ptr<Root> mXrRoot;
			std::vector<Viewer*> mViewers;

			std::thread mThreadOgre;
			std::atomic_bool mShutdown;

			void InvokeOnUiThreadImpl(std::function<void()> func);

			bool SetupOgreAndOis();
			bool SetupXr();

			bool RunUi();
			void RunOgre(std::promise<bool> &&promise);
			bool RunOgre();

			Utils::locked_ptr<Ogre::SceneManager> GetOgreSceneManager();

			virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
			virtual bool frameRenderingQueued(const Ogre::FrameEvent& evt) override;

			virtual void notifyRenderSingleObject
			(
				Ogre::Renderable *renderable,
				const Ogre::Pass *pass,
				const Ogre::AutoParamDataSource *source,
				const Ogre::LightList *lightList,
				bool suppressRenderStateChanges
			) override;
	};

	template <typename Func, typename... Args>
	inline std::future<std::invoke_result_t<Func, Args...>> XrSession::InvokeOnUiThread(Func &&func, Args&&... args)
	{
		std::promise<std::invoke_result_t<Func, Args...>> promise;
		auto future = promise.get_future();

		// NOTE: Tried to directly capture the args in bulk, but variadic capture with initializers doesn't seem to be available.
		std::tuple<Args...> argsTuple { std::forward<Args>(args)... };

		InvokeOnUiThreadImpl
		(
			[p { std::move(promise) }, f { std::forward<Func>(func) }, at { std::move(argsTuple) }]
			()
			{
				try
				{
					p.set_value(f(std::move(at)));
				}
				catch (...)
				{
					p.set_exception(std::current_exception());
				}
			}
		);
	}
}

#endif
