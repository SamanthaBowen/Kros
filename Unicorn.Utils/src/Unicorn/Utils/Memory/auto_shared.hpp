#ifndef Unicorn_Utils_auto_shared_hpp
#define Unicorn_Utils_auto_shared_hpp

#include <iostream>
#include <memory>
#include <stdexcept>

// TODO: This file and class template should be deleted at some point.
#if 0
namespace Unicorn::Utils
{
	/*!
		\brief A base class that create its own `shared_ptr`.

		This class offers the advantage of `std::enable_shared_from_this` while also being
		responsible for creating its first shared pointer so that a shared pointer is accessible
		from a derived class's constructor.

		Do not use make_shared<T>(...) or shared_ptr<T>(T*). Instead, use yield_shared(new T(...))
		to obtain a valid shared pointer.

		\tparam T The derived type.
	*/
	template <typename T>
	class auto_shared
	{
		public:
			/*!
				\brief Forfeit shared pointer and return it.

				If this object still has self ownership, forfeit it.
				This function is safe to call multiple times.

				\return A shared pointer to itself.
			*/
			std::shared_ptr<T> yield_shared_from_this()
			{
				auto ptr = shared_from_this();

				mSharedSelf = nullptr;
				return ptr;
			}

			/*!
				\return A shared pointer to itself.
			*/
			std::shared_ptr<const T> shared_from_this() const
			{
				return mWeakSelf.lock();
			}

			/*!
				\return A shared pointer to itself.
			*/
			std::shared_ptr<T> shared_from_this()
			{
				return mWeakSelf.lock();
			}

			/*!
				\return A weak pointer to itself.
			*/
			std::weak_ptr<const T> weak_from_this() const
			{
				return mWeakSelf;
			}

			/*!
				\return A weak pointer to itself.
			*/
			std::weak_ptr<T> weak_from_this()
			{
				return mWeakSelf;
			}
		protected:
			/*!
				\brief Construct

				Until you call yield_shared, this object will maintain ownership of itself by
				holding a shared pointer to itself.
			*/
			auto_shared() :
				mSharedSelf((T*)this),
				mWeakSelf(mSharedSelf)
			{
			}

			~auto_shared()
			{
				if (mSharedSelf)
				{
					/*
						NOTE:
						Since this destructor is probably already being called by
						the unwinding of an exception. We will just print to cerr and terminate.
					*/
					const auto ex =
						std::logic_error
						(
							"Object deleted before yield_shared could be called. "
							"This is possibly due to an exception being thrown in the "
							"object's constructor."
						);

					std::cerr << ex.what() << std::endl;
					std::terminate();
				}

				// TODO: Uncomment
				/*
				if (!mWeakSelf.expired())
				{
					throw
						std::logic_error
						(
							"Independent set of shared pointers expired. "
							"Be sure to never use make_shared<T>(...) or shared_ptr<T>(T*). "
							"Use yield_shared(new T(...)) instead."
						);
				}
				*/
			}
		private:
			std::shared_ptr<T> mSharedSelf;
			std::weak_ptr<T> mWeakSelf;

	};

	/*!
		\brief Have object forfeit its own shared pointer and return it.

		\param obj The object to have forfeit its self ownership.
		\return A shared pointer to obj.
	*/
	template <typename T>
	std::shared_ptr<T> yield_shared(T &obj)
	{
		return std::static_pointer_cast<T>(obj->yield_shared_from_this());
	}

	/*!
		\brief Have object forfeit its own shared pointer and return it.

		\param obj The object to have forfeit its self ownership.
		\return A shared pointer to obj.
	*/
	template <typename T>
	std::shared_ptr<T> yield_shared(T *obj)
	{
		return std::static_pointer_cast<T>(obj->yield_shared_from_this());
	}
}
#endif

#endif
