// Each node may appear twice on the old estimator's walk. Declaring its
// external caller first puts the longer path before the self call.
#define LINK(%0,%1) F%0(n) { return n ? F%0(n - 1) + F%1(n - 1) : 0; }

LINK(23,22)
LINK(22,21)
LINK(21,20)
LINK(20,19)
LINK(19,18)
LINK(18,17)
LINK(17,16)
LINK(16,15)
LINK(15,14)
LINK(14,13)
LINK(13,12)
LINK(12,11)
LINK(11,10)
LINK(10,9)
LINK(9,8)
LINK(8,7)
LINK(7,6)
LINK(6,5)
LINK(5,4)
LINK(4,3)
LINK(3,2)
LINK(2,1)
LINK(1,0)
F0(n) { return n ? F0(n - 1) : 0; }

main()
	return F23(3);
