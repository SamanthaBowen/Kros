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
	public class ConstType :
		IType
	{
		public string Prefix
		{
			get
			{
				if (ElementType.Prefix.Length <= 0)
					return ElementType.Prefix;
				else
					return ElementType.Prefix + " const ";
			}
		}

		// TODO: Simple Prefix and Suffix will probably be wrong.
		public string Suffix
		{
			get
			{
				return ElementType.Suffix;
			}
		}

		public IType ElementType { get; set; }

		public ConstType(IType elementType)
		{
			ElementType = elementType;
		}

		public string GetName(IScope scope = null)
		{
			return GetBaseName(scope) + Prefix + Suffix;
		}

		public string GetBaseName(IScope scope = null)
		{
			if (ElementType.Prefix.Length <= 0)
				return "const " + ElementType.GetBaseName(scope);
			else
				return ElementType.GetBaseName(scope);
		}
	}
}
