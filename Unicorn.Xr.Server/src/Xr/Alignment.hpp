#ifndef Unicorn_Xr_Alignment_hpp
#define Unicorn_Xr_Alignment_hpp

#include <boost/qvm/vec.hpp>

namespace Unicorn
{
namespace Xr
{
	class Alignment
	{
		public:
			enum class Mode
			{
				CharLineZ,
				HorizontalYZ,
				XYZ,
			};

			enum class Position :
				char
			{
				Start = -1,
				Center = 0,
				End = 1,
			};

			Mode Mode;
			boost::qvm::vec<Position, 3> Positions;

			Alignment(Mode mode, const boost::qvm::vec<Position, 3> &positions) :
				Mode(mode),
				Positions(positions)
			{
			}
	};
}
}

#endif
