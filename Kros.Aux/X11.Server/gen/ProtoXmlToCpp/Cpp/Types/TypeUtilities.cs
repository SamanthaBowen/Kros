/*
	ProtoXmlToCpp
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

using System;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public static class TypeUtilities
	{
		public static Construct Construct(this IType type, params Expression[] arguments)
		{
			return new Construct(type, arguments);
		}

		public static ArrayType MakeArrayType(this IType elementType)
		{
			return new ArrayType(elementType);
		}

		public static ArrayType MakeArrayType(this IType elementType, int length)
		{
			return new ArrayType(elementType, length);
		}

		public static ArrayType MakeArrayType(this IType elementType, ulong length)
		{
			return new ArrayType(elementType, length);
		}

		public static ConstType MakeConstType(this IType elementType)
		{
			return new ConstType(elementType);
		}

		public static ReferenceType MakeConstRefType(this IType elementType)
		{
			return elementType.MakeConstType().MakeReferenceType();
		}

		public static PointerType MakePointerType(this IType elementType)
		{
			return new PointerType(elementType);
		}

		public static ReferenceType MakeReferenceType(this IType elementType)
		{
			return new ReferenceType(elementType);
		}
	}
}
