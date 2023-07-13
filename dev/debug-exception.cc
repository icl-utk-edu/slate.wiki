/*

An example using the debugger (lldb here) to find where C++ exceptions are thrown.

thyme test/c++> make debug-exception
g++ -Wall -pedantic -std=c++11 -fopenmp -c -o debug-exception.o debug-exception.cc
g++ -fopenmp -o debug-exception debug-exception.o
 
### Run ./debug-exception 3, which throws in foo3.
thyme test/c++> ./debug-exception 3
main( 3 )
foo4( 3 )
foo3( 3, tid 0 )
foo3( 3, tid 1 )
foo3( 3, tid 2 )
terminate called recursively
terminate called recursively
foo3( 3, tid 3 )
Abort
 
### Now run it in the debugger.
thyme test/c++> lldb ./debug-exception
(lldb) target create "./debug-exception"
Current executable set to '/Users/mgates/Documents/test/c++/debug-exception' (x86_64).
 
### Set breakpoint on throwing C++ exceptions.
(lldb) break set -n __cxa_throw
Breakpoint 1: 2 locations.
 
### Run ./debug-exception 0, which doesn't throw an exception.
(lldb) run 0
Process 91619 launched: '/Users/mgates/Documents/test/c++/debug-exception' (x86_64)
main( 0 )
foo4( 0 )
foo3( 0, tid 1 )
foo2( 0, tid 1 )
foo1( 0, tid 1 )
foo3( 0, tid 1 )
foo2( 0, tid 1 )
foo1( 0, tid 1 )
foo3( 0, tid 0 )
foo2( 0, tid 0 )
foo1( 0, tid 0 )
foo3( 0, tid 0 )
foo3( 0, tid 3 )
foo3( 0, tid 2 )
foo2( 0, tid 2 )
foo1( 0, tid 2 )
foo2( 0, tid 3 )
foo1( 0, tid 3 )
foo3( 0, tid 3 )
foo2( 0, tid 3 )
foo3( 0, tid 2 )
foo2( 0, tid 0 )
foo2( 0, tid 2 )
foo1( 0, tid 3 )
foo1( 0, tid 2 )
foo3( 0, tid 1 )
foo2( 0, tid 1 )
foo1( 0, tid 1 )
foo1( 0, tid 0 )
foo3( 0, tid 0 )
foo2( 0, tid 0 )
foo1( 0, tid 0 )
Process 91619 exited with status = 0 (0x00000000) 

### Run ./debug-exception 2, which throws an exception in foo2.
(lldb) run 2
Process 91625 launched: '/Users/mgates/Documents/test/c++/debug-exception' (x86_64)
main( 2 )
foo4( 2 )
foo3( 2, tid 0 )
foo2( 2, tid 0 )
foo3( 2, tid 2 )
foo2( 2, tid 2 )
foo3( 2, tid 1 )
Process 91625 stopped
* thread #1, queue = 'com.apple.main-thread', stop reason = breakpoint 1.1
    frame #0: 0x0000000100122260 libstdc++.6.dylib`__cxa_throw
libstdc++.6.dylib`__cxa_throw:
->  0x100122260 <+0>: pushq  %r13
    0x100122262 <+2>: movq   %rdx, %r13
    0x100122265 <+5>: pushq  %r12
    0x100122267 <+7>: movq   %rsi, %r12
  thread #3, stop reason = breakpoint 1.1
    frame #0: 0x0000000100122260 libstdc++.6.dylib`__cxa_throw
libstdc++.6.dylib`__cxa_throw:
->  0x100122260 <+0>: pushq  %r13
    0x100122262 <+2>: movq   %rdx, %r13
    0x100122265 <+5>: pushq  %r12
    0x100122267 <+7>: movq   %rsi, %r12
Target 0: (debug-exception) stopped.
 
### Looking at the backtrace (bt), we see it was in foo2.
(lldb) bt
* thread #1, queue = 'com.apple.main-thread', stop reason = breakpoint 1.1
  * frame #0: 0x0000000100122260 libstdc++.6.dylib`__cxa_throw
    frame #1: 0x0000000100003ac2 debug-exception`foo2(int, int) + 104
    frame #2: 0x0000000100003b4f debug-exception`foo3(int, int) + 119
    frame #3: 0x0000000100003d0a debug-exception`foo4(int) (._omp_fn.0) + 100
    frame #4: 0x0000000100452bd2 libgomp.1.dylib`GOMP_parallel + 66
    frame #5: 0x0000000100003bd9 debug-exception`foo4(int) + 131
    frame #6: 0x0000000100003c3a debug-exception`main + 90
    frame #7: 0x00007fff6ce1bcc9 libdyld.dylib`start + 1
 
(lldb) kill 
Process 91625 exited with status = 9 (0x00000009) 

### Run ./debug-exception 3, which throws an exception in foo3.
(lldb) run 3
Process 91633 launched: '/Users/mgates/Documents/test/c++/debug-exception' (x86_64)
main( 3 )
foo4( 3 )
foo3( 3, tid 0 )
foo3( 3, tid 1 )
foo3( 3, tid 2 )
Process 91633 stopped
* thread #1, queue = 'com.apple.main-thread', stop reason = breakpoint 1.1
    frame #0: 0x0000000100122260 libstdc++.6.dylib`__cxa_throw
libstdc++.6.dylib`__cxa_throw:
->  0x100122260 <+0>: pushq  %r13
    0x100122262 <+2>: movq   %rdx, %r13
    0x100122265 <+5>: pushq  %r12
    0x100122267 <+7>: movq   %rsi, %r12
  thread #2, stop reason = breakpoint 1.1
    frame #0: 0x0000000100122260 libstdc++.6.dylib`__cxa_throw
libstdc++.6.dylib`__cxa_throw:
->  0x100122260 <+0>: pushq  %r13
    0x100122262 <+2>: movq   %rdx, %r13
    0x100122265 <+5>: pushq  %r12
    0x100122267 <+7>: movq   %rsi, %r12
Target 0: (debug-exception) stopped.
 
### Looking at the backtrace (bt), we see it was in foo3.
(lldb) bt
* thread #1, queue = 'com.apple.main-thread', stop reason = breakpoint 1.1
  * frame #0: 0x0000000100122260 libstdc++.6.dylib`__cxa_throw
    frame #1: 0x0000000100003b40 debug-exception`foo3(int, int) + 104
    frame #2: 0x0000000100003d0a debug-exception`foo4(int) (._omp_fn.0) + 100
    frame #3: 0x0000000100452bd2 libgomp.1.dylib`GOMP_parallel + 66
    frame #4: 0x0000000100003bd9 debug-exception`foo4(int) + 131
    frame #5: 0x0000000100003c3a debug-exception`main + 90
    frame #6: 0x00007fff6ce1bcc9 libdyld.dylib`start + 1
(lldb) kill
Process 91633 exited with status = 9 (0x00000009) 

(lldb) ^D

*/

