using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class StubTranslation :
		IDataTypeTranslation<X11.IType, Cpp.IDeclaredClass>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.IType X11Type { get; private set; }
		public Cpp.IDeclaredClass CppType { get; private set; }

		public StubTranslation(ProtocolTranslation protocol, X11.IType x11)
		{
			Protocol = protocol;

			X11Type = x11;
			CppType = Protocol.Cpp.Protocol.Definition.CreateClass(Protocol.GetCppId(x11));
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}
	}
}
