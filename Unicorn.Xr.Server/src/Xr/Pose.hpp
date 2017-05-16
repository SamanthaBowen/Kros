#ifndef Unicorn_Xr_Pose_hpp
#define Unicorn_Xr_Pose_hpp

namespace Unicorn
{
namespace Xr
{
	struct Pose
	{
		public:
			Pose() :
				Pose(0, 0, 0, 1, 0, 0, 0)
			{
			}

			Pose(double x, double y, double z, double qw, double qx, double qy, double qz) :
				X(x), Y(y), Z(z),
				Qw(qw), Qx(qx), Qy(qy), Qz(qz)
			{
			}

			double X, Y, Z;
			double Qw, Qx, Qy, Qz;
	};
}
}

#endif
