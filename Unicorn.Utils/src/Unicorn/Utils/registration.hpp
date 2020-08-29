#ifndef Unicorn_Utils_registration_hpp
#define Unicorn_Utils_registration_hpp

#include <memory>

namespace Unicorn::Utils
{
	template <typename Key>
	class registration;

	namespace detail
	{
		template <typename Key>
		class registry_impl :
			public std::enable_shared_from_this<registry_impl<Key>>
		{
			friend class registration<Key>;

			public:
				registration<Key> insert(const Key &key);
			private:
				virtual void increment(const Key &key) = 0;
				virtual void decrement(const Key &key) = 0;
		};
	}

	template <typename Key>
	class registration
	{
		friend class detail::registry_impl<Key>;

		public:
			constexpr registration() noexcept = default;
			registration(const registration &other);
			registration(registration &&other);
			~registration();

			registration &operator =(const registration &rhs);
			registration &operator =(registration &&rhs);

			void reset() noexcept;
		private:
			/*
				TODO: We could make registration slightly more efficient by
				using aligned_storage and using !mRegistry.expired() to indicate if mKey is valid.
			*/
			std::optional<Key> mKey;

			// TODO: weak_ptr like type to unique_ptr owned object?
			std::weak_ptr<detail::registry_impl<Key>> mRegistry;

			registration(Key key, std::shared_ptr<detail::registry_impl<Key>> registry);
	};

	template <typename Key>
	registration<Key> detail::registry_impl<Key>::insert(const Key &key)
	{
		increment(key);
		return registration<Key>(key, std::enable_shared_from_this<registry_impl<Key>>::shared_from_this());
	}

	template <typename Key>
	registration<Key>::registration(const registration &other) :
		mKey(other.mKey),
		mRegistry(other.mRegistry)
	{
		if (const auto registry = mRegistry.lock())
			registry->increment(*mKey);
	}

	template <typename Key>
	registration<Key>::registration(registration &&other) :
		mKey(std::move(other.mKey)),
		mRegistry(std::exchange(other.mRegistry, std::weak_ptr<detail::registry_impl<Key>>()))
	{
		other.mKey.reset();
	}

	template <typename Key>
	registration<Key>::registration(Key key, std::shared_ptr<detail::registry_impl<Key>> registry) :
		mKey(key),
		mRegistry(registry)
	{
	}

	template <typename Key>
	registration<Key>::~registration()
	{
		if (auto registry = mRegistry.lock())
			registry->decrement(*mKey);
	}

	template <typename Key>
	registration<Key> &registration<Key>::operator =(const registration &rhs)
	{
		if (auto registry = mRegistry.lock())
			registry->decrement(*mKey);

		mKey = rhs.mKey;
		mRegistry = rhs.mRegistry;

		if (const auto registry = mRegistry.lock())
			registry->increment(*mKey);

		return *this;
	}

	template <typename Key>
	registration<Key> &registration<Key>::operator =(registration &&rhs)
	{
		if (auto registry = mRegistry.lock())
			registry->decrement(*mKey);

		mKey = std::move(rhs.mKey);
		mRegistry = std::move(rhs.mRegistry);

		rhs.mKey.reset();

		return *this;
	}

	template <typename Key>
	void registration<Key>::reset() noexcept
	{
		if (auto registry = mRegistry.lock())
			registry->decrement(*mKey);

		mKey.reset();
		mRegistry.reset();
	}
}

#endif
