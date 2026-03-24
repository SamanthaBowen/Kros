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
	/// <summary>
	/// Represents a C++ enum (or enum class) declaration, such as a nested 
	/// enum of a class template.
	/// </summary>
	public interface IEnumDeclaration :
		IDeclaration, INameableScope
	{
		EnumDefinition Definition { get; }
		bool IsEnumClass { get; set; }
		IType UnderlyingType { get; set; }

		EnumDefinition Define();
	}
}
