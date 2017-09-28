#ifndef Unicorn_Core_Symbolic_Codecs_RemoteObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RemoteObjectCodec_hpp

#include "RemoteReferenceCodec.hpp"
#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class RemoteObjectCodec
	{
		private:
			const std::shared_ptr<Context> mContext;
		public:
			RemoteObjectCodec(const std::shared_ptr<Context> &context) :
				mContext(context)
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				// Read from Domain to System

				auto ref = RemoteReferenceCodec().Read<RemoteReference>(in);

				/* TODO:
				auto domain = mContext->GetDomain();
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

				auto ref = mContext->GetRemoteReference(obj);

				// TODO: mContext->GetDomain()->UseRemoteObject(obj);

				RemoteReferenceCodec().Write(ref, out);
			}
	};
}
}
}
}

#endif
