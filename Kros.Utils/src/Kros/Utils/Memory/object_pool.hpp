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

#ifndef Kros_Utils_Memory_object_pool_hpp
#define Kros_Utils_Memory_object_pool_hpp

#include <boost/lockfree/queue.hpp>

namespace Kros::Utils
{
	constexpr size_t dynamic_capacity = -1;

	template <typename T, size_t Capacity = dynamic_capacity>
	class object_pool;

	namespace detail
	{
		template <typename T, typename Deleter = std::default_delete<T>>
		class object_pool_impl
		{
			template <typename U, size_t Capacity>
			friend class Utils::object_pool;

			public:
				boost::lockfree::queue<T*> Queue;

				~object_pool_impl();

				void release(T *obj);
			private:
				Deleter Delete;

				object_pool_impl();
		};

		template <typename T, typename Deleter>
		inline object_pool_impl<T, Deleter>::object_pool_impl() :
			Queue(1)
		{
		}
	}

	template <typename T, typename Deleter = std::default_delete<T>>
	class object_pool_releaser
	{
		template <typename U, size_t Capacity>
		friend class Utils::object_pool;

		public:
			constexpr object_pool_releaser();

			void operator()(T* ptr) const;
		private:
			object_pool_releaser(const std::shared_ptr<detail::object_pool_impl<T, Deleter>>& poolImpl);

			std::shared_ptr<detail::object_pool_impl<T, Deleter>> mPoolImpl;
	};

	template <typename T, typename Deleter = std::default_delete<T>>
	using object_pool_ptr = std::unique_ptr<T, object_pool_releaser<T, Deleter>>;

	/*!
		\brief Represents an pool of objects to allocate from.

		This usually reuses objects rather than destroys them.

		Allocation and deallocation can occur across different threads.

		\tparam T The element type.
		\tparam Capacity The number of objects to pool, or dynamic_capacity to dynamically allocate any amount.
	*/
	template <typename T, size_t Capacity>
	class object_pool
	{
		public:
			using pointer = object_pool_ptr<T>;
			using releaser_type = typename pointer::deleter_type;

			/*!
				\brief Construct with the given function for creating each object.
			*/
			template <typename Factory>
			object_pool(Factory&& factory);

			/*!
				\brief Try to allocate an object.

				\returns A pointer to the allocated object if successful, nullptr if not.
			*/
			pointer try_allocate();

			/*!
				\brief Allocate an object, waiting as long as needed.

				\returns A pointer to the allocated object.
			*/
			pointer allocate();
		private:
			std::shared_ptr<detail::object_pool_impl<T>> mImpl;
	};

	template <typename T>
	class object_pool<T, dynamic_capacity>
	{
		public:
			using pointer = object_pool_ptr<T>;
			using releaser_type = typename pointer::deleter_type;

			template <typename Factory>
			object_pool(Factory &&factory);

			/*!
				\brief Try to allocate an object.

				For object pools with dynamic capacity, this assumes allocation will always be successful.

				\returns A pointer to the allocated object.
			*/
			pointer try_allocate();

			/*!
				\brief Allocate an object.

				For object pools with dynamic capacity, this is the same as try_allocate.

				\returns A pointer to the allocated object.
			*/
			pointer allocate();
		private:
			std::shared_ptr<detail::object_pool_impl<T>> mImpl;
			std::function<T *()> mFactory;
	};

	template <typename T, typename Deleter>
	inline detail::object_pool_impl<T, Deleter>::~object_pool_impl()
	{
		Queue.consume_all(Delete);
	}

	template <typename T, typename Deleter>
	void detail::object_pool_impl<T, Deleter>::release(T *obj)
	{
		// TODO: Ideally, we could go ahead and delete instead of repushing if the public object_pool has been destroyed.

		if (!Queue.push(obj))
			throw std::logic_error("Unabled to Enqueue Released Object");
	}

	template <typename T, typename Deleter>
	inline constexpr object_pool_releaser<T, Deleter>::object_pool_releaser() :
		mPoolImpl(nullptr)
	{
	}

	template <typename T, typename Deleter>
	inline object_pool_releaser<T, Deleter>::object_pool_releaser(const std::shared_ptr<detail::object_pool_impl<T, Deleter>> &poolImpl) :
		mPoolImpl(poolImpl)
	{
	}

	template <typename T, typename Deleter>
	inline void object_pool_releaser<T, Deleter>::operator()(T *ptr) const
	{
		mPoolImpl->release(ptr);
	}

	template <typename T, size_t Capacity>
	template <typename Factory>
	inline object_pool<T, Capacity>::object_pool(Factory&& factory) :
		mImpl(std::shared_ptr<detail::object_pool_impl<T>>(new detail::object_pool_impl<T>()))
	{
		mImpl->Queue.reserve(Capacity);

		for (size_t i = 0; i < Capacity; ++i)
		{
			if (!mImpl->Queue.push(factory()))
				throw std::logic_error("Unabled to Enqueue New Object");
		}
	}

	template <typename T>
	template <typename Factory>
	inline object_pool<T, dynamic_capacity>::object_pool(Factory&& factory) :
		mImpl(std::shared_ptr<detail::object_pool_impl<T>>(new detail::object_pool_impl<T>())),
		mFactory(std::forward<Factory>(factory))
	{
	}

	template <typename T, size_t Capacity>
	typename object_pool<T, Capacity>::pointer object_pool<T, Capacity>::try_allocate()
	{
		T *obj;

		if (mImpl->Queue.pop(obj))
			return pointer(obj, releaser_type(mImpl));
		else
			return nullptr;
	}

	template <typename T>
	typename object_pool<T, dynamic_capacity>::pointer object_pool<T, dynamic_capacity>::try_allocate()
	{
		T *obj;

		if (mImpl->Queue.pop(obj))
			return pointer(obj, releaser_type(mImpl));
		else
			return pointer(mFactory(), releaser_type(mImpl));
	}

	template <typename T, size_t Capacity>
	typename object_pool<T, Capacity>::pointer object_pool<T, Capacity>::allocate()
	{
		// TODO: Use something better than a spinlock.

		pointer ptr;
		while ((ptr = try_allocate()) == nullptr)
			;

		return ptr;
	}

	template <typename T>
	typename object_pool<T, dynamic_capacity>::pointer object_pool<T, dynamic_capacity>::allocate()
	{
		return try_allocate();
	}
}

#endif
