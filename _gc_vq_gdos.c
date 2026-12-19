#include "gem_vdiP.h"

#if defined(__i386__) || defined(__x86_64__)
long trap2(long d0, void *d1);		/* crt0: int 0x82 */

/* -1 with a GDOS, 0 without (trap #2 with -2 answers -2) */
short vq_gdos(void)
{
	return (short)trap2(-2, 0) != -2 ? -1 : 0;
}
#elif defined(__GNUC__)
short vq_gdos(void)
{
	register long ret __asm__("d0");

	__asm__ __volatile__ (
		"\tmoveq	#-2,%%d0\n"
		"\ttrap	#2\n"
		"\tcmp.w	#-2,%%d0\n"
		"\tsne		%%d0\n"
		"\text.w	%%d0\n"
# ifndef __MSHORT__
		"\text.l	%%d0\n"
# endif
		: "=r"(ret)
		:
		: "d1", "d2", "a0", "a1", "a2", "memory", "cc"
	);
	return ret;
}
#endif
