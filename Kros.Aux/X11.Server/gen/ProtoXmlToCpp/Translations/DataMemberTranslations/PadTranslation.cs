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
using System.Globalization;

using Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class PadTranslation :
		IDataMemberTranslation<X11.Pad>
	{
		private IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> mStructoid;
		private uint mPadId;
		private Cpp.IDeclaredMemberVariable mCppMember;

		public ProtocolTranslation Protocol
		{
			get
			{
				return mStructoid.Protocol;
			}
		}

		public X11.Pad X11Member { get; private set; }

		X11.Member IDataMemberTranslation.X11Member => X11Member;

		public PadTranslation(IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> structoid, X11.Pad x11, uint padId)
		{
			mStructoid = structoid;
			X11Member = x11;
			mPadId = padId;

			GenerateCppMember();
		}

		private void GenerateCppMember()
		{
			Cpp.Identifier identifier = mStructoid.Protocol.GetCppPrivateFieldId("Pad" + mPadId.ToString(CultureInfo.InvariantCulture));
			Cpp.IType type;

			if (X11Member.Size.HasValue)
			{
				type = Protocol.CppEnvironment.UInt8.MakeArrayType(X11Member.Size.Value);
				mCppMember = mStructoid.CppType.Definition.CreateVariable(identifier, type);
			}
			else if (X11Member.Align.HasValue)
			{
				// TODO: Implement.
			}
			else
				throw new NotSupportedException();
		}

		public void AppendReadStatements(Body body, Expression server, Expression blobReader, Expression inStructRef)
		{
			if (X11Member.Align.HasValue)
				body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
			else
				body.AddStatement(blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call(mCppMember.Refer()));
		}

		public void AppendWriteStatements(Body body, Expression server, Expression blobWriter, Expression outStructValue)
		{
			if (X11Member.Align.HasValue)
				body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
			else
				body.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(mCppMember.Refer()));
		}
	}
}
