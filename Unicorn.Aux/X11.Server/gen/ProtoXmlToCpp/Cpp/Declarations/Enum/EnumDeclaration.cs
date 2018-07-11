using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class EnumDeclaration<TParent> :
		IEnumDeclaration
		where TParent : INameableScope
	{
		public TParent Parent { get; private set; }
		public Identifier Identifier { get; set; }
		public EnumDefinition Definition { get; private set; } = null;
		public bool IsEnumClass { get; set; }

		INameableScope IScoped<INameableScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		internal EnumDeclaration(TParent parent, Identifier identifier, bool isEnumClass)
		{
			Parent = parent;
			Identifier = identifier;
			IsEnumClass = isEnumClass;
		}

		public string GetName(IScope scope)
		{
			// TODO: Use scope.

			if (Parent != null)
				return Parent.GetName(scope) + "::" + Identifier;
			else
				return Identifier;
		}

		public EnumDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new EnumDefinition(this);
			return Definition;
		}
	}
}
