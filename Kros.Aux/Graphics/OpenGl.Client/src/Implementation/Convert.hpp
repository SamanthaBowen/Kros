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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_Convert
#define Kros_Aux_Graphics_OpenGl_Implementation_Convert

#include <cmath>
#include <limits>
#include <type_traits>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include <glm/glm.hpp>

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
	template <typename T, typename U>
	inline void Convert(const T &in, U &out);

	template <typename T>
	inline void Convert(const T &in, GLvoid *&out)
	{
		// TODO: Error.
	}

	template <typename T, typename U>
	inline void ConvertColorOrNormal(const T &in, U &out);

	template <typename T>
	inline void ConvertColorOrNormal(const T &in, GLvoid *&out)
	{
		// TODO: Error.
	}

	template <typename T, typename U, typename Enabled = void>
	struct Converter
	{
		constexpr Converter() {}

		inline void operator()(T in, U &out)
		{
			out = U(in);
		}
	};

	template <typename T>
	struct Converter<T, GLboolean, std::enable_if_t<std::is_arithmetic<T>::value>>
	{
		constexpr Converter() {}

		inline void operator()(T in, GLboolean &out)
		{
			out = (in == 0) ? GL_FALSE : GL_TRUE;
		}
	};

	template <>
	struct Converter<GLboolean, GLboolean, void>
	{
		constexpr Converter() {}

		inline void operator()(GLboolean in, GLboolean &out)
		{
			out = in;
		}
	};

	template <typename T, typename U>
	struct Converter<T, U, std::enable_if_t<std::is_floating_point<T>::value && std::is_integral<U>::value && !std::is_same<U, GLboolean>::value>>
	{
		constexpr Converter() {}

		inline void operator()(T in, U &out)
		{
			out = std::round(in);
		}
	};

	template <typename T>
	struct Converter<T, const GLubyte *, void>
	{
		constexpr Converter() {}

		inline void operator()(T in, const GLubyte *&out)
		{
			out = 0;
		}
	};

	template <>
	struct Converter<const GLubyte *, const GLubyte *, void>
	{
		constexpr Converter() {}

		inline void operator()(const GLubyte *in, const GLubyte *&out)
		{
			out = in;
		}
	};

	template <typename U>
	struct Converter
	<
		std::string,
		U,
		decltype((std::declval<U&>() = 0), void())
	>
	{
		constexpr Converter() {}

		inline void operator()(const std::string &in, U &out)
		{
			// TODO: Error
			out = 0;
		}
	};

	template <>
	struct Converter<std::string, const GLubyte *, void>
	{
		constexpr Converter() {}

		inline void operator()(const std::string &in, const GLubyte *&out)
		{
			out = (const GLubyte *)(in.c_str());
		}
	};

	template <typename U>
	struct Converter<glm::dmat4, U, decltype(std::declval<U>()[size_t()], void())>
	{
		constexpr Converter() {}

		inline void operator()(const glm::dmat4 &in, U &out)
		{
			for (size_t i = 0; i < 16; ++i)
				Convert(in[i / 4][i % 4], out[i]);
		}
	};

	template <typename U>
	struct Converter<glm::dmat4, U, std::enable_if_t<std::is_arithmetic<U>::value>>
	{
		constexpr Converter() {}

		inline void operator()(const glm::dmat4 &in, U &out)
		{
			// TODO: Push error.
		}
	};

	template <>
	struct Converter<glm::dmat4, const GLubyte *, void>
	{
		constexpr Converter() {}

		inline void operator()(const glm::dmat4 &in, const GLubyte *&out)
		{
			out = 0;
		}
	};

	template <typename T, typename U>
	struct Converter
	<
		T,
		U[],
		std::enable_if_t
		<
			!std::is_same<T, glm::dmat4>::value
		>
	>
	{
		constexpr Converter() {}

		inline void operator()(const T &in, U (&out)[])
		{
			Convert(in, out[0]);
		}
	};

	template <typename T, typename U, size_t L>
	struct Converter<T, U[L], void>
	{
		constexpr Converter() {}

		inline void operator()(const T &in, U (&out)[L])
		{
			Convert(in, out[0]);
		}
	};

	/*template <typename U>
	struct Converter<glm::dmat4, U[], void>
	{
		constexpr Converter() {}

		inline void operator()(const glm::dmat4 &in, U (&out)[])
		{
			for (size_t i = 0; i < 16; ++i)
				Convert(in[i / 4][i % 4], out[i]);
		}
	};*/

	template <typename U>
	struct Converter<glm::dmat4, U[16], void>
	{
		constexpr Converter() {}

		inline void operator()(const glm::dmat4 &in, U (&out)[16])
		{
			for (size_t i = 0; i < 16; ++i)
				Convert(in[i / 4][i % 4], out[i]);
		}
	};

	template <typename T, typename U>
	inline void Convert(const T &in, U &out)
	{
		Converter<T, U>()(in, out);
	}

	template <typename T, typename U, typename Enabled = void>
	struct ColorOrNormalConverter :
		Converter<T, U, Enabled>
	{
		constexpr ColorOrNormalConverter() {}
	};

	template <typename T, typename U>
	struct ColorOrNormalConverter<T, U, std::enable_if_t<std::is_floating_point<T>::value && std::is_integral<U>::value>>
	{
		constexpr ColorOrNormalConverter() {}

		inline void operator()(T in, U &out)
		{
			// i = ( (max - min)*f + (max + min) )/2
			// i = ( max*f - min*f + max + min )/2
			// i = ( (f + 1)*max - (f - 1)*min )/2
			constexpr U maxValue = std::numeric_limits<U>::max();
			constexpr U minValue = std::numeric_limits<U>::lowest();

			out = std::round(( (in + 1)*maxValue - (in - 1)*minValue )/2);
		}
	};

	template <typename T>
	struct ColorOrNormalConverter<T, const GLubyte *, void> :
		public Converter<T, const GLubyte *, void>
	{
		constexpr ColorOrNormalConverter() {}
	};

	template <>
	struct ColorOrNormalConverter<const GLubyte *, const GLubyte *, void> :
		public Converter<const GLubyte *, const GLubyte *, void>
	{
		constexpr ColorOrNormalConverter() {}
	};

	template <typename U>
	struct ColorOrNormalConverter<glm::dmat4, U, decltype(std::declval<U>()[size_t()], void())>
	{
		constexpr ColorOrNormalConverter() {}

		inline void operator()(const glm::dmat4 &in, U &out)
		{
			for (size_t i = 0; i < 16; ++i)
				ConvertColorOrNormal(in[i / 4][i % 4], out[i]);
		}
	};

	template <typename U>
	struct ColorOrNormalConverter<glm::dmat4, U, std::enable_if_t<std::is_arithmetic<U>::value>>
	{
		constexpr ColorOrNormalConverter() {}

		inline void operator()(const glm::dmat4 &in, U &out)
		{
			// TODO: Push error.
		}
	};

	template <>
	struct ColorOrNormalConverter<glm::dmat4, const GLubyte *, void> :
		public Converter<glm::dmat4, const GLubyte *, void>
	{
		constexpr ColorOrNormalConverter() {}
	};

	template <typename T, typename U>
	struct ColorOrNormalConverter<T, U[], std::enable_if_t<!std::is_same<T, glm::dmat4>::value>>
	{
		constexpr ColorOrNormalConverter() {}

		inline void operator()(const T &in, U (&out)[])
		{
			ConvertColorOrNormal(in, out[0]);
		}
	};

	template <typename T, typename U, size_t L>
	struct ColorOrNormalConverter<T, U[L], void>
	{
		constexpr ColorOrNormalConverter() {}

		inline void operator()(const T &in, U (&out)[L])
		{
			ConvertColorOrNormal(in, out[0]);
		}
	};

	/*template <typename U>
	struct ColorOrNormalConverter<glm::dmat4, U[], void>
	{
		constexpr ColorOrNormalConverter() {}

		inline void operator()(const glm::dmat4 &in, U (&out)[])
		{
			for (size_t i = 0; i < 16; ++i)
				ConvertColorOrNormal(in[i / 4][i % 4], out[i]);
		}
	};*/

	template <typename U>
	struct ColorOrNormalConverter<glm::dmat4, U[16], void>
	{
		constexpr ColorOrNormalConverter() {}

		inline void operator()(const glm::dmat4 &in, U (&out)[16])
		{
			for (size_t i = 0; i < 16; ++i)
				ConvertColorOrNormal(in[i / 4][i % 4], out[i]);
		}
	};

	template <typename T, typename U>
	inline void ConvertColorOrNormal(const T &in, U &out)
	{
		ColorOrNormalConverter<T, U>()(in, out);
	}
}
}
}
}
}

#endif
