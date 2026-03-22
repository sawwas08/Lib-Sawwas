//
// Allocates Heap to global.h pointers stored in DATA segment
//

#include "global.h"

#ifdef _WIN32
#include <direct.h>
#define GetCurrentDir _getcwd
#else
#include <unistd.h>
#define GetCurrentDir getcwd
#endif

namespace pGlobals {

    char* cwd_ptr = NULL;

    int setCwdPtr() {
        cwd_ptr = GetCurrentDir(NULL, 0); // (char* buffer, maxlen)
        if (cwd_ptr == NULL) { return 1; }
        return 0;
    }
}