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
	public class DeclaredMemberFunctionGroup :
		FunctionDeclarationGroup<IDeclaredClass, IDeclaredMemberFunctionOverload>, IDeclaredMemberFunctionGroup
	{
		IEnumerable<IMemberFunctionOverload> IFunctionGroup<IMemberFunctionOverload>.Overloads
		{
			get
			{
				return Overloads;
			}
		}

		IEnumerable<IFunctionOverload> IFunctionGroup.Overloads
		{
			get
			{
				return Overloads;
			}
		}

		IEnumerable<IMemberFunctionDeclaration> IFunctionDeclarationGroup<IMemberFunctionDeclaration>.Overloads
		{
			get
			{
				return Overloads;
			}
		}

		internal DeclaredMemberFunctionGroup(IDeclaredClass parent, Identifier identifier) :
			base(parent, identifier)
		{
		}

		internal IDeclaredMemberFunction CreateOverload(IType returnType, bool isStatic, Accessibility accessibility)
		{
			var overload = new DeclaredMemberFunction(Parent, Identifier, returnType, isStatic, accessibility);
			AddOverload(overload);
			return overload;
		}
	}
}
