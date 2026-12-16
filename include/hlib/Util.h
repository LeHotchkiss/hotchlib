#ifndef HOTCHLIB_API_UTILS_H
#define HOTCHLIB_API_UTILS_H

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

#endif
