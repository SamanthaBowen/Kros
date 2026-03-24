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
	public abstract class StructoidTranslation<TX11, TCpp> :
		IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass>
		where TX11 : X11.IStructoid
        where TCpp : Cpp.IDeclaredClass
	{
		private Cpp.IDeclaredMemberFunction mRead;
		private Cpp.Parameter mReadServerParam;
		private Cpp.Parameter mReadReaderParam;
		private Cpp.Parameter mReadInParam;
		private Cpp.IDeclaredMemberFunction mWrite;
		private Cpp.Parameter mWriteServerParam;
		private Cpp.Parameter mWriteWriterParam;
		private Cpp.Parameter mWriteOutParam;
		private List<IDataMemberTranslation<X11.Member>> mMemberTranslations = new List<IDataMemberTranslation<X11.Member>>();

		public ProtocolTranslation Protocol { get; private set; }
		public TX11 X11Type { get; private set; }
		public TCpp CppType { get; private set; }

		X11.IStructoid IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass>.X11Type
		{
			get
			{
				return X11Type;
			}
		}

		Cpp.IDeclaredClass IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass>.CppType
		{
			get
			{
				return CppType;
			}
		}

		uint mPadCount = 0;

		protected StructoidTranslation(ProtocolTranslation protocol, TX11 x11, TCpp cpp)
		{
			Protocol = protocol;
			X11Type = x11;
			CppType = cpp;
			CppType.Define();

			mRead =
				CppType.Definition.CreateFunction
				(
					"Read", true, Cpp.Accessibility.Public,
					Protocol.CppEnvironment.Void
				);
			mReadServerParam = mRead.AddParameter("server", Protocol.Cpp.KrosAuxX11.Server.MakeReferenceType());
			mReadReaderParam = mRead.AddParameter("reader", Protocol.Cpp.LowProtocol.BlobReader.MakeReferenceType());
			mReadInParam = mRead.AddParameter("in", CppType.MakeReferenceType());

			mRead.Define();

			mWrite =
				CppType.Definition.CreateFunction
				(
					"Write", true, Cpp.Accessibility.Public,
					Protocol.CppEnvironment.Void
				);
			mWriteServerParam = mWrite.AddParameter("server", Protocol.Cpp.KrosAuxX11.Server.MakeReferenceType());
			mWriteWriterParam = mWrite.AddParameter("writer", Protocol.Cpp.LowProtocol.BlobWriter.MakeReferenceType());
			mWriteOutParam = mWrite.AddParameter("out", CppType.MakeConstRefType());

			mWrite.Define();
		}

		protected void TranslateMembers()
		{
			foreach (var member in X11Type.Members)
				Translate(member);

			foreach (var member in mMemberTranslations)
			{
				member.AppendReadStatements(mRead.Definition.Body, mReadServerParam.Refer(), mReadReaderParam.Refer(), mReadInParam.Refer());
				member.AppendWriteStatements(mWrite.Definition.Body, mWriteServerParam.Refer(), mWriteWriterParam.Refer(), mWriteOutParam.Refer());
			}
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			body.AddStatement(CppType.GetFunctionGroup("Read").Refer().Call(server, blobReader, inRef));
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			body.AddStatement(CppType.GetFunctionGroup("Write").Refer().Call(server, blobWriter, outValue));
		}

		protected uint GenerateNewPadNumber()
		{
			return mPadCount++;
		}

		private void Translate(X11.Member member)
		{
			if (member is X11.ExpressedField)
				throw new NotImplementedException();
			else if (member is X11.Field)
				Translate((X11.Field)member);
			else if (member is X11.List)
				Translate((X11.List)member);
			else if (member is X11.Pad)
				Translate((X11.Pad)member);
			else if (member is X11.Switch)
				Translate((X11.Switch)member);
			else
				throw new NotSupportedException();
		}

		private void Translate(X11.ExpressedField field, bool optional)
		{
			// TODO: Might require manual intervention.

			Cpp.IType type = Protocol.ToCpp(field.Type);

			if (optional)
				type = Protocol.CppEnvironment.StdOptional.MakeInstance(type);

			CppType.Definition.CreateVariable(Protocol.GetCppPrivateFieldId(field.Name), type);
		}

		private void Translate(X11.Field field)
		{
			mMemberTranslations.Add(new FieldTranslation(this, field));
		}

		private void Translate(X11.List list)
		{
			mMemberTranslations.Add(new ListTranslation(this, list));
		}

		protected virtual void Translate(X11.Pad pad)
		{
			mMemberTranslations.Add(new PadTranslation(this, pad, GenerateNewPadNumber()));
		}

		private void Translate(X11.Switch switch_)
		{
			mMemberTranslations.Add(new SwitchTranslation(this, switch_));
		}
	}
}
