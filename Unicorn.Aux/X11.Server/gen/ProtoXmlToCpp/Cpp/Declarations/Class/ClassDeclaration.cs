using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class ClassDeclaration<TParent> :
		IClassDeclaration
		where TParent : INameableScope
	{
		public TParent Parent { get; private set; }
		public Identifier Identifier { get; set; }
		public ClassDefinition Definition { get; private set; } = null;
		public ClassType ClassType { get; set; }

		INameableScope IScoped<INameableScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		internal ClassDeclaration(TParent parent, Identifier identifier, ClassType classType)
		{
			Parent = parent;
			Identifier = identifier;
			ClassType = classType;
		}

		public string GetName(IScope scope)
		{
			// TODO: Use scope.

			if (Parent != null)
				return Parent.GetName(scope) + "::" + Identifier;
			else
				return Identifier;
		}

		public ClassDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new ClassDefinition(this);
			return Definition;
		}
	}
}
