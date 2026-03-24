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
	public class DeclareLocalVariable :
		DeclareLocal<ILocalVariable>
	{
		public Identifier Identifier
		{
			get
			{
				return Declaration.Identifier;
			}
		}

		public IType Type
		{
			get
			{
				return Declaration.Type;
			}
		}

		internal DeclareLocalVariable(LocalScopeStatement parent, Identifier identifier, IType type) :
			base(parent, new LocalVariable(parent, identifier, type))
		{
		}

		public override string ToString(IScope scope, int indent)
		{
			StringBuilder builder = new StringBuilder();

			builder.Append('\t', indent);
			builder.Append(Type.GetBaseName(scope)).Append(" ").Append(Type.Prefix);
			builder.Append(Identifier).Append(Type.Suffix).Append(";");

			return builder.ToString();
		}
	}
}
