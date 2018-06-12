/*
Copyright (c) 2017, ETHZ ASL
All rights reserved.

BSD 3-Clause License

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

* Redistributions of source code must retain the above copyright notice, this
  list of conditions and the following disclaimer.

* Redistributions in binary form must reproduce the above copyright notice,
  this list of conditions and the following disclaimer in the documentation
  and/or other materials provided with the distribution.

* Neither the name of the copyright holder nor the names of its
  contributors may be used to endorse or promote products derived from
  this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#ifndef Unicorn_Aux_Geolocation_detail_EthzAslCode_hpp
#define Unicorn_Aux_Geolocation_detail_EthzAslCode_hpp

#include <cmath>

namespace
{
	constexpr double Pi = M_PI;

	constexpr double SemimajorAxis = 6'378'137;
	constexpr double Flattening = 1 / 298.257'223'563;
	constexpr double SemiminorAxis = SemimajorAxis * (1.0 - Flattening);

	constexpr double FirstEccentricitySquared =
		1 - (SemiminorAxis*SemiminorAxis)/(SemimajorAxis*SemimajorAxis);

	constexpr double SecondEccentricitySquared =
		(SemimajorAxis*SemimajorAxis)/(SemiminorAxis*SemiminorAxis) - 1;

	constexpr double DegToRad(double degrees)
	{
		return (Pi/180) * degrees;
	}

	constexpr double RadToDeg(double radians)
	{
		return (180/Pi) * radians;
	}

	inline void WgsToEcef
	(
		const double latitude, const double longitude, const double altitude,
		double* x, double* y, double* z
	)
	{
		// http://code.google.com/p/pysatel/source/browse/trunk/coord.py?r=22
		double lat_rad = DegToRad(latitude);
		double lon_rad = DegToRad(longitude);
		double xi = sqrt(1 - FirstEccentricitySquared * sin(lat_rad) * sin(lat_rad));
		*x = (SemimajorAxis / xi + altitude) * cos(lat_rad) * cos(lon_rad);
		*y = (SemimajorAxis / xi + altitude) * cos(lat_rad) * sin(lon_rad);
		*z = (SemimajorAxis / xi * (1 - FirstEccentricitySquared) + altitude) * sin(lat_rad);
	}

	inline void EcefToWgs
	(
		const double x, const double y, const double z,
		double* latitude, double* longitude, double* altitude
	)
	{
		// J. Zhu, "Conversion of Earth-centered Earth-fixed coordinates
		// to geodetic coordinates," IEEE Transactions on Aerospace and
		// Electronic Systems, vol. 30, pp. 957-961, 1994.
		double r = sqrt(x * x + y * y);
		double Esq = SemimajorAxis * SemimajorAxis - SemiminorAxis * SemiminorAxis;
		double F = 54 * SemiminorAxis * SemiminorAxis * z * z;
		double G = r * r + (1 - FirstEccentricitySquared) * z * z - FirstEccentricitySquared * Esq;
		double C = (FirstEccentricitySquared * FirstEccentricitySquared * F * r * r) / pow(G, 3);
		double S = cbrt(1 + C + sqrt(C * C + 2 * C));
		double P = F / (3 * pow((S + 1 / S + 1), 2) * G * G);
		double Q = sqrt(1 + 2 * FirstEccentricitySquared * FirstEccentricitySquared * P);
		double r_0 = -(P * FirstEccentricitySquared * r) / (1 + Q)
			+ sqrt(
				0.5 * SemimajorAxis * SemimajorAxis * (1 + 1.0 / Q)
					- P * (1 - FirstEccentricitySquared) * z * z / (Q * (1 + Q)) - 0.5 * P * r * r);
		double U = sqrt(pow((r - FirstEccentricitySquared * r_0), 2) + z * z);
		double V = sqrt(
			pow((r - FirstEccentricitySquared * r_0), 2) + (1 - FirstEccentricitySquared) * z * z);
		double Z_0 = SemiminorAxis * SemiminorAxis * z / (SemimajorAxis * V);
		*altitude = U * (1 - SemiminorAxis * SemiminorAxis / (SemimajorAxis * V));
		*latitude = RadToDeg(atan((z + SecondEccentricitySquared * Z_0) / r));
		*longitude = RadToDeg(atan2(y, x));
	}
}

#endif
