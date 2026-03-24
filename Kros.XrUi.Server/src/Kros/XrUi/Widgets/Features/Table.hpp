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

#ifndef Kros_XrUi_Widgets_Features_Table_hpp
#define Kros_XrUi_Widgets_Features_Table_hpp

#include <algorithm>
#include <Kros/Utils/deref.hpp>

#include "WrapperFeature.hpp"
#include "Label.hpp"

#include "TableAttribute.hpp"
#include "TableEntry.hpp"
#include "detail/ObservableContainerTraits.hpp"
#include "detail/TableImpl.hpp"
#include "detail/TableHeader.hpp"

namespace Kros::XrUi::Widgets::Features
{
	/*!
		\brief A table Feature that binds to a immutable or mutable collection.
		
		\tparam Collection The collection type.
	*/
	template <typename Collection>
	class Table :
		public WrapperFeature<Collection, detail::TableImpl>
	{
		public:
			using CollectionDerefed = std::remove_reference_t<decltype(Utils::deref(std::declval<const Collection>()))>;
			using Iterator = std::decay_t<decltype(std::declval<CollectionDerefed>().cbegin())>;
			using Item = std::decay_t<decltype(*std::declval<Iterator>())>;

			template <typename... TCollectionChangedArgs>
			using AddCollectionChangedHandlerFunction =
				boost::signals2::connection(CollectionDerefed &, std::function<void(TCollectionChangedArgs...)>);

			Table();
			Table(Utils::Text::utf8 name);
			Table(Utils::Text::utf8 name, const Collection &collection);

			template <typename S>
			Table(std::shared_ptr<S> source);

			template <typename S>
			Table(Utils::Text::utf8 name, std::shared_ptr<S> source);

			template <typename S, typename AddCollectionChangedHandler>
			Table
			(
				Utils::Text::utf8 name, std::shared_ptr<S> source,
				AddCollectionChangedHandler &&addCollectionChangedHandler
			);

			virtual ~Table() = default;

			bool GetHeaderIsVisible() const;
			void SetHeaderIsVisible(bool headerVisible);

			template <typename SourceFactory, typename FeatureFactory>
			TableAttribute<Iterator>* AddAttribute(Utils::Text::utf8 name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

			template <typename... TCollectionChangedArgs>
			void SetAddCollectionChangedHandler(std::function<AddCollectionChangedHandlerFunction<TCollectionChangedArgs...>> addCollectionChangedHandler);

			template <typename... TCollectionChangedArgs>
			void SetAddCollectionChangedHandler(boost::signals2::connection (&func)(CollectionDerefed &, std::function<void(TCollectionChangedArgs...)>));

			template <typename... TCollectionChangedArgs>
			void SetAddCollectionChangedHandler(boost::signals2::connection (CollectionDerefed::*func)(std::function<void(TCollectionChangedArgs...)>));
		private:
			class Empty
			{
				private:
					Iterator mItr;
				public:
					Empty()
					{
					}

					constexpr size_t size() const
					{
						return 0;
					}

					inline Iterator begin() const
					{
						return mItr;
					}

					inline Iterator end() const
					{
						return mItr;
					}
			};
			
			// TODO: std::unique_ptr<detail::TableHeader<Iterator>> mHeader;
			std::vector<std::unique_ptr<TableEntry<Iterator>>> mEntries;
			std::vector<std::unique_ptr<TableAttribute<Iterator>>> mAttributes;
			Sources::WrapperSource<bool> mHeaderVisibleSource;

			std::function<boost::signals2::scoped_connection(CollectionDerefed &)> mAddCollectionChangedHandler;
			boost::signals2::scoped_connection mCollectionChangedConnection;

			TableEntry<Iterator>* CreateEntry(size_t index, size_t duplicateIndex, const Iterator& itr);

			template <typename URemoved, typename UAdded, typename Invalidated>
			void Replace(size_t index, const URemoved& removed, const UAdded& added, const Invalidated& invalidated);

			template <typename URemoved, typename UAdded>
			void Replace(const URemoved& removed, const UAdded& added, bool iteratorsInvalided);
			
			virtual void HandleValueChanged(const std::optional<Collection> &oldValue, const std::optional<Collection> &newValue) override;
	};

	template <typename Collection>
	Table<Collection>::Table() :
		Table("Unnamed Table")
	{
	}

	template <typename Collection>
	Table<Collection>::Table(Utils::Text::utf8 name) :
		Table(std::move(name), std::make_shared<Sources::StorageSource<Collection>>())
	{
	}

	template <typename Collection>
	Table<Collection>::Table(Utils::Text::utf8 name, const Collection &collection) :
		Table(std::move(name), Sources::StorageSource<Collection>(collection))
	{
	}

	template <typename Collection>
	template <typename S>
	Table<Collection>::Table(std::shared_ptr<S> source) :
		Table(std::move(source))
	{
	}

	template <typename Collection>
	template <typename S>
	Table<Collection>::Table(Utils::Text::utf8 name, std::shared_ptr<S> source) :
		Table(std::move(name), std::move(source), detail::ObservableContainerTraits<CollectionDerefed>::ConnectChanged)
	{
	}

	template <typename Collection>
	template <typename S, typename AddCollectionChangedHandler>
	Table<Collection>::Table
	(
		Utils::Text::utf8 name,
		std::shared_ptr<S> source,
		AddCollectionChangedHandler&& addCollectionChangedHandler
	) :
		WrapperFeature<Collection, detail::TableImpl>
		(
			std::move(name), std::move(source),
			[](Widget* entry) { return static_cast<TableEntry<Iterator>*>(entry)->mInnerWidget.get(); }
		),
		mHeaderVisibleSource(true)
	{
		SetAddCollectionChangedHandler(std::forward<AddCollectionChangedHandler>(addCollectionChangedHandler));

		// TODO: Allow User Arrangement in Attributes
		// TODO: Allow User Arrangement in Entries depending on Collection type
		
		mHeaderVisibleSource.AddValueChangedHandler
		(
			[this](auto o, auto n)
			{
				WrapperFeature<Collection, detail::TableImpl>::mInnerWidget->SetHeaderIsVisible(n.value_or(true));
			}
		);
		
		auto valueOpt = Feature<Collection>::TryGetValue();

		if (valueOpt && Utils::is_notnull(*valueOpt))
			Replace(0, Empty(), Utils::deref(*valueOpt), boost::irange<size_t>(0, 0));

		// Add Collection Changed Handler
		if (valueOpt && Utils::is_notnull(*valueOpt))
			mCollectionChangedConnection = mAddCollectionChangedHandler(Utils::deref(*valueOpt));
	}

	template <typename Collection>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<typename Table<Collection>::Iterator> *Table<Collection>::AddAttribute(Utils::Text::utf8 name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory)
	{
		std::unique_ptr<TableAttribute<Iterator>> attributeUPtr
		(
			new TableAttribute<Iterator>(name, std::forward<SourceFactory>(sourceFactory), std::forward<FeatureFactory>(featureFactory))
		);
		auto attribute = attributeUPtr.get();
		
		attribute->SetHeader(std::make_unique<Label>("Header Label", std::move(name)));

		const auto attributeIndex = mAttributes.size();
		mAttributes.push_back(move(attributeUPtr));
		WrapperFeature<Collection, detail::TableImpl>::mInnerWidget->AddAttribute(attributeIndex, attribute);

		for (const auto& entry : mEntries)
			WrapperFeature<Collection, detail::TableImpl>::mInnerWidget->SetCell(attribute, entry.get(), attribute->CreateCell(entry.get()));

		return attribute;
	}

	template <typename Collection>
	bool Table<Collection>::GetHeaderIsVisible() const
	{
		return mHeaderVisibleSource.GetValue();
	}

	template <typename Collection>
	void Table<Collection>::SetHeaderIsVisible(bool headerVisible)
	{
		mHeaderVisibleSource.SetValue(headerVisible);
	}

	template <typename Collection>
	template <typename... TCollectionChangedArgs>
	void Table<Collection>::SetAddCollectionChangedHandler
	(std::function<AddCollectionChangedHandlerFunction<TCollectionChangedArgs...>> addCollectionChangedHandler)
	{
		if (addCollectionChangedHandler)
		{
			mAddCollectionChangedHandler =
				[this, addHandler { std::move(addCollectionChangedHandler) }](auto &collection)
				{
					return
						addHandler
						(
							collection,
							[this](TCollectionChangedArgs... args)
							{
								Replace(args...);
							}
						);
				};
		}
		else
		{
			mAddCollectionChangedHandler =
				[](auto &)
				{
					return boost::signals2::connection();
				};
		}
	}

	template <typename Collection>
	template <typename... TCollectionChangedArgs>
	void Table<Collection>::SetAddCollectionChangedHandler(boost::signals2::connection (&func)(CollectionDerefed &, std::function<void(TCollectionChangedArgs...)>))
	{
		mAddCollectionChangedHandler =
			[this, func](auto &collection)
			{
				return
					func
					(
						collection,
						[this](TCollectionChangedArgs... args)
						{
							Replace(args...);
						}
					);
			};
	}

	template <typename Collection>
	template <typename... TCollectionChangedArgs>
	void Table<Collection>::SetAddCollectionChangedHandler(boost::signals2::connection (CollectionDerefed::*func)(std::function<void(TCollectionChangedArgs...)>))
	{
		mAddCollectionChangedHandler =
			[this, func](auto &collection)
			{
				return
					collection.*func
					(
						[this](TCollectionChangedArgs... args)
						{
							Replace(args...);
						}
					);
			};
	}

	template <typename Collection>
	TableEntry<typename Table<Collection>::Iterator> *Table<Collection>::CreateEntry(size_t index, size_t duplicateIndex, const Iterator &itr)
	{
		auto entryUPtr = std::unique_ptr<TableEntry<Iterator>>(new TableEntry<Iterator>(itr, index, duplicateIndex));
		const auto entry = entryUPtr.get();

		mEntries.insert(mEntries.begin() + index, move(entryUPtr));
		WrapperFeature<Collection, detail::TableImpl>::mInnerWidget->AddEntry(index, entry);

		for (const auto& attribute : mAttributes)
			WrapperFeature<Collection, detail::TableImpl>::mInnerWidget->SetCell(attribute.get(), entry, attribute->CreateCell(entry));

		return entry;
	}

	template <typename Collection>
	template <typename Removed, typename Added, typename Invalidated>
	void Table<Collection>::Replace
	(
		size_t index,
		const Removed &removed, const Added &added,
		const Invalidated &invalidated
	)
	{
		const auto &derefed = Utils::deref(Feature<Collection>::GetValue());

		const size_t removedCount = removed.size();
		const size_t addedCount = std::distance(added.begin(), added.end());
		const ssize_t delta = addedCount - removedCount;

		// Remove Entries
		// TODO: Fix crash that seems to be caused by mEntries being referenced by event handlers during erasing of mEntries.
		for (auto i = index; i < index + removedCount; ++i)
		{
			//const auto& entry = mEntries[i];
			// TODO: Set entry source to blank.
			WrapperFeature<Collection, detail::TableImpl>::mInnerWidget->RemoveEntry(index);
		}
		mEntries.erase(mEntries.begin() + index, mEntries.begin() + index + removedCount);

		// Update invalidated iterators.
		for (auto invalidatedIndex : invalidated)
		{
			auto itr = derefed.begin();
			std::advance(itr, invalidatedIndex);

			if (invalidatedIndex < index)
				mEntries.at(invalidatedIndex)->SetValue(itr);
			else if (index + addedCount <= invalidatedIndex)
				mEntries.at(invalidatedIndex - addedCount)->SetValue(itr);
		}

		// Update indexes.
		for (size_t i = index; i < mEntries.size(); ++i)
			mEntries[i]->mIndex = index + delta;

		// Add entries and cells.
		Iterator itrPrevious = added.end();
		Iterator itr = added.begin();
		size_t duplicateIndex = 0;
		for (size_t i = index; i < index + addedCount; ++i)
		{
			// We only set mDuplicateIndex in case
			// the sequence version of Replace is called for a associative Collection.
			if ((itrPrevious != added.end()) && (*itrPrevious == *itr))
				++duplicateIndex;
			else
			{
				duplicateIndex = 0;
			}

			CreateEntry(i, duplicateIndex, itr);

			++itr;
		}
	}

	template <typename Collection>
	template <typename Removed, typename Added>
	void Table<Collection>::Replace(const Removed& removed, const Added& added, bool iteratorsInvalidated)
	{
		const auto &derefed = Utils::deref(Feature<Collection>::GetValue());

		// Remove entries and cells.
		for (size_t i = 0; i < mEntries.size(); /*conditionally increment*/)
		{
			const auto &value = mEntries[i]->GetValue();

			if
			(
				(removed.count(value) > 0) &&
				(derefed.count(value) <= mEntries[i]->mDuplicateIndex)
			)
			{
				auto entry = mEntries[i];
				// TODO: Set entry source to blank.
				WrapperFeature<Collection, detail::TableImpl>::mInnerWidget->RemoveWidget(index);
				mEntries.erase(mEntries.begin() + i);
			}
			else
			{
				mEntries[i]->mIndex = i;
				++i;
			}
		}

		// Update invalidated iterators
		if (iteratorsInvalidated)
		{
			for (auto &&entry : mEntries)
			{
				auto itr = derefed.find(entry->GetValue());
				std::advance(itr, entry->mDuplicateIndex);
				entry->mIteratorSource.SetValue(itr);
			}
		}

		// Add entries and cells.
		{
			auto itr = derefed.end();
			size_t duplicateIndex = 0;
			for (auto &&itemToAdd : added)
			{
				// An interesting way to get the iterator for a given added item while still supporting mutlisets.
				// Hopefully, it is interesting and *correct*.
				if ((itr != derefed.end()) && (*itr == itemToAdd))
				{
					++itr;
					++duplicateIndex;
				}
				else
				{
					itr = derefed.find(itemToAdd);
					duplicateIndex = derefed.count(itemToAdd) - added.count(itemToAdd);
					std::advance(itr, duplicateIndex);
				}

				const auto entryIndex = mEntries.size();
				CreateEntry(entryIndex, duplicateIndex, itr);
			}
		}
	}

	template <typename Collection>
	void Table<Collection>::HandleValueChanged(const std::optional<Collection> &oldValue, const std::optional<Collection> &newValue)
	{
		// HACK: This is primarily to prevent a crash caused by bad code, but this may also be a decent optimization.
		if (oldValue == newValue)
			return;

		if (Utils::is_notnull(oldValue) and Utils::is_notnull(newValue))
			Replace(0, Utils::deref(oldValue), Utils::deref(newValue), boost::irange<size_t>(0, 0));
		else if (Utils::is_notnull(oldValue) and !Utils::is_notnull(newValue))
			Replace(0, Utils::deref(oldValue), Empty(), boost::irange<size_t>(0, 0));
		else if (!Utils::is_notnull(oldValue) and Utils::is_notnull(newValue))
			Replace(0, Empty(), Utils::deref(newValue), boost::irange<size_t>(0, 0));
		else
		{
			// Nothing needs to be done actually.
		}

		// Change collection changed handler.
		if (Utils::is_notnull(newValue))
			mCollectionChangedConnection = mAddCollectionChangedHandler(Utils::deref(newValue));
		else
			mCollectionChangedConnection.disconnect();
	}
}

#endif
