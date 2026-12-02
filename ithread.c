#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
	#include <windows.h>
	typedef HANDLE ithread_t;
	typedef HANDLE ithread_mutex_t;
#else
	#include <unistd.h>
	#include <pthreads.h>
	typedef pthread_t ithread_t;
	typedef pthread_mutex_t ithread_mutex_t;
#endif
