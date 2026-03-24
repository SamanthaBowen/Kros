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
	public class GlobalEnum :
		EnumDeclaration<Namespace>, IGlobalDeclaration, IDeclaredEnum
	{
		public string Prefix
		{
			get
			{
				return "";
			}
		}

		public string Suffix
		{
			get
			{
				return "";
			}
		}

		public GlobalEnum(Identifier identifier, bool isEnumClass = true) :
			this(null, identifier, isEnumClass, null)
		{
		}

		internal GlobalEnum(Namespace parent, Identifier identifier, bool isEnumClass, IType underlyingType = null) :
			base(parent, identifier, isEnumClass, underlyingType)
		{
		}

		public string GetBaseName(IScope scope = null)
		{
			return GetName(scope);
		}
	}
}
