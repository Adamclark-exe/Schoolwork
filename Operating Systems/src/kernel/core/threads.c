#include <blib.h>
#include <threads.h>
#include <config.h>
#include <queues.h>

thread_t thread_table[NUM_THREADS];  /*  Table of all active and inactive threads  */

/* ----------------------------------------------------------------------------- *
 *  'resched' is a kernel internal function that determines which thread should  *
 *  be running on the current hart.  This function searches the list of threads, *
 *  identifies a  candidate thread, then calls 'ctxsw' to  swap from the current *
 *  thread to the new thread.                                                    *
 * ----------------------------------------------------------------------------- */
void resched(void) {
  u32 curr_thread = get_current_thread();
  i32 next_thread = list_dequeue_thread(&ready_list);

  if (next_thread == -1)
  {
    return;
  }
  
  //set running thread to ready state and throw it in the ready_table
  if (thread_table[curr_thread].state == TH_RUNNING){
    thread_table[curr_thread].state = TH_READY;
    list_insert_thread(&ready_list, curr_thread, thread_table[curr_thread].priority);
  }

  //set next thread to running
  thread_table[next_thread].state = TH_RUNNING;
  set_current_thread((u32)next_thread);
  ctxsw(&thread_table[(u32)next_thread].memorymap, &thread_table[curr_thread].memorymap);
}

/*  init_threads - Initializes the thread table and sets the current  *
 *                 thread id to 0.                                    *
 *  @return - i64  Returns 0 on success or -1 on failure.             */
void init_threads(void) {
  for (u32 i=0; i<NUM_THREADS; i++)
    thread_table[i].state = TH_FREE;

  set_current_thread(0);
  thread_table[0] = (thread_t) {
      .state = TH_RUNNING,
      .parent = NUM_THREADS,
      .priority = (u32)-1,
      .memorymap = (thread_mem_t) {
	.kernel_stack = (void*)get_stack(0),
	.user_stack = (void*)(get_stack(0) - 0x1000)
      }
    };
}




#include <resched_iterative.ut>
#include <resched_queued.ut>
