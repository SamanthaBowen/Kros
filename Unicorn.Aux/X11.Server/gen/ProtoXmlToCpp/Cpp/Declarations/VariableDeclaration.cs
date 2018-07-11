using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class VariableDeclaration<TParent> :
		IVariableDeclaration
		where TParent : INameableScope
	{
		protected VariableDefinition mDefinition;

		public TParent Parent { get; private set; }
		public Identifier Identifier { get; set; }
		public IType Type { get; set; }

		INameableScope IScoped<INameableScope>.Parent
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

		public string GetName(IScope scope)
		{
			// TODO: Use scope.

			if (Parent != null)
				return Parent.GetName(scope) + "::" + Identifier;
			else
				return Identifier;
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
