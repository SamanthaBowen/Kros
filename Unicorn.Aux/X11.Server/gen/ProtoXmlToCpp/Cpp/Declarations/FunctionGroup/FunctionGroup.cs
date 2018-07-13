using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class FunctionGroup<TParent, TFunctionDeclaration> :
		IScoped<TParent>, INameable
		where TParent : class, INameableScope
		where TFunctionDeclaration : class, IFunctionDeclaration
	{
		private List<TFunctionDeclaration> mOverloads = new List<TFunctionDeclaration>();

		public TParent Parent { get; private set; }
		public Identifier Identifier { get; private set; }

		public IEnumerable<TFunctionDeclaration> Overloads
		{
			get
			{
				return mOverloads;
			}
		}

		internal FunctionGroup(TParent parent, Identifier identifier)
		{
			Parent = parent;
			Identifier = identifier;
		}

		internal void AddOverload(TFunctionDeclaration overload)
		{
			mOverloads.Add(overload);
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
	}
}
