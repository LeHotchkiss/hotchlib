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
	/*
		Binary blob with an object inside.
		Intended to be used when you want a complex class,
		but don`t want RAII (eek!) bullshit to bother messing with.
		
		You can treat it like an inplace pointer with
		hand-managed lifetime.
	*/
	template <typename value_t>
	class NoRAII {
		alignas(value_t) unsigned char m_object[sizeof(value_t)];
		
		value_t& Ref() {
			return *(value_t)m_object;
		}
		
		const value_t& Ref() const {
			return *(value_t)m_object;
		};
		
		value_t* Ptr() {
			return (value_t*)m_object;
		}
		
		const value_t* Ptr() const {
			return (value_t*)m_object;
		}
		
		public:
			NoRAII() = default;
			~NoRAII() = default;
		
			template <typename... args_t>
			void Construct(args_t&&... args) {
				new(m_object) value_t( (args_t&&)args... );
			}
			
			void Destruct() {
				((value_t*)m_object)->~value_t();
			}
			
			value_t* operator->() {
				return this->Ptr();
			}
			
			const value_t* operator->() const {
				return this->Ptr();
			}
			
			value_t* Address() {
				return this->Ptr();
			}
			
			const value_t* Address() const {
				return this->Ptr();
			}
			
			operator value_t&() {
				return this->Ref();
			}
			
			operator const value_t&() const {
				return this->Ref();
			}
	};
}

#endif
