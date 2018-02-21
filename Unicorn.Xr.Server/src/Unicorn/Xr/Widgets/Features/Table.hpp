#ifndef Unicorn_Xr_Widgets_Features_Table_hpp
#define Unicorn_Xr_Widgets_Features_Table_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Feature.hpp"
#include "TableAttribute.hpp"
#include "TableEntry.hpp"
#include "detail/ObservableContainerTraits.hpp"

#include "Unicorn/Xr/Widgets/Containers/GridPanel.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	template <typename Collection>
	class Table :
		public Feature<Collection>
	{
		public:
			using CollectionDerefed = std::remove_reference_t<decltype(Utils::deref(std::declval<const Collection>()))>;
			using Iterator = std::decay_t<decltype(std::declval<CollectionDerefed>().cbegin())>;
			using Item = std::decay_t<decltype(*std::declval<Iterator>())>;

			template <typename... TCollectionChangedArgs>
			using AddCollectionChangedHandlerFunction =
				boost::signals2::connection(CollectionDerefed &, std::function<void(TCollectionChangedArgs...)>);

			Table();
			Table(const Utils::Text::utf8 &name);
			Table(const Utils::Text::utf8 &name, const Collection &collection);

			template <typename S>
			Table(std::shared_ptr<S> source);

			template <typename S>
			Table(const Utils::Text::utf8 &name, std::shared_ptr<S> source);

			template <typename S, typename AddCollectionChangedHandler>
			Table
			(
				const Utils::Text::utf8 &name, std::shared_ptr<S> source,
				AddCollectionChangedHandler &&addCollectionChangedHanlder
			);

			virtual ~Table() = default;

			template <typename SourceFactory, typename FeatureFactory>
			std::shared_ptr<TableAttribute<Iterator>> AddAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

			bool GetHeaderVisible() const;
			void SetHeaderVisible(bool headerVisible);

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

			std::shared_ptr<Containers::GridPanel> mGrid;

			std::vector<std::shared_ptr<TableEntry<Iterator>>> mEntries;
			std::vector<std::shared_ptr<TableAttribute<Iterator>>> mAttributes;
			Sources::WrapperSource<bool> mHeaderVisibleSource;

			std::function<boost::signals2::scoped_connection(CollectionDerefed &)> mAddCollectionChangedHandler;
			boost::signals2::scoped_connection mCollectionChangedConnection;

			std::shared_ptr<Widget> CreateCell(const std::shared_ptr<TableEntry<Iterator>> &entry, const std::shared_ptr<TableAttribute<Iterator>> &attribute);

			void AddHeader();
			void RemoveHeader();

			template <typename URemoved, typename UAdded, typename Invalidated>
			void Replace(size_t index, const URemoved &removed, const UAdded &added, const Invalidated &invalidated);

			template <typename URemoved, typename UAdded>
			void Replace(const URemoved &removed, const UAdded &added, bool iteratorsInvalided);

			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			virtual void HandleValueChanged(const std::optional<Collection> &oldValue, const std::optional<Collection> &newValue) override;
			void HandleHeaderVisibleChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue);
	};

	template <typename Collection>
	Table<Collection>::Table() :
		Table("Unnamed Table")
	{
	}

	template <typename Collection>
	Table<Collection>::Table(const Utils::Text::utf8 &name) :
		Table(name, std::make_shared<Sources::StorageSource<Collection>>())
	{
	}

	template <typename Collection>
	Table<Collection>::Table(const Utils::Text::utf8 &name, const Collection &collection) :
		Table(name, Sources::StorageSource<Collection>(collection))
	{
	}

	template <typename Collection>
	template <typename S>
	Table<Collection>::Table(std::shared_ptr<S> source) :
		Table(source)
	{
	}

	template <typename Collection>
	template <typename S>
	Table<Collection>::Table(const Utils::Text::utf8 &name, std::shared_ptr<S> source) :
		Table(name, source, detail::ObservableContainerTraits<CollectionDerefed>::ConnectChanged)
	{
	}

	template <typename Collection>
	template <typename S, typename AddCollectionChangedHandler>
	Table<Collection>::Table
	(
		const Utils::Text::utf8 &name,
		std::shared_ptr<S> source,
		AddCollectionChangedHandler &&addCollectionChangedHandler
	) :
		Feature<Collection>(name, source),
		mGrid(Feature<Collection>::AddChild(yield_shared(new Containers::GridPanel("Internal Grid Panel")))),
		mHeaderVisibleSource(true)
	{
		SetAddCollectionChangedHandler(std::forward<AddCollectionChangedHandler>(addCollectionChangedHandler));

		mGrid->AddMinimumSizeChangedHandler([this](auto &&o, auto &&n) { Feature<Collection>::SetMinimumSize(n); });
		mGrid->AddPreferredSizeChangedHandler([this](auto &&o, auto &&n) { Feature<Collection>::SetPreferredSize(n); });
		mGrid->AddMaximumSizeChangedHandler([this](auto &&o, auto &&n) { Feature<Collection>::SetMaximumSize(n); });

		AddHeader();

		auto valueOpt = Feature<Collection>::TryGetValue();

		if (valueOpt && Utils::is_notnull(*valueOpt))
			Replace(0, Empty(), Utils::deref(*valueOpt), boost::irange<size_t>(0, 0));

		// Add Collection Changed Handler
		if (valueOpt && Utils::is_notnull(*valueOpt))
			mCollectionChangedConnection = mAddCollectionChangedHandler(Utils::deref(*valueOpt));
	}

	template <typename Collection>
	template <typename SourceFactory, typename FeatureFactory>
	std::shared_ptr<TableAttribute<typename Table<Collection>::Iterator>> Table<Collection>::AddAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory)
	{
		auto attribute = yield_shared(new TableAttribute<Iterator>(name, std::forward<SourceFactory>(sourceFactory), std::forward<FeatureFactory>(featureFactory)));

		attribute->mIndex = mAttributes.size();
		mAttributes.emplace_back(attribute);

		auto index = attribute->mIndex;
		auto headerVisible = mHeaderVisibleSource.GetValue();

		if (headerVisible)
			mGrid->GetCells()[index][0] = attribute->mHeader;

		for (size_t entryIndex = 0; entryIndex < mEntries.size(); ++entryIndex)
			mGrid->GetCells()[index][entryIndex + (headerVisible ? 1 : 0)] = CreateCell(mEntries[entryIndex], attribute);

		return attribute;
	}

	template <typename Collection>
	bool Table<Collection>::GetHeaderVisible() const
	{
		return mHeaderVisibleSource.GetValue();
	}

	template <typename Collection>
	void Table<Collection>::SetHeaderVisible(bool headerVisible)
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
	std::shared_ptr<Widget> Table<Collection>::CreateCell(const std::shared_ptr<TableEntry<Iterator>> &entry, const std::shared_ptr<TableAttribute<Iterator>> &attribute)
	{
		return attribute->mWidgetFactory(entry->GetIterator());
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
		bool headerVisible = mHeaderVisibleSource.GetValue();
		const auto &derefed = Utils::deref(Feature<Collection>::GetValue());

		const size_t removedCount = removed.size();
		const size_t addedCount = std::distance(added.begin(), added.end());
		const ssize_t delta = addedCount - removedCount;

		// Remove Entries
		mEntries.erase(mEntries.begin() + index, mEntries.begin() + index + removedCount);

		// Update invalidated iterators.
		for (auto invalidatedIndex : invalidated)
		{
			auto itr = derefed.begin();
			std::advance(itr, invalidatedIndex);

			if (invalidatedIndex < index)
				mEntries.at(invalidatedIndex)->mIteratorSource.SetValue(itr);
			else if (index + addedCount <= invalidatedIndex)
				mEntries.at(invalidatedIndex - addedCount)->mIteratorSource.SetValue(itr);
		}

		// Update indexes.
		for (size_t i = index; i < mEntries.size(); ++i)
			mEntries[i]->mIndex = index + delta;

		// Shift grid cells.
		if (removedCount < addedCount)
		{
			for (size_t i = 0; i < delta; ++i)
				mGrid->GetCells().InsertPrimaryAisle(index + removedCount + (headerVisible ? 1 : 0));
		}
		else if (addedCount < removedCount)
		{
			for (size_t i = 0; i < -delta; ++i)
				mGrid->GetCells().RemovePrimaryAisle(index + (headerVisible ? 1 : 0));
		}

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

			auto entry = yield_shared(new TableEntry<Iterator>(itr, i, duplicateIndex));
			mEntries.emplace(mEntries.begin() + i, entry);

			for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
				mGrid->GetCells()[attributeIndex][i + (headerVisible ? 1 : 0)] = CreateCell(entry, mAttributes[attributeIndex]);

			++itr;
		}
	}
	template <typename Collection>
	template <typename Removed, typename Added>
	void Table<Collection>::Replace(const Removed &removed, const Added &added, bool iteratorsInvalidated)
	{
		bool headerVisible = mHeaderVisibleSource.GetValue();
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
				mEntries.erase(mEntries.begin() + i);
				mGrid->GetCells().RemovePrimaryAisle(i + (headerVisible ? 1 : 0));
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
				auto entry = yield_shared(new TableEntry<Iterator>(itr, entryIndex, duplicateIndex));
				mEntries.emplace_back(entry);

				for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
					mGrid->GetCells()[attributeIndex][entryIndex + (headerVisible ? 1 : 0)] = CreateCell(entry, mAttributes[attributeIndex]);
			}
		}
	}

	template <typename Collection>
	void Table<Collection>::AddHeader()
	{
		mGrid->GetCells().InsertPrimaryAisle(0);

		for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
			mGrid->GetCells()[attributeIndex][0] = mAttributes[attributeIndex]->mHeader;
	}

	template <typename Collection>
	void Table<Collection>::RemoveHeader()
	{
		mGrid->GetCells().RemovePrimaryAisle(0);
	}

	template <typename Collection>
	void Table<Collection>::HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize)
	{
		mGrid->SetSize(newSize);
	}

	template <typename Collection>
	void Table<Collection>::HandleValueChanged(const std::optional<Collection> &oldValue, const std::optional<Collection> &newValue)
	{
		if (!oldValue || !newValue)
			throw std::logic_error("Table only supports sources that have a specified old and new value (nullptrs are OK).");

		const auto &oldValueVal = *oldValue;
		const auto &newValueVal = *newValue;

		if (Utils::is_notnull(oldValueVal) && Utils::is_notnull(newValueVal))
			Replace(0, Utils::deref(oldValueVal), Utils::deref(newValueVal), boost::irange<size_t>(0, 0));
		else if (Utils::is_notnull(oldValueVal) && !Utils::is_notnull(newValueVal))
			Replace(0, Utils::deref(oldValueVal), Empty(), boost::irange<size_t>(0, 0));
		else if (!Utils::is_notnull(oldValueVal) && Utils::is_notnull(newValueVal))
			Replace(0, Empty(), Utils::deref(newValueVal), boost::irange<size_t>(0, 0));
		else
		{
			// Nothing needs to be done actually.
		}

		// Change collection changed handler.
		if (Utils::is_notnull(newValueVal))
			mCollectionChangedConnection = mAddCollectionChangedHandler(Utils::deref(newValueVal));
		else
			mCollectionChangedConnection.disconnect();
	}

	template <typename Collection>
	void Table<Collection>::HandleHeaderVisibleChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue)
	{
		if (!*oldValue && *newValue)
			AddHeader();
		else if (*oldValue && !*newValue)
			RemoveHeader();
	}
}
}
}
}

#endif
