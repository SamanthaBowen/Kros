/*
	ProtoXmlToCpp
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

using System;
using System.Collections.Generic;
using System.Linq;

using Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public enum BlobIoMethod
	{
		NotSupported,
		Direct,
		Static,
		Instance,
		StaticWithServer
	}

	public class SimpleDataTypeTranslation :
		IDataTypeTranslation<X11.IType, Cpp.IType>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.IType X11Type { get; private set; }
		public Cpp.IType CppType { get; private set; }
		public BlobIoMethod BlobIoMethod { get; private set; }

		public SimpleDataTypeTranslation(ProtocolTranslation protocol, X11.IType x11, Cpp.IType cpp, BlobIoMethod blobIoMethod)
		{
			Protocol = protocol;

			X11Type = x11;
			CppType = cpp;
			BlobIoMethod = blobIoMethod;

			switch (BlobIoMethod)
			{
				case BlobIoMethod.Static:
				case BlobIoMethod.Instance:
				case BlobIoMethod.StaticWithServer:
					if (!(cpp is IClass))
						throw new ArgumentException("Given Blob IO method not valid for C++ non-class types.");
					break;
				default:
					break;
			}
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			switch (BlobIoMethod)
			{
				case BlobIoMethod.NotSupported:
					body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
					break;
				case BlobIoMethod.Direct:
					body.AddStatement(blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call(inRef));
					break;
				case BlobIoMethod.Static:
					body.AddStatement(((IClass)CppType).GetFunctionGroup("Read").Refer().Call(blobReader, inRef));
					break;
				case BlobIoMethod.Instance:
					body.AddStatement(inRef.Access(((IClass)CppType).GetFunctionGroup("Read")).Call(blobReader));
					break;
				case BlobIoMethod.StaticWithServer:
					body.AddStatement(((IClass)CppType).GetFunctionGroup("Read").Refer().Call(server, blobReader, inRef));
					break;
			}
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			switch (BlobIoMethod)
			{
				case BlobIoMethod.NotSupported:
					body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
					break;
				case BlobIoMethod.Direct:
					body.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(outValue));
					break;
				case BlobIoMethod.Static:
					body.AddStatement(((IClass)CppType).GetFunctionGroup("Write").Refer().Call(blobWriter, outValue));
					break;
				case BlobIoMethod.Instance:
					body.AddStatement(outValue.Access(((IClass)CppType).GetFunctionGroup("Write")).Call(blobWriter));
					break;
				case BlobIoMethod.StaticWithServer:
					body.AddStatement(((IClass)CppType).GetFunctionGroup("Write").Refer().Call(server, blobWriter, outValue));
					break;
			}
		}
	}
}
