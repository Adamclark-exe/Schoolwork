#include <blib.h>
#include <threads.h>
#include <queues.h>
#include <sleep.h>

static queue_t queue_table[NUM_THREADS];    /*  The table of all queue entries, one for each thread   */

queue_head_t ready_list = { 0 };              /*  The head node of the list of ready threads            */


/*  list_insert_thread - This function adds a thread to the provided queue by manipulating the  *
 *                       queue_table.                                                           *
 *  @list     - queue_head_t*  Pointer to the list to be modified.                              *
 *  @threadid -           u32  The threadid to add to the list.                                 *
 *  @key      -           i64  Value to use as the key for sorting the queue.                   *
 *  @return   -           i32  The threadid added to the list                                   */
i32 list_insert_thread(queue_head_t* list, u32 threadid, i64 key) {

  //Check Arguments
  //check if threadid is valid
  if (threadid >= NUM_THREADS) {
    return -1;
  }
  //check if already in a queue
  if (queue_table[threadid].q_prev != NULL || queue_table[threadid].q_next != NULL) {
    return -1;
  }

  queue_table[threadid].key = key;



  if (list->sortby == SORT_PRIORITY)
  {
    //handle empty lists
    if (list->count == 0)
    {
      list->head = threadid;
      queue_table[threadid].q_prev = &queue_table[threadid];
      queue_table[threadid].q_next = &queue_table[threadid];
      list->count++;
      return (i32)threadid;
    }
    else {
      u32 curr = list->head;
      for (u32 i = 0; i < (u32)list->count; i++) //thread insertion before
      {
        if (queue_table[curr].key > key)
        {
          queue_table[threadid].q_next = &queue_table[curr];
          queue_table[threadid].q_prev = queue_table[curr].q_prev;


          queue_table[threadid].q_prev->q_next = &queue_table[threadid];
          queue_table[curr].q_prev = &queue_table[threadid];

          //update head
          if (curr == list->head) {
            list->head = threadid;
          }

          list->count++;
          return (i32)threadid;
        }

        curr = (u32)(queue_table[curr].q_next - queue_table);
      }

      u32 tail = (u32)(queue_table[list->head].q_prev - queue_table);

      queue_table[threadid].q_prev = &queue_table[tail];
      queue_table[threadid].q_next = &queue_table[list->head];

      queue_table[tail].q_next = &queue_table[threadid];
      queue_table[list->head].q_prev = &queue_table[threadid];

      list->count++;
    }
  }




  //Delta Sort
  if (list->sortby == SORT_DELTA)
  {
    queue_table[threadid].key = key;
    if (list->count == 0)
    {
      list->head = threadid;
      queue_table[threadid].q_prev = &queue_table[threadid];
      queue_table[threadid].q_next = &queue_table[threadid];
      list->count++;
      return (i32)threadid;
    }
    else {
      u32 curr = list->head;
      i64 time_delta = 0;

      //handle thread insertion between threads
      for (i32 i = 0; i < (list->count); i++) {
        time_delta += queue_table[curr].key;
        if (time_delta > key)
        {
          queue_table[threadid].q_next = &queue_table[curr];
          queue_table[threadid].q_prev = queue_table[curr].q_prev;
          queue_table[threadid].q_prev->q_next = &queue_table[threadid];
          queue_table[curr].q_prev = &queue_table[threadid];

          //update deltas
          queue_table[threadid].key = key - (time_delta - queue_table[curr].key);
          queue_table[curr].key = time_delta - key;

          //check sum shit
          if (curr == list->head)
          {
            list->head = threadid;
          }

          list->count++;

          return (i32)threadid;
        }
        curr = (u32)(queue_table[curr].q_next - queue_table);
      }

      //insert at end of list if previous criteria aren't met
      u32 tail = (u32)(queue_table[list->head].q_prev - queue_table);
      queue_table[threadid].key = key - time_delta;

      queue_table[threadid].q_prev = &queue_table[tail];
      queue_table[threadid].q_next = &queue_table[list->head];

      queue_table[tail].q_next = &queue_table[threadid];
      queue_table[list->head].q_prev = &queue_table[threadid];
      list->count++;
      return (i32)threadid;
    }
  }


  if (list->sortby == SORT_FIFO)
  {

    if (list->count == 0)
    {
      list->head = threadid;
      queue_table[threadid].q_prev = &queue_table[threadid];
      queue_table[threadid].q_next = &queue_table[threadid];
    }
    else {
      u32 tail = (u32)(queue_table[list->head].q_prev - queue_table);

      queue_table[threadid].q_prev = &queue_table[tail];
      queue_table[threadid].q_next = &queue_table[list->head];

      queue_table[tail].q_next = &queue_table[threadid];
      queue_table[list->head].q_prev = &queue_table[threadid];
    }
    list->count++;
    return (i32)threadid;
  }


  return (i32)threadid;
}



