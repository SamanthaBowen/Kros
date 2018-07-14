using System;
using System.Collections.Generic;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class FunctionDeclarationGroup<TOverloadDeclaration> :
		IFunctionDeclarationGroup<TOverloadDeclaration>
		where TOverloadDeclaration : IFunctionDeclaration
	{
		private List<TOverloadDeclaration> mOverloads = new List<TOverloadDeclaration>();

		public IEnumerable<TOverloadDeclaration> Overloads
		{
			get
			{
				return mOverloads;
			}
		}

		IEnumerable<IFunctionDeclaration> IFunctionDeclarationGroup.Overloads
		{
			get
			{
				// HACK: ...
				// As you can tell, TOverloadDeclaration implicitly casts to IFunctionDeclaration.
				// Using covariance, so should IEnumerable<TOverloadDeclaration> and IEnumerable<IFunctionDeclaration>.
				// But, doing just "return Overloads;" gives a compile error. So here's a hack.
				return Overloads.Select<TOverloadDeclaration, IFunctionDeclaration>((x) => x);
			}
		}

		public abstract string GetName(IScope scope);

		internal void AddOverload(TOverloadDeclaration overload)
		{
			mOverloads.Add(overload);
		}
	}

	public class FunctionDeclarationGroup<TParent, TOverloadDeclaration> :
		FunctionDeclarationGroup<TOverloadDeclaration>,
		IScoped<TParent>
		where TParent : class, INameableScope
		where TOverloadDeclaration : IFunctionDeclaration
	{
		public TParent Parent { get; private set; }
		public Identifier Identifier { get; private set; }

		internal FunctionDeclarationGroup(TParent parent, Identifier identifier)
		{
			Parent = parent;
			Identifier = identifier;
		}

		public sealed override string ToString()
		{
			return GetName();
		}

		public override sealed string GetName(IScope scope = null)
		{
			if ((Parent == null) || (scope?.IsUsing(Parent) ?? false))
				return Identifier;
			else
				return Parent.GetName(scope) + "::" + Identifier;
		}
	}
}
