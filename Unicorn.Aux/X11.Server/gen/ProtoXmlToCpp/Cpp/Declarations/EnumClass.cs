using System;
using System.Collections.Generic;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class EnumClass :
		SimpleDeclared, INamespaceScoped, IMember, IType
	{
		private Accessibility mAccessibility;
		private IType mUnderlyingType;

		public EnumClassDefinition Definition { get; private set; } = null;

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

		protected bool IsMember
		{
			get
			{
				return (Parent != null) && !(Parent is Namespace);
			}
		}

		public EnumClass(Identifier identifier, IType underlyingType = null) :
			this((Namespace)null, identifier)
		{
		}

		internal EnumClass(Namespace parent, Identifier identifier, IType underlyingType = null) :
		this((IScope)parent, identifier, underlyingType, Accessibility.Default)
		{
		}

		internal EnumClass(Class parent, Identifier identifier, IType underlyingType = null, Accessibility accessibility = Accessibility.Default) :
			this((IScope)parent, identifier, underlyingType, accessibility)
		{
		}

		private EnumClass(IScope parent, Identifier identifier, IType underlyingType, Accessibility accessibility) :
			base(parent, identifier)
		{
			mAccessibility = accessibility;
			mUnderlyingType = underlyingType;
		}

		public EnumClassDefinition Define()
		{
			if (Definition != null)
				throw new InvalidOperationException();

			Definition = new EnumClassDefinition(this);
			return Definition;
		}

		public EnumClassDefinition Define(IEnumerable<KeyValuePair<string, int>> enumValues)
		{
			var definition = Define();
			definition.AddValues(enumValues);
			return definition;
		}
	}
}
