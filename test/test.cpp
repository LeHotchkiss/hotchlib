#include <string.h>
#include <stdio.h>
#include <assert.h>

//#define TEST_CARRAY
//#define TEST_CBINTABLE
//#define TEST_CSTACK
//#define TEST_STATIC_ARRAY
//#define TEST_CSTRING
//#define TEST_FS
//#define TEST_DYNLIB
//#define TEST_UTILS
#define TEST_RINGBUFFER

#ifdef TEST_CARRAY
    #include "hlib/Array.h"
#endif

#ifdef TEST_CBINTABLE
    #include "hlib/Table.h"
    #include "hlib/String.h"
#endif

#ifdef TEST_CSTACK
    #include "hlib/Stack.h"
#endif

#ifdef TEST_STATIC_ARRAY
    #include "hlib/StaticArray.h"
#endif

#ifdef TEST_CSTRING
    #include "hlib/String.h"
#endif

#ifdef TEST_FS
    #include "hlib/Filesystem.h"
    #include "hlib/Print.h"
#endif

#ifdef TEST_DYNLIB
	#include "hlib/Dynlib.h"
#endif

#ifdef TEST_UTILS
	#include "hlib/Util.h"
#endif

#ifdef TEST_RINGBUFFER
	#include "hlib/RingBuffer.h"
#endif

#include <stdlib.h>

#include "hlib/Allocator.h"
#include "hlib/Util.h"

class CDum {
    int m_i = 0;

    public:
        CDum() {  }
        CDum(int i) : m_i(i) {  }
        CDum(const CDum& other) : m_i(other.m_i) {  }
        CDum(CDum&& other) {
            m_i = other.m_i;
            memset(&other, 0, sizeof(other));
        }

        CDum& operator=(const CDum& other) {
            m_i = other.m_i;
            return *this;
        }

        CDum& operator=(CDum& other) {
            m_i = other.m_i;
            memset(&other, 0, sizeof(other));
            return *this;
        }

        int GetValue() const { return m_i; }

        ~CDum() {
			puts("total dum death");
        }
};

int main(int argc, char** argv) {
    //  CArray

    #ifdef TEST_CARRAY
    {
        hlib::array_t<CDum> testArray;
        for(int i = 0; i < 10; i++) {
            testArray.PushBack(i);
        }
        testArray.Shrink();

        for(int i = 0; i < testArray.Length(); i++) {
            CDum* pTest = testArray.At(i);
            if(pTest == NULL) {
                printf("Dum №%d not found!\n", i);
                continue;
            }

            printf("Dum №%d = %d\n", i, pTest->GetValue());
        }
    }
    #endif

    // CBinTable

    #ifdef TEST_CBINTABLE
    {
        hlib::table_t<hlib::CConstString, CDum> testTable;

        const char* aKeys[] = {
            "hello",
            "world",
            "this is c++"
        };

        for(int i = 0; i < sizeof(aKeys) / sizeof(aKeys[0]); i++) {
            testTable.Insert(aKeys[i], i*10);
        }

        for(int i = 0; i < testTable.Length(); i++) {
            const hlib::CConstString key = testTable.IndexKey(i);
            printf("'%s' = %d\n", key.String(), testTable[key].GetValue());
        }
    }
    #endif

    #ifdef TEST_CSTACK
    {
        hlib::stack_t<int> stackTest;

        for(int i = 0; i < 20; i++) {
            printf("> %d\n", i);
            stackTest.Push(i);
        }

        for(int i = 0; i < 20; i++) {
            printf("< %d\n", stackTest.Head());
            stackTest.Pop();
        }
    }
    #endif

    #ifdef TEST_STATIC_ARRAY
    {
        hlib::static_array_t<int, 5> test(1,2,3,4,5);

        for(size_t i = 0; i < test.Length(); i++) {
            printf("[%d] = %d\n", i, test[i]);
        }
    }
    #endif

    #ifdef TEST_CSTRING
    {
        hlib::string_t test1 = "hello world!";

        test1.PushFormatted(" %s:%d!!!", "addon", 67);

        hlib::string_t test2;
        test2 += "hello ";
        test2 += "world!";

        printf("Test 1:\n\t'%s'\n", test1.String());
        printf("Test 2:\n\t'%s'\n", test2.String());

        const char* s1 = hlib::StringStr("this is a long string with a lot of words", "string");
        const char* s2 = hlib::StringStr("this is a long string with a lot of words", "nothing!");

        puts(s1 ? s1 : "(null)");
        puts(s2 ? s2 : "(null)");
    }
    #endif

    #ifdef TEST_FS
    {
        hlib::IFile* file = hlib::FileOpen(&hlib::g_defaultAlloc, "test.txt", hlib::EFileMode::Write);
        assert(file);
        const char* data = "hello from Hotchlib FS API! :)\n";
        file->Write((void*)data, strlen(data));
        hlib::FileClose(&hlib::g_defaultAlloc, file);

        file = hlib::FileOpen(&hlib::g_defaultAlloc, "test.txt", hlib::EFileMode::Append | hlib::EFileMode::Write);
        assert(file);
        const char* data2 = "unpopular opinion, but this is a second string\n";
        file->Write((void*)data2, strlen(data2));
        hlib::FileClose(&hlib::g_defaultAlloc, file);

        hlib::OutStream->Write((void*)data2, strlen(data2));

        CDum dumm;
        hlib::Print("Hello! String: '{}', Something: '{}'\nLe number: '{}'\n", "bebebe + bababa", dumm, 52);
    }
    #endif
    
    #ifdef TEST_DYNLIB
    {
		hlib::CDynLibrary lib;
		bool res = lib.Open("./dummy.so");
		
		if(!res) {
			char buff[256];
			lib.GetError(buff, sizeof(buff));
			puts(buff);
			exit(1);
		}
		
		typedef int (*fp_fn_t)(int);
		
		fp_fn_t fn = (fp_fn_t)lib.GetSymbol("le_functionale");
		
		if(fn == NULL) {
			char buff[256];
			lib.GetError(buff, sizeof(buff));
			puts(buff);
			exit(1);
		}
		
		int result = fn(100);
		printf("Call result: %d\n", result);
	}
    #endif
    
    #ifdef TEST_UTILS
	{
		class CFool {
			const char* m_text;
			public:
				CFool(const char* text) : m_text(text) {
					printf("Fool '%s' constructor\n", m_text);
				}
				
				void Yoink() {
					printf("Fool '%s' got yoinked\n", m_text);
				}
				
				~CFool() {
					printf("Fool '%s' destructor\n", m_text);
				}
		};
		
		hlib::NoRAII<CFool> fuckRAII;
		fuckRAII.Construct("undestructible!");
		
		hlib::NoRAII<CFool> unfuckRAII;
		unfuckRAII.Construct("this one will perish");
		
		unfuckRAII->Yoink();
		
		unfuckRAII.Destruct();
	}
    #endif
    
    #ifdef TEST_RINGBUFFER
    {
		hlib::CStaticRingBuffer<CDum, 32> buffer;
	}
    #endif
}
