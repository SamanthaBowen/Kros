#include "FreeTypeImpl.hpp"

#include <stdexcept>

using namespace std;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Fonts::detail;

namespace
{
	struct FreeTypeLibrary
	{
		FT_Library Instance;

		FreeTypeLibrary();
		~FreeTypeLibrary();
	};

	FreeTypeLibrary::FreeTypeLibrary()
	{
		const auto error = FT_Init_FreeType(&Instance);

		if (error)
			throw exception();
	}

	FreeTypeLibrary::~FreeTypeLibrary()
	{
		const auto error = FT_Done_FreeType(Instance);

		if (error)
		{
			// TODO: Log and terminate?
		}
	}
}

FT_Library detail::GetFreeTypeLibrary()
{
	static FreeTypeLibrary sLibrary;

	return sLibrary.Instance;
}
