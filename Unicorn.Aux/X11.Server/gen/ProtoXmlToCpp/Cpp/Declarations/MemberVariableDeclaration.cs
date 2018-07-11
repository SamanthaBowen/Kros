using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class MemberVariableDeclaration :
		VariableDeclaration<IClassDeclaration>, IMemberDeclaration /* TODO: Variable? */
	{
		private bool mIsStatic;

		public Accessibility Accessibility { get; set; }

		public bool IsStatic
		{
			get
			{
				return mIsStatic;
			}
			set
			{
				if ((value == false) && (mDefinition != null))
					throw new InvalidOperationException("Non-Static Member Variables cannot have a definition.");

				mIsStatic = value;
			}
		}

		public VariableDefinition Definition
		{
			get
			{
				return mDefinition;
			}
		}

		internal MemberVariableDeclaration(IClassDeclaration parent, Identifier identifier, IType type, bool isStatic, Accessibility accessibility) :
			base(parent, identifier, type)
		{
			Accessibility = accessibility;
			IsStatic = isStatic;
		}

		public new VariableDefinition Define()
		{
			if (!mIsStatic)
				throw new InvalidOperationException("Non-Static Member Variables cannot have a definition.");

			return base.Define();
		}
	}
}
