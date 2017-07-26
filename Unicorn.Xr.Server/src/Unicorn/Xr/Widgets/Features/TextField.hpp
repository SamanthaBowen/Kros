#ifndef Unicorn_Xr_Widgets_Features_TextField_hpp
#define Unicorn_Xr_Widgets_Features_TextField_hpp

#include "Label.hpp"
#include "Unicorn/Xr/Parts/InsideOutCube.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	class TextField :
		public Label
	{
		public:
			TextField();
			TextField(const Utils::Text::utf8 &name);
			TextField(const Utils::Text::utf8 &name, const std::shared_ptr<Source<Utils::Text::utf8>> &source);

			template <typename U>
			TextField(const Utils::Text::utf8 &name, const std::shared_ptr<Source<U>> &source) :
				TextField(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
			{
			}

			TextField(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
		protected:
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;

			// TODO: Don't inherit from Label. Move stuff common to both this and Label to a base class.
			virtual bool IsWritable() const override;
		private:
			std::shared_ptr<Parts::InsideOutCube> mPaper;

			// TODO: Don't inherit from Label. Move stuff common to both this and Label to a base class.
			virtual void UpdateAutoSizing() override;
	};
}
}
}
}

#endif
