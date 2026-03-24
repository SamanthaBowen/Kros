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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_ProcedureMap
#define Kros_Aux_Graphics_OpenGl_Implementation_ProcedureMap

#include <string>
#include <type_traits>
#include <unordered_map>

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
	class ProcedureMap
	{
		public:
			static ProcedureMap &GetInstance();

			void *Get(const std::string &name) const;
			void Add(std::string &&name, void *value);

			template <typename Func>
			Func *Get(const std::string &name) const
			{
				return reinterpret_cast<Func*>(Get(name));
			}
		private:
			std::unordered_map<std::string, void*> mMap;

			ProcedureMap();
	};

	class Procedure
	{
		public:
			template <typename T>
			inline Procedure(std::string &&name, T &value)
			{
				ProcedureMap::GetInstance().Add(std::move(name), reinterpret_cast<void *>(&value));
			}

			template <typename T>
			inline Procedure(std::string &&name, T *value)
			{
				ProcedureMap::GetInstance().Add(std::move(name), reinterpret_cast<void *>(value));
			}
	};
}
}
}
}
}

#endif
