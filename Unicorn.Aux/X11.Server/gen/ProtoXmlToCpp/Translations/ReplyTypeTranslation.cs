using System;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class ReplyTypeTranslation :
		StructoidTranslation<X11.ReplyType, Cpp.DeclaredMemberClass>
	{
		public ReplyTypeTranslation(RequestTypeTranslation requestType, X11.ReplyType x11) :
			base(requestType.Protocol, x11, requestType.Cpp.Definition.CreateClass("Reply", ProtoXmlToCpp.Cpp.Accessibility.Public))
		{
			Cpp.Definition.AddBase(requestType.Protocol.CppReplyClass);

			foreach (var member in X11.Members)
				Translate(member);
		}
	}
}
