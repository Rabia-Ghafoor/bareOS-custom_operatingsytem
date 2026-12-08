#include <barelib.h>
#include <thread.h>

/*  'resched' places the current running thread into the ready state  *
 *  and  places it onto  the tail of the  ready queue.  Then it gets  *
 *  the head  of the ready  queue  and sets this  new thread  as the  *
 *  'current_thread'.  Finally,  'resched' uses 'ctxsw' to swap from  *
 *  the old thread to the new thread.                                 */
void resched(void) {

  uint32 old = current_thread;
  uint32 next = old;

  for (uint32 i = 0; i < NTHREADS; i++) {
    next = (next + 1) % NTHREADS;

    if (thread_table[next].state == TH_READY) {
      if (thread_table[old].state == TH_RUNNING) {
        thread_table[old].state = TH_READY;
      }

      thread_table[next].state = TH_RUNNING;
      current_thread = next;

      ctxsw(&thread_table[next].stackptr, &thread_table[old].stackptr);
      return;
    }
  }
}

