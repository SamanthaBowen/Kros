#ifndef Unicorn_Xr_Widgets_Features_TextField_hpp
#define Unicorn_Xr_Widgets_Features_TextField_hpp

#include "BasicTextFeature.hpp"

#include "Unicorn/Xr/detail/Parts/InsideOutCube.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	/*!
		\brief A text box that binds to text that can write to the text if permitted.
	*/
	class TextField :
		public BasicTextFeature
	{
		public:
			TextField();
			TextField(const Utils::Text::utf8 &name);
			TextField(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
			TextField(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<Utils::Text::utf8>> &source);

			template <typename U>
			TextField(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
				TextField(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
			{
			}
		protected:
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
		private:
			std::shared_ptr<Xr::detail::Parts::InsideOutCube> mPaper;
	};
}
}
}
}

#endif
