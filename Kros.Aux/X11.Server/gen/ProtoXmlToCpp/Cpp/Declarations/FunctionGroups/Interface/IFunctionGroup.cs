using System;
using System.Collections.Generic;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IFunctionGroup :
		IReferable
	{
		IEnumerable<IFunctionOverload> Overloads { get; }
	}

	public interface IFunctionGroup<out TOverload> :
		IFunctionGroup
		where TOverload : IFunctionOverload
	{
		new IEnumerable<TOverload> Overloads { get; }
	}
}
