using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class DeclareLocal<TLocalDeclaration> :
		Statement
		where TLocalDeclaration : ILocalDeclaration
	{
		protected LocalScopeStatement Parent { get; private set; }
		public TLocalDeclaration Declaration { get; private set; }

		internal DeclareLocal(LocalScopeStatement parent, TLocalDeclaration declaration)
		{
			Parent = parent;
			Declaration = declaration;

			parent.AddDeclaration(Declaration);
		}
	}
}
