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
	public class GlobalFunction :
		FunctionDeclaration<Namespace>, IGlobalFunctionOverload, IFunction
	{
		public GlobalFunction(Identifier identifier, IType returnType) :
			this(null, identifier, returnType)
		{
		}

		public GlobalFunction(Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters) :
			this(null, identifier, returnType, parameters)
		{
		}

		internal GlobalFunction(Namespace parent, Identifier identifier, IType returnType) :
			base(parent, identifier, returnType)
		{
		}

		internal GlobalFunction(Namespace parent, Identifier identifier, IType returnType, IEnumerable<KeyValuePair<Identifier, IType>> parameters) :
			base(parent, identifier, returnType, parameters)
		{
		}
	}
}
