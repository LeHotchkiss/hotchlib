#ifndef HLIB_RING_QUEUE_API_H
#define HLIB_RING_QUEUE_API_H

#include <stddef.h>

#include <new>

#include "hlib/Util.h"

namespace hlib {
	template <typename value_t, size_t t_size>
	class CStaticRingBuffer {
		static_assert(t_size > 0, "Ring buffer capacity really should be greater than zero");
		
		static_assert((t_size & (t_size - 1)) == 0, "Capacity must be a power of two");
		
		static constexpr size_t MASK = t_size - 1;
		
		using this_t = CStaticRingBuffer<value_t, t_size>;
		
		NoRAII<value_t> m_buffer[t_size];
		size_t m_head = 0, m_tail = 0;
		
		value_t* Slot(size_t idx) {
            return m_buffer[idx & MASK].Address();
        }

        const value_t* Slot(size_t idx) const {
            return m_buffer[idx & MASK].Address();
        }
		
		public:
			CStaticRingBuffer() = default;
			
			CStaticRingBuffer(const this_t& other) {
				
			}
			
			size_t Capacity() const {
				return t_size;
			}
			
			size_t Length() const {
				return m_tail - m_head;
			}
			
			bool IsFull() const {
				return (m_tail - m_head) == t_size;
			}
			
			bool IsEmpty() const {
				return m_head == m_tail;
			}
			
			template <typename... args_t>
			bool Emplace(args_t&&... args) {
				if(this->IsFull()) {
					return false;
				}
				
				m_buffer[m_tail & MASK].Construct((args_t&&)args...);
				m_tail++;
				return true;
			}
			
			bool Push(const value_t& val) {
				return this->Emplace(val);
			}
			
			bool Push(value_t&& val) {
				return this->Emplace((value_t&&)val);
			}
			
			bool Pop(value_t* out = NULL) {
				if (this->IsEmpty()) {
					return false;
				}
				
				const size_t physID = m_head & MASK;
				if (out) {
					*out = (value_t&&)(*m_buffer[physID].Address());
				}
				
				m_buffer[physID].Destruct();
				m_head++;
				
				return true;
			}
			
			value_t& operator[](size_t id) {
				return *this->Slot(m_head + id);
			}

			const value_t& operator[](size_t id) const {
				return *this->Slot(m_head + id);
			}
			
			value_t& Front() {
				return *this->Slot(m_head);
			}
			
			const value_t& Front() const {
				return *this->Slot(m_head);
			}
			
			value_t& Tail() {
				return this->Slot(m_tail);
			}
			
			const value_t& Tail() const {
				return this->Slot(m_tail);
			}
			
			void Clear() {
				while (!this->IsEmpty()) {
					this->Pop();
				}
			}
			
			~CStaticRingBuffer() {
				this->Clear();
			}
		};
}

#endif