/*  list_dequeue_thread - This function removes the thread at the head of the provided queue and  *
 *                        returns its id.                                                         *
 *  @list     - queue_head_t*  Pointer to the list to be modified.                                *
 *  @return   -           i32  The threadid removed from the list                                 */
i32 list_dequeue_thread(queue_head_t* list) {

  //check for empty queue
  if (list->count == 0) {
    return -1;
  }
  u32 threadid = list->head;

  //mileston 6 modification
  if (list->sortby == SORT_DELTA)
  {
    if (queue_table[list->head].key > 0)
    {
      queue_table[list->head].key -= 10;
      return -1;
    }

    if (list->count > 1)
    {
      u32 next_thread = (u32)(queue_table[list->head].q_next - queue_table);
      queue_table[next_thread].key += queue_table[list->head].key; //add head's key to the next entry    
    }
  }

  if (list->count == 1)
  {
    list->head = NUM_THREADS;
  }
  else {
    u32 new_head = (u32)(queue_table[threadid].q_next - queue_table);
    u32 tail = (u32)(queue_table[threadid].q_prev - queue_table);

    //reroute thread pointers
    list->head = new_head;
    queue_table[new_head].q_prev = &queue_table[tail];
    queue_table[tail].q_next = &queue_table[new_head];
  }

  //null old head
  queue_table[threadid].q_prev = NULL;
  queue_table[threadid].q_next = NULL;
  list->count--;
  return (i32)threadid;
}


/*  list_remove_thread - This function removes a specific thread from the providd queue and   *
 *                       returns it.                                                          *
 *  @list     - queue_head_t*  Pointer to the list to be modified.                            *
 *  @threadid -           u32  The threadid to removefrom the list                            *
 *  @return   - i32  The threadid removed from the list                                       */
i32 list_remove_thread(queue_head_t* list, u32 threadid) {

  //check if valid thread
  if (threadid >= NUM_THREADS)
  {
    return -1;
  }

  //check if already in queue
  if (queue_table[threadid].q_prev == NULL || queue_table[threadid].q_next == NULL) {
    return -1;
  }

  //milestone 6 modification

  if (list->sortby == SORT_DELTA) {
    if (list->count > 1) {
      u32 next_thread = (u32)(queue_table[threadid].q_next - queue_table);
      if (next_thread != list->head)
      {
        queue_table[next_thread].key += queue_table[threadid].key;
      }
    }
  }

  if (list->count == 1) {
    list->head = NUM_THREADS;
  }
  else {
    queue_table[threadid].q_prev->q_next = queue_table[threadid].q_next;
    queue_table[threadid].q_next->q_prev = queue_table[threadid].q_prev;

    if (threadid == list->head) {
      list->head = (u32)(queue_table[threadid].q_next - queue_table);
    }
  }

  //null old head
  queue_table[threadid].q_prev = NULL;
  queue_table[threadid].q_next = NULL;
  list->count--;
  return (i32)threadid;
}


/*  init_queues - This function sets up the initial state of the ready_list and queue_table  */
void init_queues(void) {

  for (u32 i = 0; i < NUM_THREADS; i++)
  {
    queue_table[i].key = 0;
    queue_table[i].q_next = NULL;
    queue_table[i].q_prev = NULL;
  }
  //init the ready list
  ready_list.sortby = SORT_PRIORITY;
  ready_list.count = NUM_THREADS;
  ready_list.count = 0;

  //init the sleep list
  sleep_list.sortby = SORT_DELTA;
  sleep_list.count = NUM_THREADS;
  sleep_list.head = 0;

}

/*  list_dequeue_key - Removes the first instance of a given key.  *
 *  @list   - queue_head_t*  Pointer to the list to be modified.   *
 *  @key    -           i64  Key to remove from the list.          *
 *  @return -           i32  The threadid removed from the list.   */
i32 list_dequeue_key(queue_head_t* list, [[gnu::unused]] i64 key) {
  if (list->count == 0)
  {
    return -1;
  }

  u32 curr = list->head;
  for (u32 i = 0; i < (u32)list->count; i++)
  {
    if (queue_table[curr].key == key)
    {
      return list_remove_thread(list, curr);
    }
    curr = (u32)(queue_table[curr].q_next - queue_table);
  }

  return -1;
}


#include <queues.ut>
#include <queues_delta.ut>
#include <queues_fifo.ut>
