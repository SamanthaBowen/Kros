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
	template
	<
		typename TCollection,
		typename TItem =
			std::remove_const_t
			<
				std::remove_reference_t<decltype(*Utils::deref(std::declval<TCollection>()).begin())>
			>
	>
	class Table :
		public Feature<TCollection>
	{
		public:
			using CollectionDerefed = std::remove_reference_t<decltype(Utils::deref(std::declval<const TCollection>()))>;

			template <typename... TCollectionChangedArgs>
			using AddCollectionChangedHandlerFunction =
				boost::signals2::connection(CollectionDerefed &, std::function<void(TCollectionChangedArgs...)>);

			Table();
			Table(const Utils::Text::utf8 &name);
			Table(const Utils::Text::utf8 &name, const TCollection &collection);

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
			std::shared_ptr<TableAttribute<TItem>> AddAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

			bool GetHeaderVisible() const;
			void SetHeaderVisible(bool headerVisible);

			template <typename... TCollectionChangedArgs>
			void SetAddCollectionChangedHandler(std::function<AddCollectionChangedHandlerFunction<TCollectionChangedArgs...>> addCollectionChangedHandler);

			template <typename... TCollectionChangedArgs>
			void SetAddCollectionChangedHandler(boost::signals2::connection (&func)(CollectionDerefed &, std::function<void(TCollectionChangedArgs...)>));

			template <typename... TCollectionChangedArgs>
			void SetAddCollectionChangedHandler(boost::signals2::connection (CollectionDerefed::*func)(std::function<void(TCollectionChangedArgs...)>));
		private:
			std::shared_ptr<Containers::GridPanel> mGrid;

			std::vector<std::shared_ptr<TableEntry<TItem>>> mEntries;
			std::vector<std::shared_ptr<TableAttribute<TItem>>> mAttributes;
			Sources::WrapperSource<bool> mHeaderVisibleSource;

			std::function<boost::signals2::scoped_connection(CollectionDerefed &)> mAddCollectionChangedHandler;
			boost::signals2::scoped_connection mCollectionChangedConnection;

			std::shared_ptr<Widget> CreateCell(const std::shared_ptr<TableEntry<TItem>> &entry, const std::shared_ptr<TableAttribute<TItem>> &attribute);

			void AddHeader();
			void RemoveHeader();

			template <typename URemoved, typename UAdded>
			void Replace(size_t index, const URemoved &removed, const UAdded &added);

			template <typename URemoved, typename UAdded>
			void Replace(const URemoved &removed, const UAdded &added);

			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			virtual void HandleValueChanged(const std::optional<TCollection> &oldValue, const std::optional<TCollection> &newValue) override;
			void HandleHeaderVisibleChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue);
	};

	template <typename TCollection, typename TItem>
	Table<TCollection, TItem>::Table() :
		Table("Unnamed Table")
	{
	}

	template <typename TCollection, typename TItem>
	Table<TCollection, TItem>::Table(const Utils::Text::utf8 &name) :
		Table(name, std::make_shared<Sources::StorageSource<TCollection>>())
	{
	}

	template <typename TCollection, typename TItem>
	Table<TCollection, TItem>::Table(const Utils::Text::utf8 &name, const TCollection &collection) :
		Table(name, Sources::StorageSource<TCollection>(collection))
	{
	}

	template <typename TCollection, typename TItem>
	template <typename S>
	Table<TCollection, TItem>::Table(std::shared_ptr<S> source) :
		Table(source)
	{
	}

	template <typename TCollection, typename TItem>
	template <typename S>
	Table<TCollection, TItem>::Table(const Utils::Text::utf8 &name, std::shared_ptr<S> source) :
		Table(name, source, detail::ObservableContainerTraits<CollectionDerefed>::ConnectChanged)
	{
	}

	template <typename TCollection, typename TItem>
	template <typename S, typename AddCollectionChangedHandler>
	Table<TCollection, TItem>::Table
	(
		const Utils::Text::utf8 &name,
		std::shared_ptr<S> source,
		AddCollectionChangedHandler &&addCollectionChangedHandler
	) :
		Feature<TCollection>(name, source),
		mGrid(Feature<TCollection>::AddChild(yield_shared(new Containers::GridPanel("Internal Grid Panel")))),
		mHeaderVisibleSource(true)
	{
		SetAddCollectionChangedHandler(std::forward<AddCollectionChangedHandler>(addCollectionChangedHandler));

		mGrid->AddMinimumSizeChangedHandler([this](auto &&o, auto &&n) { Feature<TCollection>::SetMinimumSize(n); });
		mGrid->AddPreferredSizeChangedHandler([this](auto &&o, auto &&n) { Feature<TCollection>::SetPreferredSize(n); });
		mGrid->AddMaximumSizeChangedHandler([this](auto &&o, auto &&n) { Feature<TCollection>::SetMaximumSize(n); });

		AddHeader();

		auto valueOpt = Feature<TCollection>::TryGetValue();

		if (valueOpt && Utils::is_notnull(*valueOpt))
			Replace(0, std::array<TItem, 0>{}, Utils::deref(*valueOpt));

		// Add Collection Changed Handler
		if (valueOpt && Utils::is_notnull(*valueOpt))
			mCollectionChangedConnection = mAddCollectionChangedHandler(Utils::deref(*valueOpt));
	}

	template <typename TCollection, typename TItem>
	template <typename SourceFactory, typename FeatureFactory>
	std::shared_ptr<TableAttribute<TItem>> Table<TCollection, TItem>::AddAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory)
	{
		auto attribute = yield_shared(new TableAttribute<TItem>(name, std::forward<SourceFactory>(sourceFactory), std::forward<FeatureFactory>(featureFactory)));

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

	template <typename TCollection, typename TItem>
	bool Table<TCollection, TItem>::GetHeaderVisible() const
	{
		return mHeaderVisibleSource.GetValue();
	}

	template <typename TCollection, typename TItem>
	void Table<TCollection, TItem>::SetHeaderVisible(bool headerVisible)
	{
		mHeaderVisibleSource.SetValue(headerVisible);
	}

	template <typename TCollection, typename TItem>
	template <typename... TCollectionChangedArgs>
	void Table<TCollection, TItem>::SetAddCollectionChangedHandler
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

	template <typename TCollection, typename TItem>
	template <typename... TCollectionChangedArgs>
	void Table<TCollection, TItem>::SetAddCollectionChangedHandler(boost::signals2::connection (&func)(CollectionDerefed &, std::function<void(TCollectionChangedArgs...)>))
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

	template <typename TCollection, typename TItem>
	template <typename... TCollectionChangedArgs>
	void Table<TCollection, TItem>::SetAddCollectionChangedHandler(boost::signals2::connection (CollectionDerefed::*func)(std::function<void(TCollectionChangedArgs...)>))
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

	template <typename TCollection, typename TItem>
	std::shared_ptr<Widget> Table<TCollection, TItem>::CreateCell(const std::shared_ptr<TableEntry<TItem>> &entry, const std::shared_ptr<TableAttribute<TItem>> &attribute)
	{
		return attribute->mWidgetFactory(entry->GetValue());
	}

	template <typename TCollection, typename TItem>
	template <typename URemoved, typename UAdded>
	void Table<TCollection, TItem>::Replace(size_t index, const URemoved &removed, const UAdded &added)
	{
		bool headerVisible = mHeaderVisibleSource.GetValue();

		const size_t removedCount = removed.size();
		const size_t addedCount = added.size();
		const ssize_t delta = addedCount - removedCount;

		mEntries.erase(mEntries.begin() + index, mEntries.begin() + index + removedCount);

		for (size_t i = index; i < mEntries.size(); ++i)
			mEntries[i]->SetIndex(index + delta);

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

		auto itr = added.begin();
		for (size_t i = index; i < index + addedCount; ++i)
		{
			auto entry = yield_shared(new TableEntry<TItem>(*itr, i));
			mEntries.emplace(mEntries.begin() + i, entry);

			for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
				mGrid->GetCells()[attributeIndex][i + (headerVisible ? 1 : 0)] = CreateCell(entry, mAttributes[attributeIndex]);

			++itr;
		}
	}
	template <typename TCollection, typename TItem>
	template <typename URemoved, typename UAdded>
	void Table<TCollection, TItem>::Replace(const URemoved &removed, const UAdded &added)
	{
		bool headerVisible = mHeaderVisibleSource.GetValue();

		URemoved itemsToRemove = removed;

		for (size_t i = 0; i < mEntries.size(); /*conditionally increment*/)
		{
			if (itemsToRemove.count(mEntries[i]->GetValue()) > 0)
			{
				auto entry = mEntries[i];
				mEntries.erase(mEntries.begin() + i);
				mGrid->GetCells().RemovePrimaryAisle(i + (headerVisible ? 1 : 0));
				itemsToRemove.erase(entry->GetValue());
			}
			else
			{
				mEntries[i]->SetIndex(i);
				++i;
			}
		}

		for (auto &&itemToAdd : added)
		{
			const auto entryIndex = mEntries.size();
			auto entry = yield_shared(new TableEntry<TItem>(itemToAdd, entryIndex));
			mEntries.emplace_back(entry);

			for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
				mGrid->GetCells()[attributeIndex][entryIndex + (headerVisible ? 1 : 0)] = CreateCell(entry, mAttributes[attributeIndex]);
		}
	}

	template <typename TCollection, typename TItem>
	void Table<TCollection, TItem>::AddHeader()
	{
		mGrid->GetCells().InsertPrimaryAisle(0);

		for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
			mGrid->GetCells()[attributeIndex][0] = mAttributes[attributeIndex]->mHeader;
	}

	template <typename TCollection, typename TItem>
	void Table<TCollection, TItem>::RemoveHeader()
	{
		mGrid->GetCells().RemovePrimaryAisle(0);
	}

	template <typename TCollection, typename TItem>
	void Table<TCollection, TItem>::HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize)
	{
		mGrid->SetSize(newSize);
	}

	template <typename TCollection, typename TItem>
	void Table<TCollection, TItem>::HandleValueChanged(const std::optional<TCollection> &oldValue, const std::optional<TCollection> &newValue)
	{
		if (!oldValue || !newValue)
			throw std::logic_error("Table only supports sources that have a specified old and new value (nullptrs are OK).");

		const auto &oldValueVal = *oldValue;
		const auto &newValueVal = *newValue;

		if (Utils::is_notnull(oldValueVal) && Utils::is_notnull(newValueVal))
			Replace(0, Utils::deref(oldValueVal), Utils::deref(newValueVal));
		else if (Utils::is_notnull(oldValueVal) && !Utils::is_notnull(newValueVal))
			Replace(0, Utils::deref(oldValueVal), std::array<TItem, 0>{});
		else if (!Utils::is_notnull(oldValueVal) && Utils::is_notnull(newValueVal))
			Replace(0, std::array<TItem, 0>{}, Utils::deref(newValueVal));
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

	template <typename TCollection, typename TItem>
	void Table<TCollection, TItem>::HandleHeaderVisibleChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue)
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
