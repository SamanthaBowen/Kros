using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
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
