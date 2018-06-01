using System;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public enum Accessibility
	{
		Default,
		Public,
		Protected,
		Private
	}

	public static class AccessibilityUtilities
	{
		public static string GetKeyword(this Accessibility accessibility)
		{
			switch (accessibility)
			{
				case Accessibility.Default:
					return "";
				case Accessibility.Public:
					return "public";
				case Accessibility.Protected:
					return "protected";
				case Accessibility.Private:
					return "private";
				default:
					return "";
			}
		}
	}
}
