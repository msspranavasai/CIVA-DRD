extern void abort(void);
void assume_abort_if_not(int cond) { //phase id:0
  if (!cond) { //phase id:0
    abort(); //phase id:0
  } //phase id:0
} //phase id:0
extern void abort(void);
#include <assert.h>
void reach_error() { assert(0); }

#include <pthread.h>
#undef assert
#define assert(e)                                                              \
  if (!(e))                                                                    \
  ERROR:                                                                       \
    reach_error()

int block;
int busy;
int inode;
pthread_mutex_t m_inode;
pthread_mutex_t m_busy;

void *allocator(void *_) { //phase id:1
  pthread_mutex_lock(&m_inode); //phase id:1
  if (inode == 0) { //phase id:1
    pthread_mutex_lock(&m_busy); //phase id:1
    busy = 1; //phase id:1
    pthread_mutex_unlock(&m_busy); //phase id:1
    inode = 1; //phase id:1
  } //phase id:1
  block = 1; //phase id:1
  assert(block == 1); //phase id:1
  pthread_mutex_unlock(&m_inode); //phase id:1
  return NULL; //phase id:1
} //phase id:1

void *de_allocator(void *_) { //phase id:1

  if (busy == 0) { //phase id:1
    block = 0; //phase id:1
    assert(block == 0); //phase id:1
  } //phase id:1

  return ((void *)0); //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t t1, t2; //phase id:0
  assume_abort_if_not(inode == busy); //phase id:0
  pthread_mutex_init(&m_inode, 0); //phase id:0
  pthread_mutex_init(&m_busy, 0); //phase id:0
  pthread_create(&t1, 0, allocator, 0); //phase id:1
  pthread_create(&t2, 0, de_allocator, 0); //phase id:1
  pthread_join(t1, 0); //phase id:1
  pthread_join(t2, 0); //phase id:1
  pthread_mutex_destroy(&m_inode); //phase id:2
  pthread_mutex_destroy(&m_busy); //phase id:2
  return 0; //phase id:2
} //phase id:2
