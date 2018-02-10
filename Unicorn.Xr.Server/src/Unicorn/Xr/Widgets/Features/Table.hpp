#ifndef Unicorn_Xr_Widgets_Features_Table_hpp
#define Unicorn_Xr_Widgets_Features_Table_hpp

#include <Unicorn/Utils/deref.hpp>

#include "Feature.hpp"
#include "TableAttribute.hpp"
#include "TableEntry.hpp"

#include "Unicorn/Xr/Widgets/Containers/GridPanel.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	template <typename TCollection, typename TItem = decltype(*Utils::deref(std::declval<TCollection>()).begin())>
	class Table :
		public Feature<TCollection>
	{
		public:
			Table();
			Table(const Utils::Text::utf8 &name);
			Table(const Utils::Text::utf8 &name, const TCollection &collection);

			template <typename U>
			Table(std::shared_ptr<Sources::Source<U>> source);

			template <typename U>
			Table(const Utils::Text::utf8 &name, std::shared_ptr<Sources::Source<U>> source);

			virtual ~Table() = default;
		private:
			std::shared_ptr<Containers::GridPanel> mGrid;

			std::vector<std::shared_ptr<TableEntry<TItem>>> mEntries;
			std::vector<std::shared_ptr<TableAttribute<TItem>>> mAttributes;
			Sources::WrapperSource<bool> mShowAttributeHeaderSource;

			virtual void HandleValueChanged(const std::optional<TCollection> &oldValue, const std::optional<TCollection> &newValue) override;
	};

	template <typename TCollection, typename TItem>
	Table<TCollection, TItem>::Table() :
		Table("Unnamed Table")
	{
	}

	template <typename TCollection, typename TItem>
	Table<TCollection, TItem>::Table(const Utils::Text::utf8 &name) :
		Table(name, std::shared_ptr<Sources::Source<TCollection>>(nullptr))
	{
	}

	template <typename TCollection, typename TItem>
	Table<TCollection, TItem>::Table(const Utils::Text::utf8 &name, const TCollection &collection) :
		Table(name, Sources::StorageSource<TCollection>(collection))
	{
	}

	template <typename TCollection, typename TItem>
	template <typename U>
	Table<TCollection, TItem>::Table(std::shared_ptr<Sources::Source<U>> source) :
		Table(source)
	{
	}

	template <typename TCollection, typename TItem>
	template <typename U>
	Table<TCollection, TItem>::Table(const Utils::Text::utf8 &name, std::shared_ptr<Sources::Source<U>> source) :
		Feature<TCollection>(name, source),
		mGrid(yield_shared(new Containers::GridPanel("Internal Grid Panel"))),
		mShowAttributeHeaderSource(false)
	{
		// TODO: Populate?
	}

	template <typename TCollection, typename TItem>
	void Table<TCollection, TItem>::HandleValueChanged(const std::optional<TCollection> &oldValue, const std::optional<TCollection> &newValue)
	{
		// TODO: Clear and Repopulate?
	}
}
}
}
}

#endif
