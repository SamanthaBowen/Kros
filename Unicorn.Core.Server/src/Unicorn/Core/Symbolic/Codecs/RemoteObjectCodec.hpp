#ifndef Unicorn_Core_Symbolic_Codecs_RemoteObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RemoteObjectCodec_hpp

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/RemoteObject.hpp"
#include "Unicorn/Core/Symbolic/Codecs/RemoteReferenceCodec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <boost::endian::order EncodedOrder = boost::endian::order::native>
	class RemoteObjectCodec
	{
		public:
			constexpr RemoteObjectCodec() = default;

			template <typename U, typename In>
			U Read(In &in) const
			{
				// Read from Domain to System

				throw std::logic_error("Not yet implemented.");

				auto ref = RemoteReferenceCodec<EncodedOrder>().template Read<RemoteReference>(in);

				/* TODO:
				auto domain = Context::GetCurrent()->GetDomain();
				std::shared_ptr<RemoteObject> obj;

				if (ref.Domain == domain.get())
				{
					obj = domain->GetOrCreateRemoteObject(ref);
					domain->HostObject(obj);
				}
				else
					obj = domain->GetRemoteObject(ref);

				return U(obj);
				*/
			}

			static constexpr size_t GetWriteSize()
			{
				return RemoteReferenceCodec().GetWriteSize();
			}

			constexpr size_t GetWriteSize(const std::shared_ptr<RemoteObject> &obj) const
			{
				return GetWriteSize();
			}

			template <typename Out>
			void Write(const std::shared_ptr<RemoteObject> &obj, Out &out) const
			{
				// Write to Domain from System

				throw std::logic_error("Not yet implemented.");

				auto ref = Context::GetCurrent()->GetRemoteReference(obj);

				// TODO: Context::GetCurrent()->GetDomain()->UseRemoteObject(obj);

				RemoteReferenceCodec<EncodedOrder>().Write(ref, out);
			}
	};
}
}
}
}

#endif
