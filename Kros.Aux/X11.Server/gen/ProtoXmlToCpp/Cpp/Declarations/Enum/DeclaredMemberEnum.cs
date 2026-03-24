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
	public class DeclaredMemberEnum :
		MemberEnumDeclaration, IDeclaredEnum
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

		internal DeclaredMemberEnum(IClassDeclaration parent, Identifier identifier, bool isEnumClass, IType underlyingType, Accessibility accessibility) :
			base(parent, identifier, isEnumClass, underlyingType, accessibility)
		{
		}

		public string GetBaseName(IScope scope)
		{
			return GetName(scope);
		}
	}
}
