#ifndef Unicorn_Xr_Widgets_Containers_Container_hpp
#define Unicorn_Xr_Widgets_Containers_Container_hpp

#include <memory>
#include <unordered_map>
#include <vector>

#include <boost/range/any_range.hpp>
#include <boost/range/adaptor/transformed.hpp>

#include "../Layouts/Layout.hpp"
#include "../Compartment.hpp"
#include "../Widget.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Parts
	{
		class Cube;
	}

	namespace Widgets
	{
		namespace Containers
		{
			class Container :
				public Widget
			{
				private:
					struct WidgetInfo
					{
						size_t Index;
						std::shared_ptr<Compartment> Compartment;
						boost::signals2::scoped_connection CompartmentGrabbedChanged;
						boost::signals2::scoped_connection CompartmentPoseChangedConnection;

						WidgetInfo(Container &container, const std::shared_ptr<Widget> &inner, size_t index);
					};

					std::unordered_map<std::shared_ptr<Widget>, WidgetInfo> mWidgetInfos;

					// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
					std::vector<std::shared_ptr<Widget>> mWidgetsIndexed;
				public:
					Container();

					auto GetWidgets() const // -> decltype(mWidgetInfos | boost::adaptors::transformed(GetKey))
					{
						return mWidgetInfos | boost::adaptors::transformed([](auto &&kv) { return kv.first; });
					}

					auto GetWidgetsByIndex() const
					{
						return mWidgetsIndexed;
					}

					std::shared_ptr<Widget> GetWidgetByIndex(size_t index) const;
					size_t GetIndexOfWidget(const std::shared_ptr<Widget> &widget) const;
					void SetIndexOfWidget(const std::shared_ptr<Widget> &widget, size_t index);

					template <typename T>
					std::shared_ptr<T> AddWidget(std::shared_ptr<T> widget)
					{
						AddWidgetImpl(widget);

						return widget;
					}

					template <typename T>
					std::shared_ptr<T> AddWidget(std::shared_ptr<T> widget, size_t index)
					{
						AddWidgetImpl(widget, index);

						return widget;
					}

					bool RemoveWidget(std::shared_ptr<Widget> widget);

					template <typename Func>
					boost::signals2::connection AddWidgetAddedHandler(Func &&func) { return mWidgetAdded.connect(func); }
					template <typename Func>
					void RemoveWidgetAddedHandler(Func &&func) { mWidgetAdded.disconnect(func); }

					template <typename Func>
					boost::signals2::connection AddWidgetRemovedHandler(Func &&func) { return mWidgetRemoved.connect(func); }
					template <typename Func>
					void RemoveWidgetRemovedHandler(Func &&func) { mWidgetRemoved.disconnect(func); }

					std::shared_ptr<Compartment> GetCompartment(std::shared_ptr<Widget> widget);

					bool GetAllowUserArrangement() const;
					void SetAllowUserArrangement(bool allowUserArrangement);

					boost::qvm::vec<double, 3> GetWidgetArrangementSize(const std::shared_ptr<Widget> widget);
				protected:
					virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
					virtual void HandleThemeChanged() override;

					std::shared_ptr<const Layouts::Layout> GetLayout() const;
					void SetLayout(std::shared_ptr<Layouts::Layout> layout);

					template <typename Func>
					boost::signals2::connection AddLayoutChangedHandler(Func &&func) { return mLayoutChanged.connect(func); }
					template <typename Func>
					void RemoveLayoutChangedHandler(Func &&func) { mLayoutChanged.disconnect(func); }
				private:
					boost::signals2::signal<void (std::shared_ptr<Widget>)> mWidgetAdded;
					boost::signals2::signal<void (std::shared_ptr<Widget>)> mWidgetRemoved;

					std::shared_ptr<Layouts::Layout> mLayout;
					boost::signals2::signal<void (std::shared_ptr<Layouts::Layout>, std::shared_ptr<Layouts::Layout>)> mLayoutChanged;

					bool mAllowUserArrangement;

					std::shared_ptr<Parts::Cube> mDebugCube;

					void AddWidgetImpl(std::shared_ptr<Widget> widget);
					void AddWidgetImpl(std::shared_ptr<Widget> widget, size_t index);
					void Arrange(const Layouts::Layout::Arrangement &arrangement);

					void HandleCompartmentGrabbedChanged(const std::shared_ptr<Compartment> &compartment, bool grabbed);
					void HandleCompartmentMoved();

					virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &inner) = 0;
			};

			inline std::shared_ptr<Widget> Container::GetWidgetByIndex(size_t index) const
			{
				return mWidgetsIndexed[index];
			}

			inline size_t Container::GetIndexOfWidget(const std::shared_ptr<Widget> &widget) const
			{
				return mWidgetInfos.at(widget).Index;
			}
		}
	}
}
}

#endif
