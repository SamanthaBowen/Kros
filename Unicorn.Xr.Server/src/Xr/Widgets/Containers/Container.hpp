#ifndef Unicorn_Xr_Widgets_Containers_Container_hpp
#define Unicorn_Xr_Widgets_Containers_Container_hpp

#include <memory>
#include <unordered_map>

#include <boost/range/any_range.hpp>
#include <boost/range/adaptor/transformed.hpp>

#include "../Compartment.hpp"
#include "../Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class Container :
		public Widget
	{
		private:
			static std::shared_ptr<Widget> GetKey(std::pair<std::shared_ptr<Widget>, std::shared_ptr<Compartment>> kvPair);

			std::unordered_map<std::shared_ptr<Widget>, std::shared_ptr<Compartment>> mCellsByWidget;
		public:
			inline auto GetWidgets() const// -> decltype(mCellsByWidget | boost::adaptors::transformed(GetKey))
			{
				return mCellsByWidget | boost::adaptors::transformed([](auto &&kv) { return kv.first; });
			}

			template <typename T>
			std::shared_ptr<T> AddWidget(std::shared_ptr<T> widget)
			{
				AddWidgetImpl(widget);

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
		protected:
			virtual void HandleWidgetAdd(std::shared_ptr<Widget> widget) = 0;
			virtual void HandleWidgetRemove(std::shared_ptr<Widget> widget) = 0;
		private:
			boost::signals2::signal<void (std::shared_ptr<Widget>)> mWidgetAdded;
			boost::signals2::signal<void (std::shared_ptr<Widget>)> mWidgetRemoved;

			void AddWidgetImpl(std::shared_ptr<Widget> widget);
	};
}
}
}
}

#endif
