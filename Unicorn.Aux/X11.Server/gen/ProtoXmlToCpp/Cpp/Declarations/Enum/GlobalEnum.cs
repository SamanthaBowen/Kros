using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class GlobalEnum :
		EnumDeclaration<Namespace>, IGlobalDeclaration, IType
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
			this(null, identifier, isEnumClass)
		{
		}

		internal GlobalEnum(Namespace parent, Identifier identifier, bool isEnumClass) :
			base(parent, identifier, isEnumClass)
		{
		}

		public string GetBaseName(IScope scope = null)
		{
			return GetName(scope);
		}
	}
}
