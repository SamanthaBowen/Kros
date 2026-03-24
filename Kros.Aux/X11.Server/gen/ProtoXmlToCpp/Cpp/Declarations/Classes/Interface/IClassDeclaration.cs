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
using System.Linq;
using System.Text;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public enum ClassType
	{
		Class,
		Struct
	}

	public static class ClassTypeUtilities
	{
		public static string GetKeyword(this ClassType classType)
		{
			switch (classType)
			{
				case ClassType.Class:
					return "class";
				case ClassType.Struct:
					return "struct";
				default:
					return "class";
			}
		}
	}

	/// <summary>
	/// Represents a C++ class declaration, such as a global class or a nested 
	/// class of a class template.
	/// </summary>
	public interface IClassDeclaration :
		IDeclaration, INameableScope
	{
		IClassDefinition Definition { get; }
		ClassType ClassType { get; set; }

		IMemberVariableDeclaration GetVariable(Identifier identifier);
		IMemberFunctionDeclarationGroup GetFunctionGroup(Identifier identifier);

		IClassDefinition Define();
	}
}
