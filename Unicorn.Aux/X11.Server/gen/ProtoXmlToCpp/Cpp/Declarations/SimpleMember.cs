using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public abstract class SimpleMember :
		SimpleDeclared, IMember
	{
		private Accessibility mAccessibility;
		private bool mIsStatic;

		public Accessibility Accessibility
		{
			get
			{
				return mAccessibility;
			}
			set
			{
				if (!IsMember)
					throw new InvalidOperationException();

				mAccessibility = value;
			}
		}

		public bool IsStatic
		{
			get
			{
				return mIsStatic;
			}
			set
			{
				if (!IsMember)
					throw new InvalidOperationException();

				mIsStatic = value;
			}
		}

		protected bool IsMember
		{
			get
			{
				return (Parent != null) && !(Parent is Namespace);
			}
		}

		protected SimpleMember(Namespace parent, Identifier identifier) :
			this((IScope)parent, identifier, true, Accessibility.Default)
		{
		}

		protected SimpleMember(Class parent, Identifier identifier, bool isStatic, Accessibility accessibility) :
			this((IScope)parent, identifier, isStatic, accessibility)
		{
		}

		private SimpleMember(IScope parent, Identifier identifier, bool isStatic, Accessibility accessibility) :
			base(parent, identifier)
		{
			mAccessibility = accessibility;
			mIsStatic = isStatic;
		}
	}
}
