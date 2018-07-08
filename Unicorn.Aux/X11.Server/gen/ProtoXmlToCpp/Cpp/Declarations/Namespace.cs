using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Namespace :
		SimpleDeclared, IScope, INamespaceScoped
	{
		public new Namespace Parent
		{
			get
			{
				return (Namespace)base.Parent;
			}
		}

		public NamespaceDefinition Definition { get; private set; } = null;

		public Namespace(Identifier name) :
			this(null, name)
		{
		}

		internal Namespace(Namespace parent, Identifier name) :
			base(parent, name)
		{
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
