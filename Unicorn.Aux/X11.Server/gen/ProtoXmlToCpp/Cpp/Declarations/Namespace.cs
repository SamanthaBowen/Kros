using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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

		INameableScope IScoped<INameableScope>.Parent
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
			return Definition?.Children.FirstOrDefault((x) => (x.Identifier == identifier) && (x is Namespace)) as Namespace;
		}

		public GlobalFunctionGroup GetFunctionGroup(Identifier identifier)
		{
			return Definition?.GetFunctionGroup(identifier);
		}
	}
}
