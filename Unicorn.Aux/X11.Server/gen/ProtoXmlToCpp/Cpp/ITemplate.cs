using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface ITemplate<out T>
	{
		Identifier Identifier { get; }
	}
}
