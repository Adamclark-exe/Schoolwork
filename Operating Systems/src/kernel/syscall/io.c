#include <blib.h>
#include <devices.h>
#include <interrupts.h>
#include <config.h>

/*
 *  This file contains generic delegator functions that are called when a
 *  user thread requests an input/output operation.
 *    (see `kernel/core/interrupts.c`, `shared/include/syscall.h` and `kernel/device/external.c`)
 *  Each function determines which device should service the request, then
 *  calls the handler associated with the type of input/output requested
 *  on that device.
 */
 /*                                    */
typedef struct {     /* This struct is used exclusively in */
  u64 handle;        /* this file to keep track of which   */
  device_t* device;  /* device created each "handle" or    */
  u8  used;          /* input/output interface             */
} handle_entry_t;    /*                                    */

static handle_entry_t handle_table[NUM_HANDLES] = { 0 };    /*  The map of handles to devices  */


/*  This function checks if there is an available handle in the handle_table.  *
 *  If  there is,  it gets the  device reference  at the requested  path with  *
 *  `get_device_by_name` then uses the associated open function to attempt to  *
 *  open the requested file or device.  It then creates a corresponding entry  *
 *  in the handle_table.                                                       */
syscall_t open(const char* path, u64 len) {
  i32 table_idx = -1;
  device_t* device;

  for (int i = 0; i < NUM_HANDLES; i++)
  {
    if (handle_table[i].used == 0) {
      table_idx = i;
      device = get_device_by_name(path);

      //check for valid device
      if (device == NULL) {
        return -1;
      }

      //check for valid open method
      if (device->open != NULL)
      {
        i64 signed_handle = device->open(device, path, len); //get the signed handle via open handler
        handle_table[i].handle = (u64)signed_handle;
      }
      else {
        handle_table[i].handle = 0;
      }

      //assign device and used attributes in struct to the device name
      handle_table[i].device = device;
      handle_table[i].used = 1;
      break;
    }
  }

  if (table_idx == -1)
  {
    return -1;
  }

  return table_idx;
}


/*  This function calls the relevent close function for the requested handle,  *
 *  then removes the corresponding entry from the handle table.                */
syscall_t close(u64 handle) {

  i64 result = 0;
  device_t* device = handle_table[handle].device;

  if (handle == NULL || handle > NUM_HANDLES)
  {
    return -1;
  }

  if (handle_table[handle].used == 0) {
    return -1;
  }

  if (device != NULL && device->close != NULL) {
    result = device->close(device, handle_table[handle].handle);
  }

  handle_table[handle].used = 0;

  return result;
}



/*  This function calls the relevent write function for the requested handle  *
 *  and passes along the result back to user mode.                            */
syscall_t write(u64 handle, const char* buffer, u64 len) {

  i64 result = 0;
  device_t* device = handle_table[handle].device;

  //check for valid device
  if (device == NULL) {
    return -1;
  }

  if (handle >= NUM_HANDLES)
  {
    return -1;
  }

  if (handle_table[handle].used != 1 || handle_table[handle].used == NULL)
  {
    return -1;
  }

  if (device->write == NULL)
  {
    return -1;
  }

  result = device->write(device, handle_table[handle].handle, buffer, len);

  return result;
}


/*  This function calls the relevent read function for the requested handle  *
 *  and passes along the result back to user mode.                           */
syscall_t read(u64 handle, char* buffer, u64 len) {

  i64 result = 0;
  device_t* device = handle_table[handle].device;

  //check for valid device
  if (device == NULL) {
    return -1;
  }

  if (handle >= NUM_HANDLES)
  {
    return -1;
  }

  if (handle_table[handle].used != 1 || handle_table[handle].used == NULL)
  {
    return -1;
  }

  if (device->read == NULL) {
    return -1;
  }

  result = device->read(device, handle_table[handle].handle, buffer, len);

  return result;
}


#include <io.ut>
