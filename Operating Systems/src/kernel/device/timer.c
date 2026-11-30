#include <interrupts.h>
#include <devices.h>
#include <blib.h>
#include <threads.h>
#include <queues.h>
#include <sleep.h>


/*  handle_timer - This function is called by the kernel  each time the timer is triggered  *
 *                 It checks to see if any sleeping threads need to be awoken and rescheds  */
void handle_timer(void) {
  i32 tid = list_dequeue_thread(&sleep_list);
  
  while (tid >= 0)
  {
    thread_table[tid].state = TH_READY;
    list_insert_thread(&ready_list, (u32)tid, thread_table[tid].priority);
    tid = list_dequeue_thread(&sleep_list);
  }
  resched();
}


/*  init_timer - This function enables the supervisor timer so that the kernel will  *
 *               trigger an interrupt every 20ms.                                    */
void init_timer(void) {
  set_interrupt(INTR_S_TIMER);
}



#include <timer.ut>
