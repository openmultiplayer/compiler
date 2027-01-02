#include <console>
#include <core>

Show(const result[], leak)
	printf("%s %d", result, leak);

Array()
{
	new a[8] = "array";
	return a;
}

Test(bool:x)
{
	new result[8], local[8] = "local";
	new space, left;
	space = heapspace();
#if defined Late
	// only the write pass sees these lines
	result = x ? local : Array();
	left = heapspace();
	Show(result, space - left);
#endif
	result = x ? Array() : local;
	left = heapspace();
	Show(result, space - left);
}

main()
{
	Test(true);
	Test(false);
}

stock Late() {}
