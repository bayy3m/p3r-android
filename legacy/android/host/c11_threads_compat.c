#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdlib.h>
/* C11 threads untuk Android 10 (baru ada di libc Android 11). 0 = sukses, 2 = gagal. */
#define E __attribute__((visibility("default")))
#define R(x) ((x) == 0 ? 0 : 2)
typedef int (*start_t)(void *);
struct boot { start_t f; void *a; };
static void *run(void *p) { struct boot b = *(struct boot *)p; free(p); return (void *)(intptr_t)b.f(b.a); }
E void call_once(pthread_once_t *o, void (*f)(void)) { pthread_once(o, f); }
E int mtx_init(pthread_mutex_t *m, int type) {
  pthread_mutexattr_t a;
  pthread_mutexattr_init(&a);
  pthread_mutexattr_settype(&a, (type & 2) ? PTHREAD_MUTEX_RECURSIVE : PTHREAD_MUTEX_NORMAL);
  return R(pthread_mutex_init(m, &a));
}
E int mtx_lock(pthread_mutex_t *m) { return R(pthread_mutex_lock(m)); }
E int mtx_unlock(pthread_mutex_t *m) { return R(pthread_mutex_unlock(m)); }
E void mtx_destroy(pthread_mutex_t *m) { pthread_mutex_destroy(m); }
E int cnd_init(pthread_cond_t *c) { return R(pthread_cond_init(c, 0)); }
E int cnd_signal(pthread_cond_t *c) { return R(pthread_cond_signal(c)); }
E int cnd_broadcast(pthread_cond_t *c) { return R(pthread_cond_broadcast(c)); }
E int cnd_wait(pthread_cond_t *c, pthread_mutex_t *m) { return R(pthread_cond_wait(c, m)); }
E void cnd_destroy(pthread_cond_t *c) { pthread_cond_destroy(c); }
E int thrd_create(pthread_t *t, start_t f, void *a) {
  struct boot *b = malloc(sizeof *b);
  if (!b) return 2;
  b->f = f;
  b->a = a;
  if (pthread_create(t, 0, run, b)) { free(b); return 2; }
  return 0;
}
E int thrd_join(pthread_t t, int *res) {
  void *r;
  if (pthread_join(t, &r)) return 2;
  if (res) *res = (int)(intptr_t)r;
  return 0;
}
E pthread_t thrd_current(void) { return pthread_self(); }
E void thrd_yield(void) { sched_yield(); }
