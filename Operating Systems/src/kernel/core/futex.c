#include <blib.h>
#include <config.h>
#include <queues.h>
#include <mutex.h>
#include <futex.h>
#include <threads.h>

/* --------------------------------------------------------------------- *
 * NOTE - Hashmaps and Virtual Memory                                    *
 *   The fast hash we use here works for our shared memory space model,  *
 *   but would need to be extended if full virtual memory was added.     *
 * --------------------------------------------------------------------- */

#define HASH(x) (u32)((((u64)x >> 2) + ((u64)x & 0x3)) % NUM_HASHTAB_BINS)

static queue_head_t futex_hashtab[NUM_HASHTAB_BINS];   /*  A list of queue entries that serves as the roots for our hashmap bins  */

static u32 kmutex; //kernel space mutex (makes queue modification atomic)

/*  enqueue_futex - This function  allows you to add a thread to a  given futex.  Each  *
 *                  futex is linked to an address in  memory and uses the hash of that  *
 *                  address to determine which  hashmap bin (list) to play the thread.  *
 *  @addr     - void*  The physical address of the futex.  For all practical purposes,  *
 *                     this address is just used as a key to identify the futex.        *
 *  @threadid - u32    The thread to be added to the futex queue.                       *
 *  @return   - i32    The thread added to the queue or -1 on failure                   */
i32 enqueue_futex(void* addr, u32 threadid) {

  //check validity
  if (threadid >= NUM_THREADS || addr == NULL) {
    return -1;
  }

  lock_mutex(&kmutex);

  u32 bin = HASH(addr); //call hash to get index

  list_insert_thread(&futex_hashtab[bin], threadid, (i64)addr);

  thread_table[threadid].state = TH_WAITING;

  release_mutex(&kmutex);

  return (i32)threadid;
}



/*  dequeue_futex - This function removes `count` threads  from the bin associated with  *
 *                  the `addr` that have a key matching the hash of `addr`.              *
 *  @addr    - void*  The physical  address of the futex.   For all practical  purposes  *
 *                    this address is just used as a key to identify the futex.          *
 *  @count   - u32    The number of threads to remove from the corresponding list.       *
 *  @return  - i32    The number of threads successfully removed from the list or -1 on  *
 *                    failure.                                                           */
i32 dequeue_futex(void* addr, u32 count) {
  
  if (addr == NULL || count == 0) {
    return -1;
  }

  i32 dequeue_count = 0;
  i32 tid;

  lock_mutex(&kmutex);

  for (u32 i = 0; i < count; i++)
  {
    i64 bin = HASH(addr);
    tid = list_dequeue_key(&futex_hashtab[bin], (i64)addr);

    if ( tid < 0)
    {
      break;
    } else {

      thread_table[tid].state = TH_READY;
      list_insert_thread(&ready_list, (u32)tid, thread_table[tid].priority);

      dequeue_count++;
    }
  
  }

  release_mutex(&kmutex);
  return (i32)dequeue_count;
  
}


/*  init_futex - Sets up the futex_hashmap with empty list head nodes in each slot  *
 *  @return - i64  Returns 0 on success or -1 on failure.                           */
void init_futex(void) {

  create_mutex(&kmutex);
  for (u32 i = 0; i < NUM_HASHTAB_BINS; i++)
  {
    futex_hashtab[i].sortby = SORT_FIFO;
    futex_hashtab[i].head = NUM_THREADS;
    futex_hashtab[i].count = 0;
  }
}

#include <futex.ut>
