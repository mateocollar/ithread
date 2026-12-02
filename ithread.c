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

typedef struct {
	void *(*func)(void*);
	void *arg;
} IthreadWrapperContext;

#ifdef _WIN32
DWORD
WINAPI win32_thread_wrapper(LPVOID lpParam)
{
	IthreadWrapperContext *ctx = (IthreadWrapperContext*)lpParam;
	ctx->func(ctx->arg);
	free(ctx);
	return 0;
}
#else
void
*posix_thread_wrapper(void *arg)
{
	IthreadWrapperContext *ctx = (IthreadWrapperContext*)arg;
	ctx->func(ctx->arg);
	free(ctx);
	return NULL;
}
#endif

int
ithread_create(ithread_t *thread, void *(*func)(void*), void *arg)
{
	IthreadWrapperContext *ctx = malloc(sizeof(IthreadWrapperContext));
	if (!ctx)
		return -1;

	ctx->func = func;
	ctx->arg  = arg;

#ifdef _WIN32
	DWORD thread_id;
	HANDLE h = CreateThread(NULL, 0, win32_thread_wrapper, ctx, 0, &thread_id);
	if(h == NULL){
		free(ctx);
		return -1;
	}
	*thread = h;
	return 0;
#else
	pthread_t t;
	int err = pthread_create(&t, NULL, posix_thread_wrapper, ctx);
	if(err != 0){
		free(ctx);
		return -1;
	}
	*thread = t;
	return 0;
#endif
}

int
ithread_join(ithread_t thread)
{
#ifdef _WIN32
	WaitForSingleObject(thread, INFINITE);
	CloseHandle(thread);
	return 0;
#else
	return pthread_join(thread, NULL); //TODO: Allow returns in thread functions
#endif
}

int
ithread_mutex_init(ithread_mutex_t *mutex)
{	
#ifdef _WIN32
	*mutex = CreateMutex(NULL, FALSE, NULL);
	return (*mutex == NULL) ? -1 : 0;
#else
	return pthread_muter_init(mutex, NULL);
#endif
}

int
ithread_mutex_lock(ithread_mutex_t *mutex)
{
#ifdef _WIN32
	return (WaitForSingleObject(*mutex, INFINITE) == WAIT_OBJECT_0) ? 0 : -1;
#else
	return pthread_mutex_lock(mutex);
#endif
}

int
ithread_mutex_unlock(ithread_mutex_t *mutex)
{
#ifdef _WIN32
	return ReleaseMutex(*mutex) ? 0 : -1;
#else
	return pthread_mutex_unlock(mutex);
#endif
}

int
ithread_mutex_destroy(ithread_mutex_t *mutex)
{
#ifdef _WIN32
	return CloseHandle(*mutex) ? 0 : -1;
#else
	return pthread_mutex_destroy(mutex);
#endif
}

/* auxiliar */
int
ithread_get_int(void *arg)
{
	return *(int*)arg;
}
