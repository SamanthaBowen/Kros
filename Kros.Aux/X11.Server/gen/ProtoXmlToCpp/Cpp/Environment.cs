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

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public class Environment
	{
		public readonly Primitive Void = new Primitive("void");
		public readonly Primitive Char = new Primitive("char");
		public readonly Primitive Char16 = new Primitive("char16_t");
		public readonly Primitive Bool = new Primitive("bool");
		public readonly Primitive Int8 = new Primitive("int8_t");
		public readonly Primitive Int16 = new Primitive("int16_t");
		public readonly Primitive Int32 = new Primitive("int32_t");
		public readonly Primitive Int64 = new Primitive("int64_t");
		public readonly Primitive UInt8 = new Primitive("uint8_t");
		public readonly Primitive UInt16 = new Primitive("uint16_t");
		public readonly Primitive UInt32 = new Primitive("uint32_t");
		public readonly Primitive UInt64 = new Primitive("uint64_t");

		public readonly Primitive Int = new Primitive("int");
		public readonly Primitive Size = new Primitive("size_t");

		public readonly Namespace Std = new Namespace("std");

		// General
		public readonly GlobalFunctionGroup StdGet;

		// <arrray>
		public readonly IClassTemplate StdArray;

		// <chrono>
		public readonly Namespace StdChrono;
		public readonly GlobalClass StdChronoSteadyClock;
		public readonly DeclaredMemberClass StdChronoSteadyClockTimePoint;

		// <stdexcept>
		public readonly IClass StdLogicError;

		// <string>
		public readonly IDeclaredClass StdString;
		public readonly IMemberFunctionGroup StdStringData;
		public readonly IMemberFunctionGroup StdStringLength;
		public readonly IMemberFunctionGroup StdStringResize;
		public readonly IClass StdU16String;
		public readonly IClass StdU32String;
		public readonly GlobalFunctionGroup StdToString;

		// <variant>
		public readonly IClassTemplate StdVariant;

		public readonly IClassTemplate StdVector;
		public readonly IClassTemplate StdOptional;
		public readonly IClassTemplate StdSharedPtr;

		public Environment()
		{
			Std.Define();

			StdArray = Std.Definition.CreateClassTemplate("array");
			// TODO: Add Template Params

			StdChrono = Std.Definition.CreateNamespace("chrono");
			StdChrono.Define();
			StdChronoSteadyClock = StdChrono.Definition.CreateClass("steady_clock");
			StdChronoSteadyClock.Define();
			StdChronoSteadyClockTimePoint = StdChronoSteadyClock.Definition.CreateClass("time_point");

			StdLogicError = Std.Definition.CreateClass("logic_error");

			StdString = Std.Definition.CreateClass("string");
			StdU16String = Std.Definition.CreateClass("u16string");
			StdU32String = Std.Definition.CreateClass("u32string");

			StdString.Define();
			StdString.Definition.CreateFunction("data", Char.MakePointerType());
			StdString.Definition.CreateFunction("length", Size);
			StdString.Definition.CreateFunction("resize", Void, new KeyValuePair<Identifier, IType>("count", Size));

			StdStringData = StdString.GetFunctionGroup("data");
			StdStringLength = StdString.GetFunctionGroup("length");
			StdStringResize = StdString.GetFunctionGroup("resize");

			Std.Definition.CreateFunction("to_string", StdString).AddParameter("value", Int);
			StdToString = Std.GetFunctionGroup("to_string");

			StdVariant = Std.Definition.CreateClassTemplate("variant");
			// TODO: Add Template Parameters.
			Std.Definition.CreateFunctionTemplate
			(
				"get",
				new KeyValuePair<Identifier, ITemplateParameterType>("I", Size),
				new KeyValuePair<Identifier, ITemplateParameterType>("Types", new TypenameType().MakeTemplateVariadic())
			);

			StdVector = Std.Definition.CreateClassTemplate("vector");
			StdOptional = Std.Definition.CreateClassTemplate("optional");
			StdSharedPtr = Std.Definition.CreateClassTemplate("shared_ptr");
			// TODO: Add Template Parameters.

			StdGet = Std.GetFunctionGroup("get");
		}

		public IType GetEnumAutoUnderlyingType(int min, int max)
		{
			return GetEnumAutoUnderlyingType((long)min, (ulong)max);
		}

		public IType GetEnumAutoUnderlyingType(long min, ulong max)
		{
			if (min < 0)
			{
				if (max > System.Int64.MaxValue)
					throw new ArgumentOutOfRangeException();
				else if (max > System.Int32.MaxValue)
					return Int64;
				else if (max > (ulong)System.Int16.MaxValue)
					return Int32;
				else if (max > (ulong)System.SByte.MaxValue)
					return Int16;
				else
					return Int8;
			}
			else
			{
				if (max > System.UInt64.MaxValue)
					throw new ArgumentOutOfRangeException();
				else if (max > System.UInt32.MaxValue)
					return UInt64;
				else if (max > System.UInt16.MaxValue)
					return UInt32;
				else if (max > System.Byte.MaxValue)
					return UInt16;
				else
					return UInt8;
			}
		}
	}
}
