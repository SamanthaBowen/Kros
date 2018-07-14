using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class StructTranslation :
		StructoidTranslation<X11.Struct, Cpp.GlobalClass>,
		IDataTypeTranslation<X11.Struct, Cpp.GlobalClass>
	{
		public StructTranslation(ProtocolTranslation protocol, X11.Struct x11) :
			base(protocol, x11, protocol.Cpp.Protocol.Definition.CreateStruct(protocol.GetCppId(x11)))
		{
			foreach (var member in X11Type.Members)
				Translate(member);
		}

		public Cpp.Statement MakeReadStatement(Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			return CppType.GetFunctionGroup("Read").Refer().Call(blobReader, inRef);
		}

		public Cpp.Statement MakeWriteStatement(Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			return CppType.GetFunctionGroup("Write").Refer().Call(blobWriter, outValue);
		}
	}
}
