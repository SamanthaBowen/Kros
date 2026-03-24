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
	/// <summary>
	/// Represents a C++ namespace.
	/// </summary>
	public class Namespace :
		IGlobalDeclaration, INameableScope
	{
		public Namespace Parent { get; private set; }
		public Identifier Identifier { get; set; }
		public NamespaceDefinition Definition { get; private set; } = null;

		IScope IScoped<IScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		public Namespace(Identifier identifier) :
			this(null, identifier)
		{
		}

		internal Namespace(Namespace parent, Identifier identifier)
		{
			Parent = parent;
			Identifier = identifier;
		}

		public override string ToString()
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

		public NamespaceDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new NamespaceDefinition(this);
			return Definition;
		}

		public Namespace GetNamespace(Identifier identifier)
		{
			return Definition.Children.FirstOrDefault((x) => (x.Identifier == identifier) && (x is Namespace)) as Namespace;
		}

		public GlobalFunctionGroup GetFunctionGroup(Identifier identifier)
		{
			return Definition.GetFunctionGroup(identifier);
		}
	}
}
