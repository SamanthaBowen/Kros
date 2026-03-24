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

#ifndef Kros_Aux_Graphics_Colors_Lms_hpp
#define Kros_Aux_Graphics_Colors_Lms_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

namespace Kros::Aux::Graphics::Colors
{
	struct CieXYZ;

	//! \brief Represents a color space independent color encoded as LMS (Long, Medium, and Short wavelengths).
	struct Lms
	{
		static inline Lms Bradford(const CieXYZ &obj);

		union
		{
			float LMS[3];
			struct
			{
				float L;	//!< Long wavelength
				float M;	//!< Medium wavelength
				float S;	//!< Short wavelength
			};
		};

		constexpr Lms(float L, float M, float S) :
			L(L),
			M(M),
			S(S)
		{
		}

		inline Lms(const boost::qvm::vec<float, 3> &vec) :
			L(A0(vec)),
			M(A1(vec)),
			S(A2(vec))
		{
		}

		inline explicit operator boost::qvm::vec<float, 3>() const
		{
			return {L, M, S};
		}

		inline CieXYZ Bradford() const;
	};
}

#include "CieXYZ.hpp"

namespace Kros::Aux::Graphics::Colors
{
	inline Lms Lms::Bradford(const CieXYZ &obj)
	{
		constexpr boost::qvm::mat<float, 3, 3> bradford
		{
			 0.8951,  0.2664, -0.1614,
			-0.7502,  1.7135,  0.0367,
			 0.0389, -0.0685,  1.0296
		};

		return Lms(bradford * boost::qvm::vec<float, 3>(obj));
	}

	inline CieXYZ Lms::Bradford() const
	{
		constexpr boost::qvm::mat<float, 3, 3> bradford
		{
			 0.8951,  0.2664, -0.1614,
			-0.7502,  1.7135,  0.0367,
			 0.0389, -0.0685,  1.0296
		};

		return CieXYZ(inverse(bradford) * boost::qvm::vec<float, 3>(*this));
	}
}

#endif
