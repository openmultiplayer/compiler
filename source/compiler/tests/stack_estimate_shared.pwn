// The unrelated self call must not make the 2^40 shared paths expensive,
// even with detailed recursion reporting enabled.
#define LEVEL(%0,%1) L%0() { L%1(); R%1(); } R%0() { L%1(); R%1(); }

LEVEL(0,1)
LEVEL(1,2)
LEVEL(2,3)
LEVEL(3,4)
LEVEL(4,5)
LEVEL(5,6)
LEVEL(6,7)
LEVEL(7,8)
LEVEL(8,9)
LEVEL(9,10)
LEVEL(10,11)
LEVEL(11,12)
LEVEL(12,13)
LEVEL(13,14)
LEVEL(14,15)
LEVEL(15,16)
LEVEL(16,17)
LEVEL(17,18)
LEVEL(18,19)
LEVEL(19,20)
LEVEL(20,21)
LEVEL(21,22)
LEVEL(22,23)
LEVEL(23,24)
LEVEL(24,25)
LEVEL(25,26)
LEVEL(26,27)
LEVEL(27,28)
LEVEL(28,29)
LEVEL(29,30)
LEVEL(30,31)
LEVEL(31,32)
LEVEL(32,33)
LEVEL(33,34)
LEVEL(34,35)
LEVEL(35,36)
LEVEL(36,37)
LEVEL(37,38)
LEVEL(38,39)
LEVEL(39,40)

L40() {}
R40() {}

Again(n)
	return n ? Again(n - 1) : 0;

main()
{
	L0();
	R0();
	Again(1);
}
