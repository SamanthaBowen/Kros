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
	public class ClientMessageDataTranslation :
		IDataTypeTranslation<X11.Union, Cpp.IType>
	{
		private Cpp.Expression mFormatExpression;

		public ProtocolTranslation Protocol { get; private set; }
		public X11.Union X11Type { get; private set; }
		public Cpp.IType CppType { get; private set; }

		public ClientMessageDataTranslation(ProtocolTranslation protocol, Cpp.Expression formatExpression)
		{
			if (formatExpression == null)
				throw new ArgumentNullException();

			Protocol = protocol;
			mFormatExpression = formatExpression;

			X11Type = (X11.Union)Protocol.X11.TypesByName["ClientMessageData"];
			CppType = GenerateCppType();
		}

		private Cpp.IType GenerateCppType()
		{
			return Protocol.CppEnvironment.StdVariant.MakeInstance
			(
				MakeStdArrayType(Protocol.CppEnvironment.UInt8, 20),
				MakeStdArrayType(Protocol.CppEnvironment.UInt16, 10),
				MakeStdArrayType(Protocol.CppEnvironment.UInt32, 5)
			);
		}

		private IType MakeStdArrayType(Cpp.IType element, int length)
		{
			return Protocol.CppEnvironment.StdArray.MakeInstance(element, new Literal(length));
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			var switch_ = body.AddSwitch(mFormatExpression);

			CreateReadCase(switch_, 8, 0, blobReader, inRef);
			CreateReadCase(switch_, 16, 1, blobReader, inRef);
			CreateReadCase(switch_, 32, 2, blobReader, inRef);

			// TODO:
			switch_.AddDefault().AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}

		private Cpp.SwitchCase CreateReadCase(Cpp.Switch switch_, int format, int variantIndex, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			var case_ = switch_.AddCase(format);
			var intermediate = Protocol.CppEnvironment.StdGet.MakeInstance(new Literal(variantIndex)).Refer().Call(inRef);

			case_.AddStatement(blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call(intermediate));
			return case_;
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			var switch_ = body.AddSwitch(mFormatExpression);

			CreateWriteCase(switch_, 8, 0, blobWriter, outValue);
			CreateWriteCase(switch_, 16, 1, blobWriter, outValue);
			CreateWriteCase(switch_, 32, 2, blobWriter, outValue);

			// TODO:
			switch_.AddDefault().AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}

		private Cpp.SwitchCase CreateWriteCase(Cpp.Switch switch_, int format, int variantIndex, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			var case_ = switch_.AddCase(format);
			var intermediate = Protocol.CppEnvironment.StdGet.MakeInstance(new Literal(variantIndex)).Refer().Call(outValue);

			case_.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(intermediate));
			return case_;
		}
	}
}
