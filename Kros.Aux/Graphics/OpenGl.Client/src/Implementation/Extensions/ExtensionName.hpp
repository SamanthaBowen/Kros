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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_ExtensionName_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_ExtensionName_hpp

#include <string>

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	enum class ExtensionPlatform
	{
		Unknown,	//!< Unknown
		GL,			//!< Generic
		GLX,		//!< X Winodw System OpenGL
		AGL,		//!< Apple OpenGL
		WGL,		//!< Windows OpenGL
	};

	enum class ExtensionVendor
	{
		Unknown,		//!< Unknown or Invalid

		// Generic
		ARB,			//!< OpenGL ARB Approved
		EXT,			//!< Generic
		EXTX,			//!< Unknown, Maybe Generic Experimental
		KHR,			//!< Khronos OpenGL ARB Approved
		OES,			//!< Khronos OpenGL ES
		OML,			//!< Khronos OpenML

		// Vendors
		_3DFX,			//!< 3dfx Interactive
		_3DLABS,		//!< 3DLABS
		AMD,			//!< AMD
		APPLE,			//!< Apple
		ATI,			//!< ATI
		GREMEDY,		//!< Graphic Remedy
		I3D,			//!< Intense3D
		IBM,			//!< IBM
		INGR,			//!< Intergraph
		INTEL,			//!< Intel
		KTX,			//!< Kinetix
		MESA,			//!< Mesa 3D Graphics Library
		MTX,			//!< Matrox Electronic Systems
		NV,				//!< Nvidia
		NVX,			//!< Nvidia Experimental
		PGI,			//!< Portland Group
		S3,				//!< S3 Graphics
		SGI,			//!< Silcon Graphics
		SGIX,			//!< Silcon Graphics Experimental 1
		SGIS,			//!< Silcon Graphics Experimental 2
		SUN,			//!< Sun Microsystems
	};

	std::string to_string(ExtensionPlatform obj);
	std::string to_string(ExtensionVendor obj);

	class ExtensionName
	{
		public:
			ExtensionName(const ExtensionName &obj);
			ExtensionName(ExtensionName &&obj);

			ExtensionName(std::string fullName);

			template <size_t L>
			ExtensionName(const char (&fullName)[L]);

			operator std::string() const;

			ExtensionPlatform GetPlatform() const;
			ExtensionVendor GetVendor() const;
			const std::string &GetShortName() const;
			std::string GetFullName() const;
		private:
			ExtensionPlatform mPlatform;
			ExtensionVendor mVendor;
			std::string mShortName;
	};

	template <size_t L>
	ExtensionName::ExtensionName(const char (&fullName)[L]) :
		ExtensionName(std::string(fullName))
	{
	}

	inline ExtensionName::operator std::string() const
	{
		return GetFullName();
	}

	inline ExtensionPlatform ExtensionName::GetPlatform() const
	{
		return mPlatform;
	}

	inline ExtensionVendor ExtensionName::GetVendor() const
	{
		return mVendor;
	}

	inline const std::string &ExtensionName::GetShortName() const
	{
		return mShortName;
	}
}
}
}
}

#endif
