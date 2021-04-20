#ifndef Kros_XrUi_Widgets_Features_Table_hpp
#define Kros_XrUi_Widgets_Features_Table_hpp

#include <algorithm>
#include <Kros/Utils/deref.hpp>

#include "Feature.hpp"
#include "TableAttribute.hpp"
#include "TableEntry.hpp"
#include "detail/TableHeader.hpp"
#include "detail/ObservableContainerTraits.hpp"

#include "Kros/XrUi/Widgets/Containers/LinearContainer.hpp"

namespace Kros::XrUi::Widgets::Features
{
	/*!
		\brief A table Feature that binds to a immutable or mutable collection.
		
		\tparam Collection The collection type.
	*/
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
			TableAttribute<Iterator> *AddAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory);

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
			
			struct AttributeInfo
			{
				std::unique_ptr<TableAttribute<Iterator>> Attribute;
				boost::signals2::scoped_connection PoseChangedConnection;
				boost::signals2::scoped_connection SizeChangedConnection;
				
				AttributeInfo
				(
					std::unique_ptr<TableAttribute<Iterator>> attribute,
					boost::signals2::scoped_connection poseChangedConnection,
					boost::signals2::scoped_connection sizeChangedConnection
				);
			};

			std::unique_ptr<Containers::LinearContainer> mPrimaryPanel;
			std::unique_ptr<Containers::LinearContainer> mEntriesPanel;
			std::unique_ptr<Containers::LinearContainer> mAttributesPanel;
			// TODO: std::unique_ptr<Containers::FreeformSpace> mCellSpace;

			std::unique_ptr<detail::TableHeader<Iterator>> mHeader;
			std::vector<std::unique_ptr<TableEntry<Iterator>>> mEntries;
			std::vector<AttributeInfo> mAttributes;
			Sources::WrapperSource<bool> mHeaderVisibleSource;

			std::function<boost::signals2::scoped_connection(CollectionDerefed &)> mAddCollectionChangedHandler;
			boost::signals2::scoped_connection mCollectionChangedConnection;

			boost::signals2::scoped_connection mPrimaryPanelSizeConstraintsChangedConnection;
			boost::signals2::scoped_connection mAttributesPanelSizeConstraintsChangedConnection;

			TableEntry<Iterator> *CreateEntry(size_t index, size_t duplicateIndex, const Iterator &itr);
			Widget *CreateEntryCell(TableEntry<Iterator> *entry, TableAttribute<Iterator> *attribute);
			void UpdateEntryCell(TableEntry<Iterator> *entry, TableAttribute<Iterator> *attribute);
			void UpdateHeaderCell(TableAttribute<Iterator> *attribute);

			template <typename URemoved, typename UAdded, typename Invalidated>
			void Replace(size_t index, const URemoved &removed, const UAdded &added, const Invalidated &invalidated);

			template <typename URemoved, typename UAdded>
			void Replace(const URemoved &removed, const UAdded &added, bool iteratorsInvalided);
			
			Geometry::BoxThickness GetEntriesTotalSpacing() const;
			boost::qvm::vec<Geometry::Length, 3> GetEntriesPositionDelta() const;

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleValueChanged(const std::optional<Collection> &oldValue, const std::optional<Collection> &newValue) override;

			void HandleAttributePoseChanged(TableAttribute<Iterator> *attribute, const Pose &oldPose, const Pose &newPose);
			void HandleAttributeArrangementSizeChanged(TableAttribute<Iterator> *attribute, const Geometry::Size &oldSize, const Geometry::Size &newSize);
			void HandleHeaderVisibleChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue);

			void UpdatePanelArrangement();
			void UpdateAttributeSizeConstraints(TableAttribute<Iterator> *attribute);
			void UpdateEntriesSizeConstraints();
			void UpdateSizeConstraints();
	};

	template <typename Collection>
	Table<Collection>::AttributeInfo::AttributeInfo
	(
		std::unique_ptr<TableAttribute<Iterator>> attribute,
		boost::signals2::scoped_connection poseChangedConnection,
		boost::signals2::scoped_connection sizeChangedConnection
	) :
		Attribute(std::move(attribute)),
		PoseChangedConnection(std::move(poseChangedConnection)),
		SizeChangedConnection(std::move(sizeChangedConnection))
	{
	}
	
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
		mPrimaryPanel
		(
			Feature<Collection>::AddChildUnowned
			(
				std::make_unique<Containers::LinearContainer>
				(
					"Header and Entries",
					Styling::DirectionSpec::NextLine
				)
			)
		),
		mEntriesPanel
		(
			mPrimaryPanel->AddWidgetUnowned
			(
				std::make_unique<Containers::LinearContainer>
				(
					"Entries",
					Styling::DirectionSpec::NextLine
				)
			)
		),
		mAttributesPanel
		(
			Feature<Collection>::AddChildUnowned
			(
				std::make_unique<Containers::LinearContainer>
				(
					"Attributes",
					Styling::DirectionSpec::Next
				)
			)
		),
		mHeader
		(
			mPrimaryPanel->AddWidgetUnowned
			(
				std::unique_ptr<detail::TableHeader<Iterator>>(new detail::TableHeader<Iterator>()),
				0
			)
		),
		mHeaderVisibleSource(true)
	{
		// TODO: Have Entries panel be a pseudo-element of Table that can be customized from a Stylesheet?
		mEntriesPanel->SetSpecifiedStyle
		(
			{
				Styling::LayoutStyleSpec
				{
					Styling::LogicalSizeSpec { Styling::SizeLengthContainerRatio(1), Styling::SizeLengthContainerRatio(1) }
				}
			}
		);

		SetAddCollectionChangedHandler(std::forward<AddCollectionChangedHandler>(addCollectionChangedHandler));

		mPrimaryPanelSizeConstraintsChangedConnection = mPrimaryPanel->AddSizeConstraintsChangedHandler([this](auto &&o, auto &&n) { UpdateSizeConstraints(); });

		mEntriesPanel->SetAllowUserArrangement(true);
		
		/* TODO: Replace with handling for inner positions changing?
		mEntriesPanel->AddDefaultMarginChangedHandler([this](auto o, auto n){ UpdatePanelArrangement(); });
		mEntriesPanel->AddDefaultPaddingChangedHandler([this](auto o, auto n){ UpdatePanelArrangement(); });
		mEntriesPanel->AddDefaultFramePaddingChangedHandler([this](auto o, auto n){ UpdatePanelArrangement(); });
		*/

		mAttributesPanelSizeConstraintsChangedConnection = mAttributesPanel->AddSizeConstraintsChangedHandler([this](auto &&o, auto &&n) { UpdateSizeConstraints(); });
		mAttributesPanel->SetAllowUserArrangement(true);

		mHeader->mCellSizeConstraintsChanged.connect
		(
			[this](auto &&attribute)
			{
				UpdateAttributeSizeConstraints(attribute);
			}
		);
		
		mHeaderVisibleSource.AddValueChangedHandler([this](auto o, auto n) { HandleHeaderVisibleChanged(o, n); });
		
		auto valueOpt = Feature<Collection>::TryGetValue();

		if (valueOpt && Utils::is_notnull(*valueOpt))
			Replace(0, Empty(), Utils::deref(*valueOpt), boost::irange<size_t>(0, 0));

		// Add Collection Changed Handler
		if (valueOpt && Utils::is_notnull(*valueOpt))
			mCollectionChangedConnection = mAddCollectionChangedHandler(Utils::deref(*valueOpt));
	}

	template <typename Collection>
	template <typename SourceFactory, typename FeatureFactory>
	TableAttribute<typename Table<Collection>::Iterator> *Table<Collection>::AddAttribute(const Utils::Text::utf8 &name, SourceFactory &&sourceFactory, FeatureFactory &&featureFactory)
	{
		std::unique_ptr<TableAttribute<Iterator>> attributeUPtr
		(
			new TableAttribute<Iterator>(name, std::forward<SourceFactory>(sourceFactory), std::forward<FeatureFactory>(featureFactory))
		);
		auto attribute = attributeUPtr.get();

		const auto index = mAttributes.size();
		attribute->mIndex = index;
		
		mAttributesPanel->AddWidget(attribute, index);
		
		const auto headerCell = attribute->mHeader.get();
		mHeader->AddCell(attribute, headerCell);
		
		mAttributes.emplace_back
		(
			move(attributeUPtr),
			// TODO: Should be Arrangement Pose and Size, not regular Pose and Size
			attribute->AddPoseChangedHandler
			(
				[this, attribute](auto &&o, auto &&n)
				{
					HandleAttributePoseChanged(attribute, o, n);
				}
			),
			attribute->AddSizeChangedHandler
			(
				[this, attribute](auto &&o, auto &&n)
				{
					HandleAttributeArrangementSizeChanged(attribute, o, n);
				}
			)
		);
		
		for (auto &&entry : mEntries)
			CreateEntryCell(entry.get(), attribute);

		UpdateAttributeSizeConstraints(attribute);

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
	TableEntry<typename Table<Collection>::Iterator> *Table<Collection>::CreateEntry(size_t index, size_t duplicateIndex, const Iterator &itr)
	{
		auto entryUPtr = std::unique_ptr<TableEntry<Iterator>>(new TableEntry<Iterator>(itr, index, duplicateIndex));
		const auto entry = entryUPtr.get();

		mEntries.insert(mEntries.begin() + index, move(entryUPtr));
		mEntriesPanel->AddWidget(entry, index);

		entry->mCellSizeConstraintsChanged.connect
		(
			[this, entry](auto &&attribute)
			{
				UpdateAttributeSizeConstraints(attribute);
			}
		);

		for (auto &&attribute : mAttributes)
			CreateEntryCell(entry, attribute.Attribute.get());

		return entry;
	}

	template <typename Collection>
	Widget *Table<Collection>::CreateEntryCell(TableEntry<Iterator> *entry, TableAttribute<Iterator> *attribute)
	{
		auto cellUPtr = attribute->mWidgetFactory(entry->GetIterator());
		const auto cell = cellUPtr.get();
		entry->AddCell(attribute, move(cellUPtr));

		UpdateEntryCell(entry, attribute);
		return cell;
	}

	template <typename Collection>
	void Table<Collection>::UpdateEntryCell(TableEntry<Iterator> *entry, TableAttribute<Iterator> *attribute)
	{
		const auto &flow = Feature<Collection>::GetEffectiveFlow();
		const auto dirP = flow.GetPrimaryDirection();
		const auto axisP = dirP.Axis;
		const auto axisS = flow.GetSecondaryAxis();
		
		const auto attributeRelativePosition =
			axisP(mAttributesPanel->GetPosition()) + dirP.dot(attribute->GetPosition());
		const auto entryThickness =
			axisS(entry->GetSize());
		const auto attributeThickness =
			axisP(attribute->GetSize());

		if (entry->mCellInfos.count(attribute))
		{
			const auto &cell = entry->mCellInfos.at(attribute).Cell;
			
			boost::qvm::vec<Geometry::Length, 3> cellPosition = boost::qvm::zero_vec<Geometry::Length, 3>();
			axisP(cellPosition) = attributeRelativePosition - axisP(mEntriesPanel->GetPosition()) - axisP(entry->GetPosition());
			cell->SetPosition(cellPosition);

			// TODO: Put cells in grid.
			auto cellSize = cell->GetPreferredSize();
			axisP(cellSize) = attributeThickness;
			axisS(cellSize) = entryThickness;
			cell->SetSpecifiedSize(cellSize);
		}
	}

	template <typename Collection>
	void Table<Collection>::UpdateHeaderCell(TableAttribute<Iterator> *attribute)
	{
		const auto &flow = Feature<Collection>::GetEffectiveFlow();
		const auto dirP = flow.GetPrimaryDirection();
		const auto axisP = dirP.Axis;
		const auto axisS = flow.GetSecondaryAxis();
		
		const auto attributeRelativePosition =
			axisP(mAttributesPanel->GetPosition()) + dirP.dot(attribute->GetPosition());
		const auto attributeThickness =
			axisP(mAttributesPanel->GetArrangementSize(attribute));

		if (mHeader->mCellInfos.count(attribute))
		{
			const auto cell = mHeader->mCellInfos.at(attribute).Cell;

			boost::qvm::vec<Geometry::Length, 3> cellPosition = boost::qvm::zero_vec<Geometry::Length, 3>();
			axisP(cellPosition) = attributeRelativePosition - axisP(mHeader->GetPosition());
			cell->SetPosition(cellPosition);

			// TODO: Place cells in grid container.
			auto cellSize = cell->GetPreferredSize();
			axisP(cellSize) = attributeThickness;
			axisS(cellSize) = axisS(mHeader->GetSize());
			cell->SetSpecifiedSize(cellSize);
		}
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
		mEntries.erase(mEntries.begin() + index, mEntries.begin() + index + removedCount);
		for (auto i = index; i < index + removedCount; ++i)
			mEntriesPanel->RemoveWidget(i);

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

		for (auto &&attribute : mAttributes)
			UpdateAttributeSizeConstraints(attribute.Attribute.get());
	}
	template <typename Collection>
	template <typename Removed, typename Added>
	void Table<Collection>::Replace(const Removed &removed, const Added &added, bool iteratorsInvalidated)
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

		for (auto &&attribute : mAttributes)
			UpdateAttributeSizeConstraints(attribute);
	}

	template <typename Collection>
	void Table<Collection>::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
	{
		// TODO: Update stuff?
		
		UpdatePanelArrangement();
	}

	template <typename Collection>
	void Table<Collection>::HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize)
	{
		UpdatePanelArrangement();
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

	template <typename Collection>
	void Table<Collection>::HandleAttributePoseChanged(TableAttribute<Iterator> *attribute, const Pose &oldPose, const Pose &newPose)
	{
		UpdateHeaderCell(attribute);

		for (auto &&entry : mEntries)
			UpdateEntryCell(entry.get(), attribute);
	}

	template <typename Collection>
	void Table<Collection>::HandleAttributeArrangementSizeChanged
	(
		TableAttribute<Iterator> *attribute,
		const Geometry::Size &oldSize, const Geometry::Size &newSize
	)
	{
		UpdateHeaderCell(attribute);

		for (auto &&entry : mEntries)
			UpdateEntryCell(entry.get(), attribute);
	}

	template <typename Collection>
	void Table<Collection>::HandleHeaderVisibleChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue)
	{
		if (newValue)
		{
			if (*newValue)
			{
				if (!mPrimaryPanel->ContainsWidget(mHeader.get()))
					mPrimaryPanel->AddWidget(mHeader.get(), 0);
			}
			else if (!*newValue)
				mPrimaryPanel->RemoveWidget(mHeader.get());
			
			for (const auto &attribute : mAttributes)
				UpdateAttributeSizeConstraints(attribute.Attribute.get());
		}
	}
	
	template <typename Collection>
	Geometry::BoxThickness Table<Collection>::GetEntriesTotalSpacing() const
	{
		// TODO: This function is probably slow and wrong.
		// TODO: The entire way Table compensates for container padding is probably wrong.
		
		Geometry::BoxThickness result = Geometry::BoxThickness(Geometry::Length::from_value(0));
		
		for (const auto &widget : mEntriesPanel->GetWidgets())
			result += widget->GetEffectiveStyle().Layout.Padding;
		
		return result;
	}
	
	template <typename Collection>
	boost::qvm::vec<Geometry::Length, 3> Table<Collection>::GetEntriesPositionDelta() const
	{
		return GetEntriesTotalSpacing().GetCenterDelta();
	}

	template <typename Collection>
	void Table<Collection>::UpdatePanelArrangement()
	{
		const auto size = Widget::GetSize();
		
		boost::qvm::vec<Geometry::Length, 3> attributesPanelSize = mAttributesPanel->GetPreferredSize();
		const auto attributesPanelDepth = Z(attributesPanelSize);
		
		boost::qvm::vec<Geometry::Length, 3> attributesPanelPositionOffset;
		XY(attributesPanelPositionOffset) = XY(GetEntriesPositionDelta())/2;
		Z(attributesPanelPositionOffset) = (-Z(size) + attributesPanelDepth)/2;
		
		// TODO: If the Attributes Container has different margin and padding from Entries Container (which it does, this will probably be wrong.
		XY(attributesPanelSize) -= XY(attributesPanelPositionOffset);
		
		// TODO: Don't use SetSpecifiedSize for Primary and Attributes panels.

		boost::qvm::vec<Geometry::Length, 3> primaryPanelSize = size;
		Z(primaryPanelSize) -= attributesPanelDepth/2;
		mPrimaryPanel->SetSpecifiedSize(primaryPanelSize);
		mPrimaryPanel->SetPose(Pose(0, 0, (Z(size) - Z(mPrimaryPanel->GetSize()))/2));
		
		mAttributesPanel->SetSpecifiedSize(attributesPanelSize);
		mAttributesPanel->SetPose(attributesPanelPositionOffset);
	}
	
	template <typename Collection>
	void Table<Collection>::UpdateAttributeSizeConstraints(TableAttribute<Iterator> *attribute)
	{
		constexpr auto infLength =
			Geometry::Length::from_value(std::numeric_limits<double>::infinity());

		const auto &flow = Feature<Collection>::GetEffectiveFlow();
		const auto axisP = flow.GetPrimaryAxis();
		const auto axisS = flow.GetSecondaryAxis();
		const auto axisT = flow.GetTertiaryAxis();

		boost::qvm::vec<Geometry::Length, 3> minimumSize = boost::qvm::zero_vec<Geometry::Length, 3>();
		boost::qvm::vec<Geometry::Length, 3> preferredSize = boost::qvm::zero_vec<Geometry::Length, 3>();

		if (mPrimaryPanel->ContainsWidget(mHeader.get()))
		{
			const auto &cell = mHeader->mCellInfos.at(attribute).Cell;
			const auto &cellMinimumSize = cell->GetMinimumSize();
			const auto &cellPreferredSize = cell->GetPreferredSize();

			axisP(minimumSize) = std::max(axisP(minimumSize), axisP(cellMinimumSize));
			axisP(preferredSize) = std::max(axisP(preferredSize), axisP(cellPreferredSize));
			axisS(minimumSize) += axisS(cellMinimumSize);
			axisS(preferredSize) += axisS(cellPreferredSize);
			axisT(minimumSize) = std::max(axisT(minimumSize), axisT(cellMinimumSize));
			axisT(preferredSize) = std::max(axisT(preferredSize), axisT(cellPreferredSize));
		}
		
		for (auto &&entry : mEntries)
		{
			const auto &cell = entry->mCellInfos.at(attribute).Cell;
			const auto &cellMinimumSize = cell->GetMinimumSize();
			const auto &cellPreferredSize = cell->GetPreferredSize();

			axisP(minimumSize) = std::max(axisP(minimumSize), axisP(cellMinimumSize));
			axisP(preferredSize) = std::max(axisP(preferredSize), axisP(cellPreferredSize));
			axisS(minimumSize) += axisS(cellMinimumSize);
			axisS(preferredSize) += axisS(cellPreferredSize);
			axisT(minimumSize) = std::max(axisT(minimumSize), axisT(cellMinimumSize));
			axisT(preferredSize) = std::max(axisT(preferredSize), axisT(cellPreferredSize));
		}

		attribute->SetSizeConstraints(SizeConstraints(minimumSize, preferredSize, { infLength, infLength, infLength }));
	}

	template <typename Collection>
	void Table<Collection>::UpdateSizeConstraints()
	{
		const auto entriesSizeDelta = GetEntriesTotalSpacing().GetSizeDelta();
		
		SizeConstraints sizeConstraints;

		{
			const auto primaryMinimumSize = mPrimaryPanel->GetMinimumSize();
			const auto attributesMinimumSize = mAttributesPanel->GetMinimumSize();
			Geometry::Size minimumSize;
			X(minimumSize) = std::max(X(primaryMinimumSize), X(attributesMinimumSize) + X(entriesSizeDelta));
			Y(minimumSize) = std::max(Y(primaryMinimumSize), Y(attributesMinimumSize) + Y(entriesSizeDelta));
			Z(minimumSize) =
				std::max
				(
					Z(primaryMinimumSize) + Z(attributesMinimumSize)/2,
					Z(attributesMinimumSize)
				);

			sizeConstraints.Minimum = minimumSize;
		}

		{
			const auto primaryPreferredSize = mPrimaryPanel->GetPreferredSize();
			const auto attributesPreferredSize = mAttributesPanel->GetPreferredSize();
			Geometry::Size preferredSize;
			X(preferredSize) = std::max(X(primaryPreferredSize), X(attributesPreferredSize) + X(entriesSizeDelta));
			Y(preferredSize) = std::max(Y(primaryPreferredSize), Y(attributesPreferredSize) + Y(entriesSizeDelta));
			Z(preferredSize) =
				std::max
				(
					Z(primaryPreferredSize) + Z(attributesPreferredSize)/2,
					Z(attributesPreferredSize)
				);

			sizeConstraints.Preferred = preferredSize;
		}

		constexpr auto infLength =
			Geometry::Length::from_value(std::numeric_limits<double>::infinity());
		sizeConstraints.Maximum = { infLength, infLength, infLength };

		Feature<Collection>::SetSizeConstraints(sizeConstraints);
	}
}

#endif
