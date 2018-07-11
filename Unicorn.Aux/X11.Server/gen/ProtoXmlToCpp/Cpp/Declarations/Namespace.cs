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

		public string GetName(IScope scope)
		{
			// TODO: Use scope.

			if (Parent != null)
				return Parent.GetName(scope) + "::" + Identifier;
			else
				return Identifier;
		}

		public NamespaceDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new NamespaceDefinition(this);
			return Definition;
		}

		public Namespace GetNamespace(Identifier id)
		{
			return Definition?.Children.FirstOrDefault((x) => (x.Identifier == id) && (x is Namespace)) as Namespace;
		}
	}
}
