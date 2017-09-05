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
			constexpr RemoteObjectCodec(const std::shared_ptr<Context> &context) :
				mContext(context)
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				// Read from Fragment to System

				auto ref = RemoteReferenceCodec().Read<RemoteReference>(in);

				/* TODO:
				auto frag = mContext->GetFragment();
				std::shared_ptr<RemoteObject> obj;

				if (ref.Fragment == frag.get())
				{
					obj = frag->GetOrCreateRemoteObject(ref);
					frag->HostObject(obj);
				}
				else
					obj = frag->GetRemoteObject(ref);

				return U(obj);
				*/
			}

			static constexpr size_t GetWriteSize()
			{
				return RemoteReferenceCodec().GetWriteSize();
			}

			constexpr size_t GetWriteSize(RemoteReference obj) const
			{
				return GetWriteSize();
			}

			template <typename Out>
			void Write(const RemoteObject &obj, Out &out) const
			{
				// Write to Fragment from System

				auto ref = obj.mRef;

				// TODO: frag->UseRemoteObject(obj);
				RemoteReferenceCodec().Write(ref, out);
			}
	};
}
}
}
}

#endif
