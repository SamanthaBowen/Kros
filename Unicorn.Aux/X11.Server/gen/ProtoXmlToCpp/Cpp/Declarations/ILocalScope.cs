using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface ILocalScope :
		INameableScope, IScoped<INameableScope>
	{
	}
}
