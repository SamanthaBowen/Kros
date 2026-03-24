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
	public abstract class DeclareLocal<TLocalDeclaration> :
		Statement
		where TLocalDeclaration : ILocalDeclaration
	{
		protected LocalScopeStatement Parent { get; private set; }
		public TLocalDeclaration Declaration { get; private set; }

		internal DeclareLocal(LocalScopeStatement parent, TLocalDeclaration declaration)
		{
			Parent = parent;
			Declaration = declaration;

			parent.AddDeclaration(Declaration);
		}
	}
}
