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
				auto ref = RemoteReferenceCodec().Read<RemoteReference>(in);

				// TODO: Blah, Client perspective or System Server perspective?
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
				auto ref = obj.mRef;

				// TODO: Notify Context?
				RemoteReferenceCodec().Write(ref, out);
			}
	};
}
}
}
}

#endif