#include <stdexcept>
#include <stdio.h>
#include <omp.h>

//------------------------------------------------------------------------------
void foo1( int n, int tid )
{
    printf( "%s( %d, tid %d )\n", __func__, n, tid );
    if (n == 1)
        throw std::exception();
}

//------------------------------------------------------------------------------
void foo2( int n, int tid )
{
    printf( "%s( %d, tid %d )\n", __func__, n, tid );
    if (n == 2)
        throw std::exception();
    foo1( n, tid );
}

//------------------------------------------------------------------------------
void foo3( int n, int tid )
{
    printf( "%s( %d, tid %d )\n", __func__, n, tid );
    if (n == 3)
        throw std::exception();
    foo2( n, tid );
}

//------------------------------------------------------------------------------
void foo4( int n )
{
    printf( "%s( %d )\n", __func__, n );
    if (n == 4)
        throw std::exception();
    #pragma omp parallel for
    for (int i = 0; i < 10; ++i) {
        int tid = omp_get_thread_num();
        foo3( n, tid );
    }
}

//------------------------------------------------------------------------------
int main( int argc, char** argv )
{
    try {
        int n = 0;
        if (argc == 2)
            n = atoi( argv[1] );
        printf( "%s( %d )\n", __func__, n );
        foo4( n );
    }
    catch (std::exception const& ex) {
        printf( "caught: %s\n", ex.what() );
    }
    return 0;
}
