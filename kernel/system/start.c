#include <barelib.h>
#include <thread.h>
#include <syscall.h>

void initialize(void);
void display_kernel_info(void);
byte shell(char* arg);

static void root_thread(void) {
  int32 tid = create_thread(&shell, "", 1);

  if (tid >= 0) {
    resume_thread(tid);
  }

  while (1) {
    raise_syscall(RESCHED);
  }
}

void supervisor_start(void) {
  initialize();
  display_kernel_info();
  root_thread();
}


/*
 *  This file contains the C code entry point executed by the kernel.
 *  It is called by the bootstrap sequence once the hardware is configured.
 *      (see bootstrap.s)
 */



/*
 *  This file contains the C code entry point executed by the kernel.
 *  It is called by the bootstrap sequence once the hardware is configured.
 *      (see bootstrap.s)
 */


  /* -------------------------------- */



/*
 *  First c function called
 *  Used to initialize devices before starting steady state behavior
 */

 


  /* -------------------------------- */



/*
 *  First c function called
 *  Used to initialize devices before starting steady state behavior
 */
