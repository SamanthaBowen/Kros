#ifndef Unicorn_Core_Symbolic_Blobs_RuntimeSymboledStructBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_RuntimeSymboledStructBlob_hpp

#include <boost/any.hpp>

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	template <typename RuntimeTypedBlob>
	class RuntimeSymboledStructBlob
	{
		private:
			const std::vector<std::pair<SymbolRef, RuntimeTypedBlob>> mBlobs;
		public:
			RuntimeSymboledStructBlob(std::vector<SymbolRef, RuntimeTypedBlob> &&blobs) :
				mBlobs(std::move(blobs))
			{
			}

			template <typename Object>
			Object Read(char *&data)
			{
				std::map<SymbolRef, boost::any> structure;

				for (auto &&blob : mBlobs)
					structure.insert(blob.first, blob.second.Read<boost::any>(data));

				return structure;
			}

			template <typename Object>
			size_t GetWriteSize(const Object &obj)
			{
				size_t writeSize = 0;

				for (auto &&blob : mBlobs)
					writeSize = blob.second.GetWriteSize(obj.at(blob.first));
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				for (auto &&blob : mBlobs)
					blob.second.Write(obj.at(blob.first), out);
			}
	};
}
}
}
}

#endif
