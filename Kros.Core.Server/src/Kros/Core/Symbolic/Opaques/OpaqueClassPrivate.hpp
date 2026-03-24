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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassPrivate_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassPrivate_hpp

#include <memory>

#include "detail/OpaqueClassPrivateBase.hpp"

namespace Kros::Core
{
	template <typename T>
	class OpaqueClassPrivate :
		public OpaqueClassPrivate<void>
	{
		friend class detail::OpaqueClassExport<T>;

		public:
			OpaqueClassPrivate(const OpaqueClassPrivate<T>& other) = default;
			OpaqueClassPrivate(OpaqueClassPrivate<T>&& other) = default;
			// TODO: explicit OpaqueClassPrivate(std::shared_ptr<Opaque> other);
			// TODO: explicit OpaqueClassPrivate(Object other);

			OpaqueConstructorFunc CreateOpaqueConstructorFunc();
			// TODO: void ConstructBase<Base>(BaseConstructor<Base> baseConstructor, OpaqueStub stub);
		private:
			explicit OpaqueClassPrivate(OpaqueClassPrivate<void>&& other);
	};
}

#include "detail/OpaqueConstructorFuncExport.hpp"

namespace Kros::Core
{
	template <typename T>
	inline OpaqueConstructorFunc OpaqueClassPrivate<T>::CreateOpaqueConstructorFunc()
	{
		detail::OpaqueConstructorFuncExport<T>::GenerateConstructorFunction(*this);
	}
}

#endif
