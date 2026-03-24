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

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberFunctionDeclaration :
		FunctionDeclaration<IClassDeclaration>, IMemberFunctionDeclaration
	{
		// TODO: This Type in MemberFunctionDeclaration
		public Accessibility Accessibility { get; set; }
		public bool IsStatic { get; set; }

		internal MemberFunctionDeclaration(IClassDeclaration parent, Identifier identifier, IType returnType, bool isStatic, Accessibility accessibility) :
			base(parent, identifier, returnType)
		{
			Accessibility = accessibility;
			IsStatic = isStatic;
		}

		internal MemberFunctionDeclaration(IClassDeclaration parent, Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters, bool isStatic, Accessibility accessibility) :
			base(parent, identifier, returnType, parameters)
		{
			Accessibility = accessibility;
			IsStatic = isStatic;
		}
	}
}
