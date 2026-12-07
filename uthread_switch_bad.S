	.text
/*
 * BROKEN version for the experiment: only ra and sp are switched.
 * void thread_switch(struct context *old, struct context *new);
 * a0 = where to save the registers of the running thread,
 * a1 = where to load the registers of the next thread from.
 * s0-s11 are NOT saved and NOT loaded.
 */
	.globl thread_switch
thread_switch:
	sd ra, 0(a0)
	sd sp, 8(a0)

	ld ra, 0(a1)
	ld sp, 8(a1)
	ret                     /* jump to the ra of the NEW thread */
