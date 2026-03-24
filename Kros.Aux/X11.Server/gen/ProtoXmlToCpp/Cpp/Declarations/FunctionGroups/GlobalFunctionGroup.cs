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
	public class GlobalFunctionGroup :
		FunctionDeclarationGroup<Namespace, IGlobalFunctionOverload>, IFunctionGroup<IGlobalFunctionOverload>
	{
		IEnumerable<IFunctionOverload> IFunctionGroup.Overloads
		{
			get
			{
				return Overloads;
			}
		}

		internal GlobalFunctionGroup(Namespace parent, Identifier identifier) :
			base(parent, identifier)
		{
		}

		internal GlobalFunction CreateOverload(IType returnType)
		{
			var overload = new GlobalFunction(Parent, Identifier, returnType);
			AddOverload(overload);
			return overload;
		}

		internal GlobalFunctionTemplate CreateTemplateOverload(IEnumerable<KeyValuePair<Identifier, ITemplateParameterType>> templateParameters)
		{
			var overload = new GlobalFunctionTemplate(Parent, Identifier, templateParameters);
			AddOverload(overload);
			return overload;
		}
	}
}
