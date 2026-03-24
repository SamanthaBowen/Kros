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
	public abstract class EnumDeclaration<TParent> :
		IEnumDeclaration
		where TParent : class, INameableScope
	{
		public TParent Parent { get; private set; }
		public Identifier Identifier { get; set; }
		public EnumDefinition Definition { get; private set; } = null;
		public bool IsEnumClass { get; set; }
		public IType UnderlyingType { get; set; }

		IScope IScoped<IScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		internal EnumDeclaration(TParent parent, Identifier identifier, bool isEnumClass, IType underlyingType)
		{
			Parent = parent;
			Identifier = identifier;
			IsEnumClass = isEnumClass;
			UnderlyingType = underlyingType;
		}

		public sealed override string ToString()
		{
			return GetName();
		}

		public string GetName(IScope scope = null)
		{
			if ((Parent == null) || (scope?.IsUsing(Parent) ?? false))
				return Identifier;
			else
				return Parent.GetName(scope) + "::" + Identifier;
		}

		public bool IsUsing(INameable nameable)
		{
			if (this == nameable)
				return true;
			else
				return Parent?.IsUsing(nameable) ?? false;
		}

		public EnumDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new EnumDefinition(this);
			return Definition;
		}

		public EnumDefinition Define(IEnumerable<KeyValuePair<Identifier, int>> values)
		{
			var def = Define();
			def.AddValues(values);
			return def;
		}
	}
}
