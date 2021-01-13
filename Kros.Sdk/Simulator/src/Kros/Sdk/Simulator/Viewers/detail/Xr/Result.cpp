#include "Result.hpp"

#include <sstream>

using namespace std;

namespace
{
	class ErrorCategory final :
		public std::error_category
	{
		public:
			virtual const char *name() const noexcept override
			{
				return "xr";
			}
			
			virtual std::string message(int condition) const override
			{
				// TODO: Use instance when available.
				//char buffer[XR_MAX_RESULT_STRING_SIZE];
				
				switch (XrResult(condition))
				{
					case XR_SUCCESS:
						return "XR_SUCCESS";
					// TODO: ...
					case XR_ERROR_VALIDATION_FAILURE:
						return "XR_ERROR_VALIDATION_FAILURE";
					case XR_ERROR_RUNTIME_FAILURE:
						return "XR_ERROR_RUNTIME_FAILURE";
					// TODO: ...
					case XR_ERROR_HANDLE_INVALID:
						return "XR_ERROR_HANDLE_INVALID";
					case XR_ERROR_INSTANCE_LOST:
						return "XR_ERROR_INSTANCE_LOST";
					case XR_ERROR_SESSION_RUNNING:
						return "XR_ERROR_SESSION_RUNNING";
					// TODO: ...
					case XR_ERROR_SWAPCHAIN_FORMAT_UNSUPPORTED:
						return "XR_ERROR_SWAPCHAIN_FORMAT_UNSUPPORTED";
					// TODO: ...
					case XR_ERROR_API_LAYER_NOT_PRESENT:
						return "XR_ERROR_API_LAYER_NOT_PRESENT";
					// TODO: ...
					//case XR_ERROR_GRAPHICS_REQUIREMENTS_CALL_MISSING:
					//	return "XR_ERROR_GRAPHICS_REQUIREMENTS_CALL_MISSING";
					// TODO: ...
				}
				
				if (condition > 0)
				{
					ostringstream s;
					
					s << "XR_UNKNOWN_SUCCESS_" << condition;
					return s.str();
				}
				else
				{
					ostringstream s;
					
					s << "XR_UNKNOWN_FAILURE_" << condition;
					return s.str();
				}
			}
	};
	
	ErrorCategory gXrErrorCategory;
}

const std::error_category &Xr::xr_category() noexcept
{
	return gXrErrorCategory;
}
