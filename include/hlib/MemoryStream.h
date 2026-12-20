#ifndef HLIB_API_STRING_STREAM_H
#define HLIB_API_STRING_STREAM_H

#include "hlib/Filesystem.h"
#include "hlib/Allocator.h"
#include "hlib/String.h"

namespace hlib::impl {
	template <typename alloc_t, alloc_t* t_pAlloc>
	class CMemoryStream : public hlib::IFile {
		using this_t = impl::CMemoryStream<alloc_t, t_pAlloc>;
		
		protected:
			char* m_pData = NULL;
			size_t m_iSize = 0;
			size_t m_iPtr = 0;
			
			char* Malloc(size_t bytes) {
				return (char*)t_pAlloc->Malloc(bytes, HLIB_MINIMAL_ALIGNMENT);
			}
			
			char* Realloc(size_t bytes) {
				return (char*)t_pAlloc->Realloc(m_pData, bytes, HLIB_MINIMAL_ALIGNMENT);
			}
			
			void Free(char* ptr) {
				t_pAlloc->Free(ptr);
			}
			
			size_t IO_Base(void* data, size_t bytes, bool reading) {
				const size_t newSize = m_iPtr + bytes;
				if(newSize > m_iSize) {
					m_pData = this->Realloc(newSize+1);
					m_iSize = newSize;
				}
				
				reading ? memcpy(data, m_pData + m_iPtr, bytes) : memcpy(m_pData + m_iPtr, data, bytes);
				m_iPtr += bytes;
				
				return bytes;
			}
			
			void Init(char* buffer, size_t stringLen, size_t startPos) {
				m_pData = this->Malloc(stringLen);
				
				memcpy(m_pData, buffer, stringLen);
				
				m_iPtr = startPos;
				m_iSize = stringLen;
			}

		public:	
			// IFile interface

            bool Open(const char*, int) override {}
            void Close() override {}

            int GetChar() const override {
				int out;
				size_t bytes = ((this_t*)this)->Read(&out, 1);
				if(!bytes) { return -1; }
				return out;
			}
			
            void PutChar(int ch) override {
				this->Write(&ch, 1);
			}

            void SetPos(hlib::EFilePos whence, int64_t offset) override {
				switch(whence) {
					case hlib::EFilePos::Start: 	m_iPtr = offset; 			break;
					case hlib::EFilePos::End:		m_iPtr = m_iSize - offset; 	break;
					case hlib::EFilePos::Current:	m_iPtr += offset; 			break;
				}
			}
			
            size_t GetPos() const override {
				return m_iPtr;
			}
			
            void Rewind() override {
				m_iPtr = 0;
			}

            size_t Write(void* data, size_t bytes) override {
				return this->IO_Base(data, bytes, false);
			}
			
            size_t Read(void* data, size_t bytes) override {
				return this->IO_Base(data, bytes, true);
			}

            hlib::SFileInfo GetInfo() const override {
				hlib::SFileInfo out = {0};
				
				out.exists = true;
				out.size = m_iSize;
				
				return out;
			}
			
			// CStringStream interface
			
			CMemoryStream() = default;
			
			CMemoryStream(const this_t& other) {
				this->Init(other.Data(), other.Length(), 0);
			}
			
			CMemoryStream(this_t&& other) {
				m_pData = other.m_pData;
				m_iPtr = other.m_iPtr;
				m_iSize = other.m_iSize;
				
				other.m_pData = NULL;
			}
			
			CMemoryStream(const char* buffer, size_t stringLen) {
				this->Init(buffer, stringLen, 0);
			}
			
			CMemoryStream(const char* buffer, size_t stringLen, size_t startPos) {
				this->Init(buffer, stringLen, startPos);
			}
			
			~CMemoryStream() override {
				if(m_pData != NULL) {
					this->Free(m_pData);
					m_pData = NULL;
				}
			};
			
			CMemoryStream& operator=(const this_t& other) {
				this->Init(other.Data(), other.Length(), 0);
				return *this;
			}
			
			CMemoryStream& operator=(this_t&& other) {
				m_pData = other.m_pData;
				m_iPtr = other.m_iPtr;
				m_iSize = other.m_iSize;
				
				other.m_pData = NULL;
				
				return *this;
			}
			
			const char* Data() const {
				return m_pData;
			}
			
			char* Data() {
				return m_pData;
			}
			
			size_t Length() const {
				return m_iSize;
			}
	};

	template <typename alloc_t, alloc_t* t_pAlloc>
	class CStringStream : public CMemoryStream<alloc_t, t_pAlloc> {
		using string_t = impl::CString<alloc_t, t_pAlloc>;
		
		size_t IO_Base(void* data, size_t bytes, bool reading) {
			const size_t newSize = m_iPtr + bytes;
			if(newSize > m_iSize) {
				m_pData = this->Realloc(newSize+1);
				m_pData[newSize] = '\0';
				m_iSize = newSize+1;
			}
			
			reading ? memcpy(data, m_pData + m_iPtr, bytes) : memcpy(m_pData + m_iPtr, data, bytes);
			m_iPtr += bytes;
			
			return bytes;
		}

		void Init(char* buffer, size_t stringLen, size_t startPos) {
			if(m_pData != NULL) {
				this->Free(m_pData);
				m_pData = NULL;
			}
			
			m_pData = this->Malloc(stringLen+1);
			m_pData[stringLen] = '\0';
			
			memcpy(m_pData, buffer, stringLen);
			
			m_iPtr = startPos;
			m_iSize = stringLen+1;
		}
		
		public:
			CStringStream(const string_t& source) {
				this->Init(source.String(), source.Length(), 0);
			}
			
			CStringStream(string_t&& source) {
				m_pData = source.m_sData;
				m_iSize = source.m_iLength;
				m_iPtr = 0;
				
				source.m_sData = NULL;
			}
			
			CStringStream(string_t& source, size_t startPos) {
				this->Init(source.String(), source.Length(), startPos);
			}
			
			size_t Write(void* data, size_t bytes) override {
				return this->IO_Base(data, bytes, false);
			}
			
            size_t Read(void* data, size_t bytes) override {
				return this->IO_Base(data, bytes, true);
			}
	};
}

namespace hlib {
	using CMemoryStream = impl::CMemoryStream<CDefaultAllocator, &g_defaultAlloc>;
	using CStringStream = impl::CStringStream<CDefaultAllocator, &g_defaultAlloc>;
}

#endif
