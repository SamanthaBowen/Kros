using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public enum ClassType
	{
		Class,
		Struct
	}

	public static class ClassTypeUtilities
	{
		public static string GetKeyword(this ClassType classType)
		{
			switch (classType)
			{
				case ClassType.Class:
					return "class";
				case ClassType.Struct:
					return "struct";
				default:
					return "class";
			}
		}
	}

	public class Class :
		SimpleDeclared, IScope, INamespaceScoped, IMember, IType
	{
		private Accessibility mAccessibility;

		public ClassDefinition Definition { get; private set; }

		public string BaseName
		{
			get
			{
				return Identifier;
			}
		}

		public string Prefix
		{
			get
			{
				return "";
			}
		}

		public string Suffix
		{
			get
			{
				return "";
			}
		}

		public ClassType ClassType { get; set; }

		public Accessibility Accessibility
		{
			get
			{
				return mAccessibility;
			}
			set
			{
				if (!IsMember && value != Accessibility.Default)
					throw new InvalidOperationException();

				mAccessibility = value;
			}
		}

		protected bool IsMember
		{
			get
			{
				return (Parent != null) && !(Parent is Namespace);
			}
		}

		public Class(Identifier identifier, ClassType classType = ClassType.Class) :
			this((Namespace)null, identifier)
		{
		}

		internal Class(Namespace parent, Identifier identifier, ClassType classType = ClassType.Class) :
			this((IScope)parent, identifier, classType, Accessibility.Default)
		{
		}

		internal Class(Class parent, Identifier identifier, ClassType classType = ClassType.Class, Accessibility accessibility = Accessibility.Default) :
			this((IScope)parent, identifier, classType, accessibility)
		{
		}

		private Class(IScope parent, Identifier identifier, ClassType classType, Accessibility accessibility) :
			base(parent, identifier)
		{
			Accessibility = accessibility;
			ClassType = classType;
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
