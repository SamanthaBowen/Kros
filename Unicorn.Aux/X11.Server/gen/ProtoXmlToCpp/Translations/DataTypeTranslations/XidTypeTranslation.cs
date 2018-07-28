using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class XidTypeTranslation :
		IDataTypeTranslation<X11.XidType, Cpp.IType>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.XidType X11Type { get; private set; }
		public Cpp.IType CppType { get; private set; }

		private Cpp.GlobalClass mCppClass;

		public XidTypeTranslation(ProtocolTranslation protocol, X11.XidType x11)
		{
			Protocol = protocol;

			X11Type = x11;
			mCppClass = protocol.Cpp.Protocol.Definition.CreateClass(protocol.GetCppId(x11));
			CppType = mCppClass.MakePointerType();
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			// TODO: Implement for real.
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			// TODO: Implement for real.
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}
	}
}
