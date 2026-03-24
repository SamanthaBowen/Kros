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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueStubImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueStubImpl_hpp

#include "Kros/Core/Symbolic/Opaques/OpaqueId.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClass.hpp"

namespace Kros::Core::detail
{
	class OpaqueManagerImpl;
	class OpaqueClassImpl;

	class OpaqueStubImpl
	{
		friend OpaqueManagerImpl;
		friend OpaqueClassImpl;

		public:
			OpaqueStubImpl(const OpaqueStubImpl& other) = delete;
			OpaqueStubImpl(OpaqueStubImpl&& other);

			~OpaqueStubImpl();

			OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		protected:
			OpaqueStubImpl(OpaqueId id);
		private:
			static const struct uninitialized_class_t {} uninitialized_class;

			OpaqueId mId;
			OpaqueClass mClass;

			OpaqueStubImpl(OpaqueId id, uninitialized_class_t class_);
	};
}

#endif
