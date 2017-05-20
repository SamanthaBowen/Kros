#ifndef Unicorn_Xr_Widgets_Widget
#define Unicorn_Xr_Widgets_Widget

#include <memory>
#include <string>
#include <unordered_set>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include "../Entity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class Widget :
		public Entity
	{
		public:
			Widget() = default;
			Widget(const std::string &name);

			const boost::qvm::vec<double, 3> &GetSize() const;
			void SetSize(const boost::qvm::vec<double, 3> &size);

			template <typename Func>
			boost::signals2::connection AddSizeChangedHandler(Func &&func) { return mSizeChanged.connect(func); }

			template <typename Func>
			void RemoveSizeChangedHandler(Func &&func) { mSizeChanged.disconnect(func); }

			template <typename Func>
			boost::signals2::connection AddGestureMadeHandler(Func &&func) { return mGestureMade.connect(func); }

			template <typename Func>
			void RemoveGestureMadeHandler(Func &&func) { mGestureMade.disconnect(func); }

			template <typename Func>
			boost::signals2::connection AddGestureUnmadeHandler(Func &&func) { return mGestureUnmade.connect(func); }

			template <typename Func>
			void RemoveGestureUnmadeHandler(Func &&func) { mGestureUnmade.disconnect(func); }
		private:
			boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizeChanged;
			boost::qvm::vec<double, 3> mSize;


			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mGestureMade;
			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mGestureUnmade;

			using Entity::SetGestureBoundingBox;

			virtual void OnGestureMade(std::shared_ptr<Gestures::Gesture> gesture) override;
			virtual void OnGestureUnmade(std::shared_ptr<Gestures::Gesture> gesture) override;
	};
}
}
}

#endif
