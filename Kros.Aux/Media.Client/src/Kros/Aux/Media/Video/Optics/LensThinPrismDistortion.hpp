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

#ifndef Kros_Aux_Media_Video_Optics_LensThinPrismDistortion_hpp
#define Kros_Aux_Media_Video_Optics_LensThinPrismDistortion_hpp

#include <vector>

namespace Kros::Aux::Media::Video::Optics
{
	//! \brief Represents the thin prism components of a LensDistortion.
	class LensThinPrismDistortion
	{
		public:
			LensThinPrismDistortion() = default;
			explicit LensThinPrismDistortion(std::initializer_list<boost::qvm::vec<double, 2>> coefficients);
			explicit LensThinPrismDistortion(std::vector<boost::qvm::vec<double, 2>> coefficients);

			const std::vector<boost::qvm::vec<double, 2>> &GetCoefficients() const;
			boost::qvm::vec<double, 2> GetCoefficient(size_t index) const;
		private:
			std::vector<boost::qvm::vec<double, 2>> mCoeffs;
	};

	inline LensThinPrismDistortion::LensThinPrismDistortion
	(
		std::initializer_list<boost::qvm::vec<double, 2>> coefficients
	) :
		mCoeffs(coefficients)
	{
		// TODO: Omit trailing zero coefficients?
	}

	inline LensThinPrismDistortion::LensThinPrismDistortion(std::vector<boost::qvm::vec<double, 2>> coefficients) :
		mCoeffs(std::move(coefficients))
	{
		// TODO: Omit trailing zero coefficients?
	}

	inline const std::vector<boost::qvm::vec<double, 2>> &LensThinPrismDistortion::GetCoefficients() const
	{
		return mCoeffs;
	}

	inline boost::qvm::vec<double, 2> LensThinPrismDistortion::GetCoefficient(size_t index) const
	{
		if (index < mCoeffs.size())
			return mCoeffs[index];
		else
			return boost::qvm::vec<double, 2> { 0, 0 };
	}
}

#endif
