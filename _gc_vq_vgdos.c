#include "gem_vdiP.h"

#if defined(__i386__) || defined(__x86_64__)
long trap2(long d0, void *d1);		/* crt0: int 0x82 */

long vq_vgdos(void)
{
	long ret = trap2(-2, 0);
	return (short)ret == -2 ? (short)ret : ret;
}
#elif defined(__GNUC__)
long vq_vgdos(void)
{
	register long ret __asm__("d0");

	__asm__ __volatile__ (
		"\tmoveq	#-2,%d0\n"
		"\ttrap	#2\n"
		: "=r"(ret)
		:
		: "d1", "d2", "a0", "a1", "a2", "memory", "cc"
	);
	return (short)ret == -2 ? (short)ret : ret;
}
#endif
