#include "gem_vdiP.h"

#if defined(__i386__) || defined(__x86_64__)
long trap2(long d0, void *d1);		/* crt0: int 0x82 */

void vdi(VDIPB *pb)
{
	trap2(115, pb);
}
#elif defined(__GNUC__)
void vdi(VDIPB *pb)
{
	register long d1 __asm__("d1") = (long)pb;

	__asm__ __volatile__ (
		"\tmoveq	#115,%%d0\n"
		"\ttrap	#2\n"
		:
		: "r"(d1)
		: "d0", "d2", "a0", "a1", "a2", "memory", "cc"
	);
}
#endif
