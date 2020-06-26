#ifndef Unicorn_Utils_Memory_object_pool_hpp
#define Unicorn_Utils_Memory_object_pool_hpp

#include <boost/lockfree/queue.hpp>

namespace Unicorn::Utils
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
			friend class object_pool;

			public:
				boost::lockfree::queue<T*> Queue;

				~object_pool_impl();

				void release(T *obj);
			private:
				Deleter Delete;

				object_pool_impl() = default;
		};
	}

	template <typename T, typename Deleter = std::default_delete<T>>
	class object_pool_releaser
	{
		public:
			void operator()(T *ptr) const;
		private:
			object_pool_releaser(const std::shared_ptr<detail::object_pool_impl<T, Deleter>> &poolImpl);

			std::shared_ptr<detail::object_pool_impl<T, Deleter>> mPoolImpl;
	};

	template <typename T, size_t Capacity>
	class object_pool
	{
		public:
			using releaser = object_pool_releaser<T>;

			template <typename Factory>
			object_pool(Factory &&factory);

			std::unique_ptr<T, releaser> try_allocate();
			std::unique_ptr<T, releaser> allocate();
		private:
			std::shared_ptr<detail::object_pool_impl<T>> mImpl;
	};

	template <typename T>
	class object_pool<T, dynamic_capacity>
	{
		public:
			using releaser = object_pool_releaser<T>;

			template <typename Factory>
			object_pool(Factory &&factory);

			std::unique_ptr<T, releaser> try_allocate();
			std::unique_ptr<T, releaser> allocate();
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
	inline object_pool<T, Capacity>::object_pool(Factory &&factory) :
		mImpl(std::make_shared<detail::object_pool_impl<T>>())
	{
		mImpl->Queue.reserve(Capacity);

		for (size_t i = 0; i < Capacity; ++i)
		{
			if (!mImpl->Queue.push(factory()))
				throw std::logic_error("Unabled to Enqueue New Object");
		}
	}

	template <typename T, size_t Capacity>
	std::unique_ptr<T, typename object_pool<T, Capacity>::releaser> object_pool<T, Capacity>::try_allocate()
	{
		T *obj;

		if (mImpl->Queue.pop(obj))
			return std::unique_ptr<T, releaser>(obj, releaser(this));
		else
			return nullptr;
	}

	template <typename T, size_t Capacity>
	std::unique_ptr<T, typename object_pool<T, Capacity>::releaser> object_pool<T, Capacity>::allocate()
	{
		// TODO: Use something better than a spinlock.

		std::unique_ptr<T, releaser> ptr;
		while ((ptr = try_allocate()) != nullptr)
			;

		return ptr;
	}

	template <typename T>
	template <typename Factory>
	inline object_pool<T, dynamic_capacity>::object_pool(Factory &&factory) :
		mImpl(std::make_shared<detail::object_pool_impl<T>>()),
		mFactory(std::forward<Factory>(factory))
	{
	}

	template <typename T>
	std::unique_ptr<T, typename object_pool<T, dynamic_capacity>::releaser> object_pool<T, dynamic_capacity>::try_allocate()
	{
		T *obj;

		if (mImpl->Queue.pop(obj))
			return std::unique_ptr<T, releaser>(obj, releaser(this));
		else
			return mFactory();
	}

	template <typename T>
	std::unique_ptr<T, typename object_pool<T, dynamic_capacity>::releaser> object_pool<T, dynamic_capacity>::allocate()
	{
		return try_allocate();
	}
}

#endif
