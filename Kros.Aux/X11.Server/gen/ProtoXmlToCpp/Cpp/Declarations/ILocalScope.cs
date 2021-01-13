using System;
namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface ILocalScope :
		INameableScope, IScoped<INameableScope>
	{
	}
}
