#ifndef Kros_Utils_registration_hpp
#define Kros_Utils_registration_hpp

#include <memory>
#include <optional>
#include <utility>

namespace Kros::Utils
{
	template <typename Key = void>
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

		class registration_typeerased
		{
			public:
				virtual void detach_copy() const = 0;
				virtual void chain_registration(registration<void> next) = 0;
		};

		template <typename T>
		class registration_typeerased_impl final :
			public registration_typeerased
		{
			public:
				registration_typeerased_impl(registration<T> registration);

				virtual void detach_copy() const override final;
				virtual void chain_registration(registration<void> next) override final;
			private:
				registration<T> mRegistration;
		};
	}

	template <>
	class registration<void>
	{
		template <typename Key>
		friend class registration;

		public:
			constexpr registration() noexcept = default;

			template <typename T>
			registration(registration<T> other);

			void reset() noexcept;
			void detach_copy() const;
			void detach();
		private:
			std::shared_ptr<detail::registration_typeerased> mNext;

			template <typename T0, typename... TRest>
			registration(registration<void> base, registration<T0> next0, registration<TRest>... nextRest);

			void chain_registration(registration<void> next);
	};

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
		friend class detail::registration_typeerased_impl<Key>;

		public:
			/*!
				\brief Construct an empty registration of no key and no registry.
			*/
			constexpr registration() noexcept = default;

			registration(const registration &other);

			template <typename... SubregistrationKeys>
			registration(registration<Key> mainRegistration, registration<SubregistrationKeys>... subregistrations);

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

			registration<void> mSubregistration;

			registration(Key key, std::shared_ptr<detail::registry_impl<Key>> registry);

			void chain_registration(registration<void> next);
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
		mRegistry(other.mRegistry),
		mSubregistration(other.mSubregistration)
	{
		if (const auto registry = mRegistry.lock())
			registry->increment(*mKey);
	}

	template <typename Key>
	inline registration<Key>::registration(registration &&other) :
		mKey(std::move(other.mKey)),
		mRegistry(std::exchange(other.mRegistry, std::weak_ptr<detail::registry_impl<Key>>())),
		mSubregistration(std::move(other.mSubregistration))
	{
		other.mKey.reset();
	}

	// TODO: This might be able to be made more efficient.
	template <typename Key>
	template <typename... SubregistrationKeys>
	inline registration<Key>::registration(registration<Key> mainRegistration, registration<SubregistrationKeys>... subregistrations) :
		mKey(std::move(mainRegistration.mKey)),
		mRegistry(std::exchange(mainRegistration.mRegistry, std::weak_ptr<detail::registry_impl<Key>>())),
		mSubregistration(std::move(mainRegistration.mSubregistration), std::move(subregistrations)...)
	{
	}

	template <typename Key>
	inline registration<Key>::registration(Key key, std::shared_ptr<detail::registry_impl<Key>> registry) :
		mKey(key),
		mRegistry(registry),
		mSubregistration()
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
		mSubregistration = rhs.mSubregistration;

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
		mSubregistration = std::move(rhs.mSubregistration);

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
		mSubregistration.reset();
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
		mSubregistration.detach_copy();
	}

	template <typename Key>
	inline void registration<Key>::detach()
	{
		mKey.reset();
		mRegistry.reset();
		mSubregistration.detach();
	}

	template <typename Key>
	inline void registration<Key>::chain_registration(registration<void> next)
	{
		mSubregistration.chain_registration(std::move(next));
	}

	template <typename T>
	inline detail::registration_typeerased_impl<T>::registration_typeerased_impl(registration<T> registration) :
		mRegistration(std::move(registration))
	{
	}

	template <typename T>
	inline void detail::registration_typeerased_impl<T>::detach_copy() const
	{
		mRegistration.detach_copy();
	}

	template <typename T>
	inline void detail::registration_typeerased_impl<T>::chain_registration(registration<void> next)
	{
		mRegistration.chain_registration(std::move(next));
	}

	template <typename T>
	inline registration<void>::registration(registration<T> next) :
		mNext(std::make_shared<detail::registration_typeerased_impl<T>>(std::move(next)))
	{
	}

	template <typename T0, typename... TRest>
	inline registration<void>::registration(registration<void> base, registration<T0> next0, registration<TRest>... nextRest) :
		registration<void>(std::move(base))
	{
		chain_registration(registration<void>(std::move(next0), std::move(nextRest)...));
	}

	inline void registration<void>::reset() noexcept
	{
		mNext.reset();
	}

	inline void registration<void>::detach_copy() const
	{
		if (mNext)
			mNext->detach_copy();
	}

	inline void registration<void>::detach()
	{
		detach_copy();
		reset();
	}

	inline void registration<void>::chain_registration(registration<void> next)
	{
		if (mNext)
			mNext->chain_registration(std::move(next));
		else
			std::exchange(mNext, next.mNext);
	}
}

#endif
