#ifndef Unicorn_Xr_Widgets_Containers_detail_GridPanelProxies_Aisles_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridPanelProxies_Aisles_hpp

#include "AisleSelectors.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	class GridPanel::Cell
	{
		friend class GridPanel::PrimaryAisle;
		friend class GridPanel::SecondaryAisle;

		public:
			Widget &operator *();
			Widget *operator ->();
			operator Widget*();

			Widget *operator =(Widget *rhs);
			const std::shared_ptr<Widget> &operator =(const std::shared_ptr<Widget> &rhs);

			template <typename W>
			void operator =(std::unique_ptr<W> &&rhs);
		private:
			GridPanel *mGridPanel;
			size_t mP, mS;

			Cell(GridPanel *gridPanel, size_t p, size_t s);

			void Set(std::unique_ptr<Widget> &&rhs);
	};

	class GridPanel::PrimaryAisle
	{
		friend class GridPanel::PrimaryAisleSelector;
		friend class GridPanel::SecondaryAisleSelector;

		public:
			PrimaryAisle(const PrimaryAisle &) = delete;

			Cell operator[](size_t p);
		private:
			GridPanel *mGridPanel;
			size_t mS;

			PrimaryAisle(GridPanel *gridPanel, size_t s);
	};

	class GridPanel::SecondaryAisle
	{
		friend class GridPanel::SecondaryAisleSelector;

		public:
			SecondaryAisle(const SecondaryAisle &) = delete;

			Cell operator[](size_t s);
		private:
			GridPanel *mGridPanel;
			size_t mP;

			SecondaryAisle(GridPanel *gridPanel, size_t p);
	};

	inline GridPanel::PrimaryAisle::PrimaryAisle(GridPanel *gridPanel, size_t s) :
		mGridPanel(gridPanel), mS(s)
	{
	}

	inline GridPanel::Cell GridPanel::PrimaryAisle::operator [](size_t p)
	{
		return Cell(mGridPanel, p, mS);
	}

	inline GridPanel::SecondaryAisle::SecondaryAisle(GridPanel *gridPanel, size_t p) :
		mGridPanel(gridPanel), mP(p)
	{
	}

	inline GridPanel::Cell GridPanel::SecondaryAisle::operator [](size_t s)
	{
		return Cell(mGridPanel, mP, s);
	}

	inline GridPanel::Cell::Cell(GridPanel *gridPanel, size_t p, size_t s) :
		mGridPanel(gridPanel), mP(p), mS(s)
	{
	}

	inline Widget &GridPanel::Cell::operator *()
	{
		return *static_cast<Widget*>(*this);
	}

	inline Widget *GridPanel::Cell::operator ->()
	{
		return static_cast<Widget*>(*this);
	}

	template <typename W>
	inline void GridPanel::Cell::operator =(std::unique_ptr<W> &&rhs)
	{
		Set(std::move(rhs));
	}
}

#endif
