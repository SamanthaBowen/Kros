#ifndef Unicorn_Utils_registry_hpp
#define Unicorn_Utils_registry_hpp

#include <unordered_map>
#include <boost/signals2/signal.hpp>

#include "registration.hpp"

namespace Unicorn::Utils
{
	/*!
		\ingroup Unicorn_Cpp_Utils
		\brief A collection type similar to unordered_set, but where registration objects must be kept to maintain key membership.

		This uses RAII, where the key is removed when the last registration of the key is destructed.

		This also has an added and a removed event that can be handled.

		\tparam Key The key type.
	*/
	template <typename Key>
	class registry
	{
		public:
			using key_type = Key;

			class const_iterator
			{
				friend registry;

				public:
					bool operator ==(const const_iterator &rhs) const;
					bool operator !=(const const_iterator &rhs) const;

					const_iterator &operator ++();
					const_iterator operator ++(int);
					const key_type &operator *() const;
				private:
					typename std::unordered_map<key_type, size_t>::const_iterator mImpl;

					constexpr const_iterator(typename std::unordered_map<key_type, size_t>::const_iterator impl) noexcept;
			};

			registry();

			const_iterator begin() const noexcept;
			const_iterator cbegin() const noexcept;
			const_iterator end() const noexcept;
			const_iterator cend() const noexcept;

			bool empty() const;
			size_t size() const;

			/*!
				\brief Insert key into this set.

				This returns a registration that represents the keys membership within the set.
				This function will still work even if the key already exists in the set, but it will produce a new registration.
				Multiple registrations of the same key can exist, and they must all be destructed for the key to be removed.

				\returns A registration that must be kept for as long as the key should remain.
			*/
			[[nodiscard]] registration<key_type> insert(const key_type &key);

			/*!
				\brief Add an event handler for when a key is added.

				\param handler A function object with signiture `void (const key_type &)`.
				\returns A boost::signals2::connection.
			*/
			template <typename Handler>
			boost::signals2::connection connect_added(Handler &&handler);

			/*!
				\brief Add an event handler for when a key is removed.

				\param handler A function object with signiture `void (const key_type &)`.
				\returns A boost::signals2::connection.
			*/
			template <typename Handler>
			boost::signals2::connection connect_removed(Handler &&handler);
		private:
			class Impl :
				public detail::registry_impl<Key>
			{
				friend Utils::registry<Key>;

				private:
					std::unordered_map<key_type, size_t> mRegistrationsCount;
					boost::signals2::signal<void (const key_type &)> mAdded;
					boost::signals2::signal<void (const key_type &)> mRemoved;

					virtual void increment(const key_type &key) override;
					virtual void decrement(const key_type &key) override;
			};

			std::shared_ptr<Impl> mImpl;
	};

	template <typename Key>
	void registry<Key>::Impl::increment(const key_type &key)
	{
		auto registrationCountPair = mRegistrationsCount.emplace(key, 1);

		if (registrationCountPair.second)
			mAdded(key);
		else
			++(registrationCountPair.first->second);
	}

	template <typename Key>
	void registry<Key>::Impl::decrement(const key_type &key)
	{
		if (--mRegistrationsCount[key] == 0)
		{
			mRegistrationsCount.erase(key);
			mRemoved(key);
		}
	}

	template <typename Key>
	constexpr registry<Key>::const_iterator::const_iterator(typename std::unordered_map<key_type, size_t>::const_iterator impl) noexcept :
		mImpl(std::move(impl))
	{
	}

	template <typename Key>
	bool registry<Key>::const_iterator::operator ==(const const_iterator &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	template <typename Key>
	bool registry<Key>::const_iterator::operator !=(const const_iterator &rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	template <typename Key>
	typename registry<Key>::const_iterator &registry<Key>::const_iterator::operator ++()
	{
		++mImpl;
		return *this;
	}

	template <typename Key>
	typename registry<Key>::const_iterator registry<Key>::const_iterator::operator ++(int)
	{
		return registry<Key>::const_iterator(mImpl++);
	}

	template <typename Key>
	const Key &registry<Key>::const_iterator::operator *() const
	{
		return mImpl->first;
	}

	template <typename Key>
	registry<Key>::registry() :
		mImpl(new Impl())
	{
	}

	template <typename Key>
	typename registry<Key>::const_iterator registry<Key>::begin() const noexcept
	{
		return const_iterator(mImpl->mRegistrationsCount.begin());
	}

	template <typename Key>
	typename registry<Key>::const_iterator registry<Key>::cbegin() const noexcept
	{
		return const_iterator(mImpl->mRegistrationsCount.cbegin());
	}

	template <typename Key>
	typename registry<Key>::const_iterator registry<Key>::end() const noexcept
	{
		return const_iterator(mImpl->mRegistrationsCount.end());
	}

	template <typename Key>
	typename registry<Key>::const_iterator registry<Key>::cend() const noexcept
	{
		return const_iterator(mImpl->mRegistrationsCount.cend());
	}

	template <typename Key>
	bool registry<Key>::empty() const
	{
		return mImpl->mRegistrationsCount.empty();
	}

	template <typename Key>
	size_t registry<Key>::size() const
	{
		return mImpl->mRegistrationsCount.size();
	}

	template <typename Key>
	registration<Key> registry<Key>::insert(const key_type &key)
	{
		return mImpl->insert(key);
	}

	template <typename Key>
	template <typename Handler>
	boost::signals2::connection registry<Key>::connect_added(Handler &&handler)
	{
		return mImpl->mAdded.connect(std::forward<Handler>(handler));
	}

	template <typename Key>
	template <typename Handler>
	boost::signals2::connection registry<Key>::connect_removed(Handler &&handler)
	{
		return mImpl->mRemoved.connect(std::forward<Handler>(handler));
	}
}

#endif
