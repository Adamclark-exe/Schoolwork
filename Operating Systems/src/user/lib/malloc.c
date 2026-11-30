#include <blib.h>
#include <system.h>
#include <malloc.h>

static alloc_t* freelist;   /*  A pointer to the first free block available in the heap  */


/*  malloc - Locates a free block within the `freelist`  that is sufficiently large  *
 *           to fit the requested `size`.   Once located,  the function will remove  *
 *           the allocation from the block and adjust the `freelist` to reflect the  *
 *           new block size.   This may require removing blocks which are no longer  *
 *           large enough to fit new allocations.                                    *
 *  @size   - The number of bytes requested for the new allocation.                  *
 *  @return - Returns a  pointer to the first byte  in the new allocation after the  *
 *            block's metadata.  Returns NULL if no blocks satisfy the request.      */
void* malloc(u64 size) {
  alloc_t* curr = freelist;
  alloc_t* prev = NULL;

  //itterate through and allocate in first block that fits
  while (curr != NULL)
  {
    if (curr->size >= size)
    {
      if ((curr->size - size) >= sizeof(alloc_t))
      {
        //assign size variables
        u64 block_size = curr->size;
        curr->size = size;

        //create pointers
        u8* alloc = (u8*)(curr + 1);
        u8* remainder_ptr = alloc + size;
        alloc_t* remainder = (alloc_t*)((void*)remainder_ptr);

        remainder->size = block_size - size - sizeof(alloc_t);

        remainder->next = curr->next;

        if (prev == NULL) //update head
        {
          freelist = remainder;
        }
        else {
          prev->next = remainder;
        }
      }
      else { //full  block allocation
        if (prev == NULL)
        {
          freelist = curr;
        }
        else {
          prev->next = curr;
        }
      }
      return (void*)(curr + 1);
    }
    else {
      prev = curr;
      curr = freelist->next;
      freelist = NULL;
    }
  }

  return NULL;
}


/*  free - Frees the memory  associated with the provided address.   This will return  *
 *         the allocation  to the freelist such that all free allocations  are listed  *
 *         in ascending memory order.  If, after freeing the allocation, two adjacent  *
 *         blocks are free, the function coalesces these into a single, large alloc.   *
 *  @addr   - void*  Address of the  allocation to be free.   It is expected that the  *
 *                   memory directly below the address contains an `alloc_t` metadata  *
 *                   block.                                                            *
 *  @return - void                                                                     */
void free(void* addr) {
  alloc_t* header = (((alloc_t*)addr) - 1); //pointer to header of allocation

  alloc_t* curr = freelist;
  alloc_t* prev = NULL;


  while (curr != NULL && curr < header) {
    prev = curr;
    curr = curr->next;
  }

  //jump arround blovks
  header->next = curr;

  if (prev == NULL)
  {
    freelist = header;
  }
  else {
    prev->next = header;
  }


  //coalescence forwards
  if (curr != NULL)
  {
    if ((u8*)(header + 1) + header->size == (u8*)curr) {
      header->size += sizeof(alloc_t) + curr->size; //add old header size plus allocation size to new header
      header->next = curr->next;                    //adjust pointer
    }
  }

  //coalescence backwards
  if (prev != NULL)
  {
    if ((u8*)(prev + 1) + prev->size == (u8*)header) {
      prev->size += sizeof(alloc_t) + header->size; //add old header size plus allocation size to new header
      prev->next = header->next;                    //adjust pointer
    }
  }

  return;
}


/*  init_heap - Called when the system thread starts in order to generate a user heap.  *
 *              This function initializes the freelist and sets it up for allocations.  *
 *  @size   - u64  The  size of the heap.   In theory, this  could be called  multiple  *
 *                 times to create a multi-heap.  However,  we use it once in OS for a  *
 *                 single, shared heap.                                                 *
 *  @return - i32  Returns 0 on success, -1 on failure.                                 */
i32 init_heap(u64 size) {
  freelist = (alloc_t*)syscall(EXTEND_HEAP, 0);
  if (syscall(EXTEND_HEAP, size) == (i64)freelist)
    return -1;
  freelist->size = size - sizeof(alloc_t);
  freelist->next = NULL;
  return 0;
}



#include <malloc.ut>
