#ifndef Unicorn_Xr_Widgets_Features_Label_hpp
#define Unicorn_Xr_Widgets_Features_Label_hpp

#include <Unicorn/Utils/Text/utf.hpp>

#include "BasicTextFeature.hpp"
#include "Unicorn/Xr/detail/MovableText.hpp"
#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Feature.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace detail
	{
		class Theme;
	}

	namespace Widgets
	{
		namespace Features
		{
			/*!
				\brief A readonly label that binds to text.
			*/
			class Label :
				public BasicTextFeature
			{
				public:
					Label();

					Label(const Utils::Text::utf8 &name);
					Label(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
					Label(const Utils::Text::utf8 &name, const Utils::Text::utf32 &value);
					Label(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<Utils::Text::utf8>> &source);

					Label(const std::shared_ptr<Sources::Source<Utils::Text::utf8>> &source);

					template <typename U>
					Label(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
						Label(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
					{
					}

					template <typename U>
					Label(const std::shared_ptr<Sources::Source<U>> &source) :
						Label(std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
					{
					}

					virtual ~Label() = default;
				protected:
					virtual bool IsWritable() const override;
			};
		}
	}
}
}

#endif
