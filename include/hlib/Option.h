#ifndef HLIB_API_OPTIONAL_H
#define HLIB_API_OPTIONAL_H

namespace hlib {
	template <typename errcode_t, typename ret_t>
	class COption {
		errcode_t m_code;
		ret_t m_value;
		
		public:
			COption(errcode_t code, const ret_t& value) : m_code(code), m_value(value) {};
			COption(const ret_t& value) : m_code(), m_value(value) {};
			
			operator errcode_t() {
				return m_code;
			}
			
			operator value_t() {
				return m_value;
			}
	};
}

#endif
