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
	public abstract class VariableDeclaration<TParent> :
		IVariableDeclaration
		where TParent : class, INameableScope
	{
		protected VariableDefinition mDefinition;

		public TParent Parent { get; private set; }
		public Identifier Identifier { get; set; }
		public IType Type { get; set; }

		IScope IScoped<IScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		internal VariableDeclaration(TParent parent, Identifier identifier, IType type)
		{
			Parent = parent;
			Identifier = identifier;
			Type = type;
		}

		public sealed override string ToString()
		{
			return GetName();
		}

		public string GetName(IScope scope = null)
		{
			if ((scope != null) && (scope.IsUsing(this) || scope.IsUsing(Parent)))
				return Identifier;
			else if (Parent == null)
				return Identifier;
			else
				return Parent.GetName(scope) + "::" + Identifier;
		}

		protected VariableDefinition Define()
		{
			if (mDefinition != null)
				throw new InvalidOperationException();

			mDefinition = new VariableDefinition(this);
			return mDefinition;
		}
	}
}
