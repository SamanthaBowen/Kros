#ifndef Kros_Utils_registry_map_hpp
#define Kros_Utils_registry_map_hpp

#include <unordered_map>
#include <boost/signals2/signal.hpp>

#include "registration.hpp"

namespace Kros::Utils
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief A collection type similar to unordered_map, but where registration objects must be kept to maintain key membership.

		This uses RAII, where the entry is removed when the last registration of the key is destructed.

		This also has an added and a removed event that can be handled.

		\tparam Key The key type.
	*/
	template <typename Key, typename T>
	class registry_map
	{
		public:
			using key_type = Key;
			using mapped_type = T;
			using value_type = std::pair<const Key, T>;
			using const_iterator = typename std::unordered_map<key_type, mapped_type>::const_iterator;

			registry_map();

			const_iterator begin() const noexcept;
			const_iterator cbegin() const noexcept;
			const_iterator end() const noexcept;
			const_iterator cend() const noexcept;

			bool empty() const;
			size_t size() const;

			/*!
				\brief Insert entry into this map.

				This returns a registration that represents the entry membership within the set.
				This function will still work even if the exact entry already exists in the map, but it will produce a new registration.
				Multiple registrations of the same key can exist, but must have the same entry value, and they must all be destructed for the entry to be removed.

				\returns A registration that must be kept for as long as the entry should remain.
			*/
			[[nodiscard]] registration<key_type> insert(const value_type& value);

			// TODO: Overload documentation
			[[nodiscard]] registration<key_type> insert(value_type&& value);

			template <typename... Args>
			[[nodiscard]] registration<key_type> emplace(Args&&... args);

			template <typename K>
			[[nodiscard]] const_iterator find(K&& key) const;

			template <typename K>
			const mapped_type& at(K&& key) const;

			/*!
				\brief Add an event handler for when an entry is added.

				\param handler A function object with signiture `void (const value_type&)`.
				\returns A boost::signals2::connection.
			*/
			template <typename Handler>
			boost::signals2::connection connect_added(Handler&& handler);

			/*!
				\brief Add an event handler for when an entry is removed.

				\param handler A function object with signiture `void (const value_type&)`.
				\returns A boost::signals2::connection.
			*/
			template <typename Handler>
			boost::signals2::connection connect_removed(Handler&& handler);
		private:
			class Impl :
				public detail::registry_impl<Key>
			{
				friend Utils::registry_map<Key, T>;

				private:
					std::unordered_map<key_type, size_t> mRegistrationsCount;
					std::unordered_map<key_type, mapped_type> mEntries;
					boost::signals2::signal<void (const value_type&)> mAdded;
					boost::signals2::signal<void (const value_type&)> mRemoved;

					virtual void increment(const key_type& key) override;
					virtual void decrement(const key_type& key) override;
			};

			std::shared_ptr<Impl> mImpl;
	};

	template <typename Key, typename T>
	void registry_map<Key, T>::Impl::increment(const key_type& key)
	{
		auto registrationCountPair = mRegistrationsCount.emplace(key, 1);

		if (registrationCountPair.second)
			mAdded(*mEntries.find(key));
		else
			++(registrationCountPair.first->second);
	}

	template <typename Key, typename T>
	void registry_map<Key, T>::Impl::decrement(const key_type& key)
	{
		if (--mRegistrationsCount[key] == 0)
		{
			mRegistrationsCount.erase(key);
			
			const auto iter = mEntries.find(key);
			value_type value(key, std::move(iter->second));
			mEntries.erase(key);
			
			mRemoved(value);
		}
	}
	
	template <typename Key, typename T>
	registry_map<Key, T>::registry_map() :
		mImpl(new Impl())
	{
	}

	template <typename Key, typename T>
	typename registry_map<Key, T>::const_iterator registry_map<Key, T>::begin() const noexcept
	{
		return mImpl->mEntries.begin();
	}

	template <typename Key, typename T>
	typename registry_map<Key, T>::const_iterator registry_map<Key, T>::cbegin() const noexcept
	{
		return mImpl->mEntries.cbegin();
	}

	template <typename Key, typename T>
	typename registry_map<Key, T>::const_iterator registry_map<Key, T>::end() const noexcept
	{
		return mImpl->mEntries.end();
	}

	template <typename Key, typename T>
	typename registry_map<Key, T>::const_iterator registry_map<Key, T>::cend() const noexcept
	{
		return mImpl->mEntries.cend();
	}

	template <typename Key, typename T>
	bool registry_map<Key, T>::empty() const
	{
		return mImpl->mEntries.empty();
	}

	template <typename Key, typename T>
	size_t registry_map<Key, T>::size() const
	{
		return mImpl->mEntries.size();
	}

	template <typename Key, typename T>
	registration<Key> registry_map<Key, T>::insert(const value_type& value)
	{
		const auto iter = mImpl->mEntries.find(value.first);
		
		if (iter != mImpl->mEntries.end())
		{
			if (iter->second != value.second)
				throw std::logic_error("Can not register the same key with a different value.");
		}
		else
			mImpl->mEntries.insert(value);
		
		mImpl->insert(value.first);
	}
	
	template <typename Key, typename T>
	registration<Key> registry_map<Key, T>::insert(value_type&& value)
	{
		const auto iter = mImpl->mEntries.find(value.first);
		
		if (iter != mImpl->mEntries.end())
		{
			if (iter->second != value.second)
				throw std::logic_error("Can not register the same key with a different value.");
		}
		else
			mImpl->mEntries.insert(std::move(value));
		
		// Since the first element of value_type is const, it should remain the same even after a move.
		return mImpl->insert(value.first);
	}
	
	template <typename Key, typename T>
	template <typename... Args>
	registration<Key> registry_map<Key, T>::emplace(Args&&... args)
	{
		return insert(value_type(std::forward<Args>(args)...));
	}

	template <typename Key, typename T>
	template <typename K>
	typename registry_map<Key, T>::const_iterator registry_map<Key, T>::find(K&& key) const
	{
		return const_iterator(mImpl->mEntries.find(std::forward<K>(key)));
	}

	template <typename Key, typename T>
	template <typename K>
	const registry_map<Key, T>::mapped_type& registry_map<Key, T>::at(K&& key) const
	{
		return mImpl->mEntries.at(std::forward<K>(key));
	}

	template <typename Key, typename T>
	template <typename Handler>
	boost::signals2::connection registry_map<Key, T>::connect_added(Handler &&handler)
	{
		return mImpl->mAdded.connect(std::forward<Handler>(handler));
	}

	template <typename Key, typename T>
	template <typename Handler>
	boost::signals2::connection registry_map<Key, T>::connect_removed(Handler &&handler)
	{
		return mImpl->mRemoved.connect(std::forward<Handler>(handler));
	}
}

#endif
