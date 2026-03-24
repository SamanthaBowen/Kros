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
using System.Collections.Generic;
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class ArrayType :
		IType
	{
		public string Prefix
		{
			get
			{
				return ElementType.Prefix;
			}
		}

		public string Suffix
		{
			get
			{
				if (Length.HasValue)
					return ElementType.Suffix + "[" + Length.Value + "]";
				else
					return ElementType.Suffix + "[]";
			}
		}

		public IType ElementType { get; set; }
		public ulong? Length { get; set; }

		public ArrayType(IType elementType, int length)
		{
			ElementType = elementType;
			Length = (ulong)length;
		}

		public ArrayType(IType elementType, ulong length)
		{
			ElementType = elementType;
			Length = length;
		}

		public ArrayType(IType elementType)
		{
			ElementType = elementType;
			Length = null;
		}

		// TODO: Simple Prefix and Suffix will probably be wrong.
		public string GetName(IScope scope = null)
		{
			return GetBaseName(scope) + Prefix + Suffix;
		}

		public string GetBaseName(IScope scope = null)
		{
			return ElementType.GetBaseName(scope);
		}
	}
}
