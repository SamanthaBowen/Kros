using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalEnum :
		EnumDeclaration<Namespace>, IGlobalDeclaration, IDeclaredEnum
	{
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

		public GlobalEnum(Identifier identifier, bool isEnumClass = true) :
			this(null, identifier, isEnumClass, null)
		{
		}

		internal GlobalEnum(Namespace parent, Identifier identifier, bool isEnumClass, IType underlyingType = null) :
			base(parent, identifier, isEnumClass, underlyingType)
		{
		}

		public string GetBaseName(IScope scope = null)
		{
			return GetName(scope);
		}
	}
}
