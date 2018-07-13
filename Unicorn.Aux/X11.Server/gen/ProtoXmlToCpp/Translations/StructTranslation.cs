using System;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class StructTranslation :
		StructoidTranslation<X11.Struct, Cpp.GlobalClass>,
		IDataTypeTranslation<X11.Struct, Cpp.GlobalClass>
	{
		private Cpp.MemberFunctionGroup mRead;
		private Cpp.MemberFunctionGroup mWrite;

		public StructTranslation(ProtocolTranslation protocol, X11.Struct x11) :
			base(protocol, x11, protocol.CppProtocolNamespace.Definition.CreateStruct(protocol.GetCppId(x11)))
		{
			var read = CppType.Definition.CreateFunction("Read", protocol.CppEnvironment.Void, true, Accessibility.Public);


			foreach (var member in X11Type.Members)
				Translate(member);
		}

		public Cpp.Statement MakeReadStatement(Cpp.Expression blob, Cpp.Reference outRef)
		{
			return mRead.Refer().Call(blob, outRef);
		}

		public Cpp.Statement MakeWriteStatement(Cpp.Expression blob, Cpp.Expression inValue)
		{
			return mWrite.Refer().Call(blob, inValue);
		}
	}
}
