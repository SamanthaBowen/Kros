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

		public Cpp.Statement MakeReadStatement(Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			// TODO: Return "throw std::logic_error();".
			throw new NotImplementedException();
		}

		public Cpp.Statement MakeWriteStatement(Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			// TODO: Return "throw std::logic_error();".
			throw new NotImplementedException();
		}
	}
}
