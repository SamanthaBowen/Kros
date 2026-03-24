/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_Graphics_Colors_CieXYZ_hpp
#define Kros_Aux_Graphics_Colors_CieXYZ_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "Color.hpp"

namespace Kros::Aux::Graphics::Colors
{
	//! \brief Represents a color space independent color encoded as CIE 1931 XYZ.
	struct CieXYZ
	{
		using channel_type = float;

		union
		{
			float XYZ[3];
			struct
			{
				float X;
				float Y;
				float Z;
			};
		};

		//! \brief Construct with uninitialized values.
		constexpr CieXYZ() :
			X(),
			Y(),
			Z()
		{
		}

		constexpr CieXYZ(float X, float Y, float Z) :
			X(X),
			Y(Y),
			Z(Z)
		{
		}

		inline CieXYZ(const boost::qvm::vec<float, 3> &obj) :
			X(A0(obj)),
			Y(A1(obj)),
			Z(A2(obj))
		{
		}

		/*!
			Returns color's equivalent CIE XYZ value.
			This is NOT the same as the usual ICC Profile Connection Space, since different reference illuminants are used.
			To convert to the ICC Profile Connection Space, use this function, then adapt from Illuminants::D65 to Illuminants::D50.

			\return The equivalent CIE XYZ value.
		*/
		inline CieXYZ(const Color &color);

		inline operator Color() const;

		inline explicit operator boost::qvm::vec<float, 3>() const
		{
			return {X, Y, Z};
		}

		inline CieXYZ Adapted(CieXYZ srcReferenceWhite, CieXYZ dstReferenceWhite) const;
	};

	/*!
		\brief Represents a color space independent color encoded as CIE 1931 XYZ with Alpha.

		Similar to CieXYZ, but with an Opacity (Alpha) channel.
	*/
	struct CieXYZa
	{
		using channel_type = float;

		union
		{
			float XYZA[4];
			struct
			{
				union
				{
					CieXYZ XYZ;
					struct
					{
						float X;
						float Y;
						float Z;
					};
				};
				float A;	//!< Alpha
			};
		};

		//! \brief Construct with uninitialized values.
		constexpr CieXYZa() :
			X(), Y(), Z(), A()
		{
		}

		constexpr explicit CieXYZa(const CieXYZ &XYZ) :
			XYZ(XYZ), A(1.0)
		{
		}

		constexpr CieXYZa(const CieXYZ &XYZ, float a) :
			XYZ(XYZ), A(a)
		{
		}

		constexpr CieXYZa(float X, float Y, float Z, float a) :
			X(X), Y(Y), Z(Z), A(a)
		{
		}

		/*!
			Returns color's equivalent CIE XYZA value.
			This is NOT the same as the usual ICC Profile Connection Space, since different reference illuminants are used.
			To convert to the ICC Profile Connection Space, use this function, then adapt from Illuminants::D65 to Illuminants::D50.

			\return The equivalent CIE XYZA value.
		*/
		inline CieXYZa(const Colora &color);

		constexpr explicit operator CieXYZ() const
		{
			return XYZ;
		}

		inline operator Colora() const;

		inline CieXYZa Adapted(CieXYZ srcReferenceWhite, CieXYZ dstReferenceWhite) const
		{
			return CieXYZa(XYZ.Adapted(srcReferenceWhite, dstReferenceWhite), A);
		}
	};
}

#include <boost/qvm/map_mat_vec.hpp>
#include <boost/qvm/vec_operations.hpp>

#include "CiexyY.hpp"
#include "detail/xyY_XYZ.hpp"
#include "Illuminants.hpp"
#include "Lms.hpp"

namespace Kros::Aux::Graphics::Colors
{
	inline CieXYZ::CieXYZ(const Color &color)
	{
		/*
			Uses standard from
			https://www.w3.org/Graphics/Color/sRGB.html
		*/
		constexpr CieXYZ red = CiexyY(0.64, 0.33, 1.0);
		constexpr CieXYZ green = CiexyY(0.30, 0.60, 1.0);
		constexpr CieXYZ blue = CiexyY(0.15, 0.06, 1.0);

		/*
			Uses mathematical ideas from
			http://www.brucelindbloom.com/index.html?Eqn_RGB_XYZ_Matrix.html
		*/

		boost::qvm::mat<float, 3, 3> m
		{
			red.X, green.X, blue.X,
			red.Y, green.Y, blue.Y,
			red.Z, green.Z, blue.Z
		};

		boost::qvm::vec<float, 3> s = inverse(m) * boost::qvm::vec<float, 3>(CieXYZ(Illuminants::D65));

		boost::qvm::col<0>(m) *= A0(s);
		boost::qvm::col<1>(m) *= A1(s);
		boost::qvm::col<2>(m) *= A2(s);

		boost::qvm::vec<float, 3> XYZ = m * boost::qvm::vec<float, 3>(color);
		X = A0(XYZ);
		Y = A1(XYZ);
		Z = A2(XYZ);
	}

	inline CieXYZ::operator Color() const
	{
		/*
			Uses standard from
			https://www.w3.org/Graphics/Color/sRGB.html
		*/
		constexpr CieXYZ red = CiexyY(0.64, 0.33, 1.0);
		constexpr CieXYZ green = CiexyY(0.30, 0.60, 1.0);
		constexpr CieXYZ blue = CiexyY(0.15, 0.06, 1.0);

		/*
			Uses mathematical ideas from
			http://www.brucelindbloom.com/index.html?Eqn_RGB_XYZ_Matrix.html
		*/

		boost::qvm::mat<float, 3, 3> m
		{
			red.X, green.X, blue.X,
			red.Y, green.Y, blue.Y,
			red.Z, green.Z, blue.Z
		};

		boost::qvm::vec<float, 3> s = inverse(m) * boost::qvm::vec<float, 3>(CieXYZ(Illuminants::D65));

		boost::qvm::col<0>(m) *= A0(s);
		boost::qvm::col<1>(m) *= A1(s);
		boost::qvm::col<2>(m) *= A2(s);

		boost::qvm::vec<float, 3> RGB = inverse(m) * boost::qvm::vec<float, 3>(*this);
		return Color(RGB);
	}

	inline CieXYZ CieXYZ::Adapted(CieXYZ srcReferenceWhite, CieXYZ dstReferenceWhite) const
	{
		Lms lms = Lms::Bradford(*this);
		Lms srcRef = Lms::Bradford(srcReferenceWhite);
		Lms dstRef = Lms::Bradford(dstReferenceWhite);

		lms.L *= dstRef.L/srcRef.L;
		lms.M *= dstRef.M/srcRef.M;
		lms.S *= dstRef.S/srcRef.S;

		return lms.Bradford();
	}

	inline CieXYZa::CieXYZa(const Colora &color) :
		XYZ(Color(color)), A(color.Alpha)
	{
	}

	inline CieXYZa::operator Colora() const
	{
		return Colora(Color(XYZ), A);
	}
}

#endif
