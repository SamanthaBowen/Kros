using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class LocalVariable :
		VariableDeclaration<LocalScopeStatement>, ILocalVariable
	{
		IScope IScoped<IScope>.Parent
		{
			get
			{
				return Parent;
			}
		}

		public VariableDefinition Definition
		{
			get
			{
				return mDefinition;
			}
		}

		internal LocalVariable(LocalScopeStatement parent, Identifier identifier, IType type) :
			base(parent, identifier, type)
		{
		}

		public new VariableDefinition Define()
		{
			throw new InvalidOperationException();
		}
	}
}
