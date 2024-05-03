#ifndef Kros_Utils_registration_hpp
#define Kros_Utils_registration_hpp

#include <memory>
#include <optional>
#include <utility>

namespace Kros::Utils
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

	/*!
		\ingroup Kros_Cpp_Utils
		\brief An object that maintains a key's membership within a registry.

		This uses RAII, where the key is removed when the last registration of the key is destructed.

		\tparam Key The key type.
	*/
	template <typename Key>
	class registration
	{
		friend class detail::registry_impl<Key>;

		public:
			/*!
				\brief Construct an empty registration of no key and no registry.
			*/
			constexpr registration() noexcept = default;

			registration(const registration &other);

			/*!
				\brief Move Construct

				This will reset other.
			*/
			registration(registration &&other);

			/*!
				\brief Destruct

				If this is not an empty registration, and this is the last registration of its key with its registry,
				the key will be removed from the registry.
			*/
			~registration();

			registration &operator =(const registration &rhs);

			/*!
				\brief Move Assign

				This will reset rhs.
			*/
			registration &operator =(registration &&rhs);

			/*!
				\brief Reset this registration so that it is empty with no key and no registry.
			*/
			void reset() noexcept;
			
			const Key& get_key() const;

			/*!
				\brief Detach a copy of this registration, ensuring the key's membership within the registry is permanent.
			*/
			void detach_copy() const;

			/*!
				\brief Detach this registration, ensuring the key's membership within the registry is permanent.

				This will reset this.
			*/
			void detach();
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
	inline registration<Key> detail::registry_impl<Key>::insert(const Key &key)
	{
		increment(key);
		return registration<Key>(key, std::enable_shared_from_this<registry_impl<Key>>::shared_from_this());
	}

	template <typename Key>
	inline registration<Key>::registration(const registration &other) :
		mKey(other.mKey),
		mRegistry(other.mRegistry)
	{
		if (const auto registry = mRegistry.lock())
			registry->increment(*mKey);
	}

	template <typename Key>
	inline registration<Key>::registration(registration &&other) :
		mKey(std::move(other.mKey)),
		mRegistry(std::exchange(other.mRegistry, std::weak_ptr<detail::registry_impl<Key>>()))
	{
		other.mKey.reset();
	}

	template <typename Key>
	inline registration<Key>::registration(Key key, std::shared_ptr<detail::registry_impl<Key>> registry) :
		mKey(key),
		mRegistry(registry)
	{
	}

	template <typename Key>
	inline registration<Key>::~registration()
	{
		if (auto registry = mRegistry.lock())
			registry->decrement(*mKey);
	}

	template <typename Key>
	inline registration<Key> &registration<Key>::operator =(const registration &rhs)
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
	inline registration<Key> &registration<Key>::operator =(registration &&rhs)
	{
		if (auto registry = mRegistry.lock())
			registry->decrement(*mKey);

		mKey = std::move(rhs.mKey);
		mRegistry = std::move(rhs.mRegistry);

		rhs.mKey.reset();

		return *this;
	}

	template <typename Key>
	inline void registration<Key>::reset() noexcept
	{
		if (auto registry = mRegistry.lock())
			registry->decrement(*mKey);

		mKey.reset();
		mRegistry.reset();
	}

	template <typename Key>
	inline const Key& registration<Key>::get_key() const
	{
		return mKey.value();
	}

	template <typename Key>
	inline void registration<Key>::detach_copy() const
	{
		if (const auto registry = mRegistry.lock())
			registry->increment(*mKey);
	}

	template <typename Key>
	inline void registration<Key>::detach()
	{
		mKey.reset();
		mRegistry.reset();
	}
}

#endif
