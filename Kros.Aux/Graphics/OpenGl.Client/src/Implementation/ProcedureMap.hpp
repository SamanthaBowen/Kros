#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ProcedureMap
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ProcedureMap

#include <string>
#include <type_traits>
#include <unordered_map>

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
	class ProcedureMap
	{
		public:
			static ProcedureMap &GetInstance();

			void *Get(const std::string &name) const;
			void Add(std::string &&name, void *value);

			template <typename Func>
			Func *Get(const std::string &name) const
			{
				return reinterpret_cast<Func*>(Get(name));
			}
		private:
			std::unordered_map<std::string, void*> mMap;

			ProcedureMap();
	};

	class Procedure
	{
		public:
			template <typename T>
			inline Procedure(std::string &&name, T &value)
			{
				ProcedureMap::GetInstance().Add(std::move(name), reinterpret_cast<void *>(&value));
			}

			template <typename T>
			inline Procedure(std::string &&name, T *value)
			{
				ProcedureMap::GetInstance().Add(std::move(name), reinterpret_cast<void *>(value));
			}
	};
}
}
}
}
}

#endif
