#ifndef HOTCHLIB_API_UTILS_H
#define HOTCHLIB_API_UTILS_H

#include <new>

#define HlibDefer(_context, ...) auto __hb_destructor_##__LINE__ = hlib::__impl::CDestructor([_context]{__VA_ARGS__})

namespace hlib::__impl {
	template <typename lambda_t>
	class CDestructor {
		lambda_t m_callback;
		
		public:
			CDestructor(lambda_t cb) : m_callback(cb) {}
			~CDestructor() { m_callback(); }
	};
}

namespace hlib {
	/*template <typename value_t>
	class NoRAII alignas(value_t) {
		unsigned char m_object[sizeof(value_t)];
		
		public:
			template <typename... args_t>
			void Construct(args_t&&... args) {
				new(m_object) value_t( (args_t&&)args... );
			}
			
			value_t* operator->() {
				return (value_t*)m_object;
			}
			
			value_t* operator&() {
				return (value_t*)m_object;
			}
			
			operator value_t&() {
				return *(value_t*)m_object;
			}
	};*/
}

#endif
