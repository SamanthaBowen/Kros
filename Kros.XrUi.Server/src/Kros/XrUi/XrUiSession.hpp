/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_XrUiSession_hpp
#define Kros_XrUi_XrUiSession_hpp

#include <atomic>
#include <future>
#include <memory>
#include <mutex>
#include <thread>

#include <boost/qvm/vec.hpp>

#include <OgreString.h>
#include <OgreFrameListener.h>
#include <OgreRenderObjectListener.h>
#include <OgreRoot.h>

#include <Kros/Utils/move_only_function.hpp>
#include <Kros/Utils/locked_ptr.hpp>
#include <Kros/Utils/Threadsafe/threadsafe_queue.hpp>

#include "Root.hpp"
#include "Geolocation/Earth.hpp"

namespace Ogre
{
	class Root;
	class RenderWindow;
	class SceneManager;
	class Camera;
	class Pass;
}

namespace OIS
{
	class InputManager;
}

namespace Kros::XrUi
{
	class Entity;
	class Root;
	class Cursor;
	class Viewer;

	namespace detail
	{
		class Sdl3Window;
	}

	namespace Gestures
	{
		class AbsolutePointing;
		class AbsoluteTouch;
		class AbsoluteGrab;
	}

	//! \brief A Kros Session where an XR user interface is provided.
	class XrUiSession :
		private Ogre::FrameListener, private Ogre::RenderObjectListener
	{
		friend XrUi::Entity;
		friend XrUi::Root;
		friend XrUi::Viewer;

		public:
			/*!
				\brief Get the singleton instance.

				Initially null.
			*/
			static XrUiSession &GetInstance();

			/*!
				\brief Construct as set as singleton instance.

				Throws an exception if an instance already exists.
			*/
			XrUiSession();

			~XrUiSession();

			//! \brief Start the execution loop on a separate thread.
			void Start();

			//! \brief Start the execution loop and wait until it stops.
			void StartAndWaitForStop();

			void WaitForStop();

			//! \brief Signal the execution loop to stop and wait until it stops.
			void Stop();

			//! \brief Signal the execution loop to stop.
			void InvokeStop();

			/*!
				\brief Add a function object to be executed once by the execution loop.

				\returns A future that will provide the result of the function object's execution.
			*/
			template <typename Func, typename... Args>
			std::future<std::invoke_result_t<Func, Args...>> BeginInvokeOnUiThread(Func &&func, Args&&... args);

			/*!
				\brief Add a function object to be executed once by the execution loop and wait for the result.

				\returns The result of the function object's execution.
			*/
			template <typename Func, typename... Args>
			std::invoke_result_t<Func, Args...> InvokeOnUiThread(Func &&func, Args&&... args);

			//! \brief Get the root user interface Entity.
			Root *GetRoot();

			XrUi::Geolocation::Earth *GetEarth();
			const std::vector<Viewer *> &GetViewers();

			detail::Sdl3Window* GetSdl3Window();

			// TODO: Move Window and InputManager from XrUiSession to Sdk Simulator.
			Ogre::Root* GetOgreRoot();
			Ogre::RenderWindow* GetOgreWindow();
			//OIS::InputManager* GetInputManager();
		private:
			static XrUiSession *sInstance;

			std::promise<void> mRunPromise;
			std::shared_future<void> mRunFuture;
			std::thread mThreadUi;
			Utils::Threadsafe::threadsafe_queue<Utils::move_only_function<void()>> mUiInvokes;

			std::recursive_mutex mOgreMutex;
			std::unique_ptr<Ogre::Root> mOgreRoot;
			Ogre::String mConfigGeneral;
			Ogre::String mConfigResources;
			Ogre::String mConfigPlugins;
			std::unique_ptr<detail::Sdl3Window> mSdl3Window;
			Ogre::RenderWindow *mOgreWindow;
			Ogre::SceneManager *mSceneManager;

			//OIS::InputManager* mInputManager;

			std::unique_ptr<Root> mXrUiRoot;
			std::unique_ptr<XrUi::Geolocation::Earth> mEarth;
			std::vector<Viewer*> mViewers;

			std::thread mThreadOgre;
			std::atomic_bool mShutdown;
			boost::signals2::scoped_connection mSdl3QuitConnection;

			void InvokeOnUiThreadImpl(Utils::move_only_function<void()> func);

			//bool SetupOgreAndOis();
			bool SetupOgreAndSdl3();
			bool SetupXrUi();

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
	inline std::future<std::invoke_result_t<Func, Args...>> XrUiSession::BeginInvokeOnUiThread(Func &&func, Args&&... args)
	{
		// We have to make a sharedable promise since std::functions are copyable and promises are not.
		auto promisePtr =
			std::make_shared<std::promise<std::invoke_result_t<Func, Args...>>>();
		auto future = promisePtr->get_future();

		// NOTE: Tried to directly capture the args in bulk, but variadic capture with initializers doesn't seem to be available.
		std::tuple<Args...> argsTuple { std::forward<Args>(args)... };

		InvokeOnUiThreadImpl
		(
			[promisePtr { std::move(promisePtr) }, func { std::forward<Func>(func) }, argsTuple { std::move(argsTuple) }]
			() mutable -> void
			{
				auto &promise = *promisePtr;

				//try
				{
					if constexpr (std::is_same_v<std::invoke_result_t<Func, Args...>, void>)
					{
						std::apply(func, std::move(argsTuple));
						promise.set_value();
					}
					else
						promise.set_value(std::apply(func, std::move(argsTuple)));
				}
				/*catch (...)
				{
					promise.set_exception(std::current_exception());
				}*/
			}
		);

		return future;
	}

	template <typename Func, typename... Args>
	inline std::invoke_result_t<Func, Args...> XrUiSession::InvokeOnUiThread(Func &&func, Args&&... args)
	{
		return BeginInvokeOnUiThread(std::forward<Func>(func), std::forward<Args>(args)...).get();
	}

	inline Root *XrUiSession::GetRoot()
	{
		return mXrUiRoot.get();
	}

	inline XrUi::Geolocation::Earth *XrUiSession::GetEarth()
	{
		return mEarth.get();
	}

	inline const std::vector<Viewer *> &XrUiSession::GetViewers()
	{
		return mViewers;
	}

	inline detail::Sdl3Window* XrUiSession::GetSdl3Window()
	{
		return mSdl3Window.get();
	}

	inline Ogre::Root* XrUiSession::GetOgreRoot()
	{
		return mOgreRoot.get();
	}

	inline Ogre::RenderWindow* XrUiSession::GetOgreWindow()
	{
		return mOgreWindow;
	}

	/*
	inline OIS::InputManager* XrUiSession::GetInputManager()
	{
		return mInputManager;
	}
	*/
}

#endif
